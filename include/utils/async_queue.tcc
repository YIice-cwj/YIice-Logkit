#include "utils/async_queue.h"

namespace yiicelogkit {
namespace utils {

/**
 * @brief 构造函数
 * @details 初始化异步队列，设置队列大小限制和溢出策略。
 * @param max_size 队列最大大小限制
 * @param strategy 队列满时的处理策略
 */
template <typename T>
async_queue<T>::async_queue(size_t max_size, overflow_strategy_t strategy)
    : stopped_(false) {
    max_size_.store(max_size);
    strategy_.store(strategy);
}

/**
 * @brief 析构函数
 * @details 确保队列停止并清理资源。
 * @note 注意：析构函数中会停止队列，但不会等待消费者线程，
 *       消费者线程的管理责任在于使用队列的组件（如async_queue_sink）
 */
template <typename T>
async_queue<T>::~async_queue() {
    try {
        // 停止队列
        stop();

        // 清空队列，确保所有资源被正确释放
        {
            std::lock_guard<std::mutex> lock(mutex_);
            while (!queue_.empty()) {
                queue_.pop();
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "async_queue<T> destructor caught exception: " << e.what()
                  << std::endl;
    }
}

/**
 * @brief 入队操作
 * @param item 要入队的元素
 * @param timeout 超时时间
 * @return true 如果成功入队
 * @return false 如果入队失败（队列已停止或超时）
 */
template <typename T>
bool async_queue<T>::enqueue(item_t item, duration_t timeout) {
    try {
        if (stopped_.load()) {
            return false;  // 如果队列已停止，返回失败
        }

        lock_t lock(mutex_);

        // 根据策略处理队列满的情况
        if (strategy_.load() == overflow_strategy_t::block) {
            // 阻塞直到队列有空间或超时或停止
            bool result = cv_producer_.wait_for(lock, timeout, [this] {
                return queue_.size() < max_size_.load() || stopped_.load();
            });

            if (!result || stopped_.load()) {
                return false;  // 超时或队列已停止
            }
        } else if (strategy_.load() == overflow_strategy_t::drop_new) {
            // 如果队列已满，丢弃新元素
            if (queue_.size() >= max_size_.load()) {
                return false;
            }
        } else if (strategy_.load() == overflow_strategy_t::drop_oldest) {
            // 如果队列已满，丢弃最旧的元素
            try {
                while (queue_.size() >= max_size_.load()) {
                    queue_.pop();
                }
            } catch (...) {
                // 捕获pop操作可能抛出的异常
                return false;
            }
        }

        // 执行入队操作，使用拷贝构造或移动构造，确保异常安全
        try {
            queue_.push(std::move(item));
        } catch (...) {
            // 捕获push操作可能抛出的异常（例如内存分配失败）
            return false;
        }

        // 通知等待的消费者线程
        cv_consumer_.notify_one();
        return true;
    } catch (...) {
        // 捕获所有其他异常，确保函数不会抛出异常
        return false;
    }
}

/**
 * @brief 获取队列最大大小
 * @return 队列最大大小
 */
template <typename T>
size_t async_queue<T>::max_size() const {
    return max_size_.load();
}

/**
 * @brief 设置队列最大大小
 * @param max_size 最大大小
 */
template <typename T>
void async_queue<T>::set_max_size(size_t max_size) {
    bool need_notify = false;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        max_size_.store(max_size);

        // 如果新的最大大小大于当前队列大小，通知等待的生产者
        if (queue_.size() < max_size_.load()) {
            need_notify = true;
        }
    }
    if (need_notify) {
        cv_producer_.notify_all();
    }
}

/**
 * @brief 获取队列满时的处理策略
 * @return 队列满时的处理策略
 */
template <typename T>
typename async_queue<T>::overflow_strategy_t async_queue<T>::overflow_strategy()
    const {
    return strategy_.load();
}

/**
 * @brief 设置队列满时的处理策略
 * @param strategy 处理策略
 */
template <typename T>
void async_queue<T>::set_overflow_strategy(
    typename async_queue<T>::overflow_strategy_t strategy) {
    strategy_.store(strategy);
}

/**
 * @brief 获取队列剩余空间
 * @return 队列剩余空间
 */
template <typename T>
size_t async_queue<T>::remaining_capacity() const {
    std::lock_guard<std::mutex> lock(mutex_);
    size_t max_size = max_size_.load();
    if (queue_.size() >= max_size) {
        return 0;
    }
    return max_size - queue_.size();
}

/**
 * @brief 批量入队操作
 * @param items 要入队的元素集合
 * @param timeout 超时时间
 * @return 成功入队的元素数量
 */
template <typename T>
size_t async_queue<T>::enqueue_batch(std::vector<item_t>&& items,
                                     duration_t timeout) {
    try {
        if (stopped_.load() || items.empty()) {
            return 0;
        }

        size_t enqueued_count = 0;
        time_point start_time = std::chrono::system_clock::now();

        lock_t lock(mutex_);

        for (auto& item : items) {
            // 如果是BLOCK策略，检查是否需要等待
            if (strategy_.load() == overflow_strategy_t::block &&
                queue_.size() >= max_size_.load()) {
                // 计算剩余超时时间
                duration_t remaining_time =
                    timeout - (std::chrono::system_clock::now() - start_time);
                if (remaining_time.count() <= 0) {
                    break;  // 超时
                }

                // 等待队列有空间或超时或停止
                bool result =
                    cv_producer_.wait_for(lock, remaining_time, [this] {
                        return queue_.size() < max_size_.load() ||
                               stopped_.load();
                    });

                if (!result || stopped_.load()) {
                    break;  // 超时或队列已停止
                }
            } else if (strategy_.load() == overflow_strategy_t::drop_new &&
                       queue_.size() >= max_size_.load()) {
                // 丢弃新元素
                continue;
            } else if (strategy_.load() == overflow_strategy_t::drop_oldest) {
                // 如果队列已满，丢弃最旧的元素
                try {
                    while (queue_.size() >= max_size_.load()) {
                        queue_.pop();
                    }
                } catch (std::exception& e) {
                    std::cerr << "Error discarding oldest item: " << e.what()
                              << std::endl;
                    continue;
                }
            }

            // 执行入队操作，使用移动语义提高性能并确保异常安全
            try {
                queue_.push(std::move(item));
                enqueued_count++;
            } catch (std::exception& e) {
                std::cerr << "Error enqueueing item: " << e.what() << std::endl;
                continue;
            }
        }

        // 如果成功入队了元素，通知等待的消费者线程
        if (enqueued_count > 0) {
            cv_consumer_.notify_one();
        }

        return enqueued_count;
    } catch (std::exception& e) {
        std::cerr << "Error in enqueue_batch: " << e.what() << std::endl;
        return 0;
    }
}

/**
 * @brief 批量出队操作
 * @param items 用于存储出队元素的集合
 * @param max_count 最大出队数量
 * @param timeout 超时时间
 * @return 成功出队的元素数量
 */
template <typename T>
size_t async_queue<T>::dequeue_batch(std::vector<item_t>& items,
                                     size_t max_count,
                                     duration_t timeout) {
    try {
        if (stopped_.load() && queue_.empty()) {
            return 0;
        }

        lock_t lock(mutex_);

        // 如果队列为空，等待直到非空或超时或停止
        if (queue_.empty()) {
            bool result = cv_consumer_.wait_for(lock, timeout, [this] {
                return !queue_.empty() || stopped_.load();
            });

            if (!result || queue_.empty()) {
                return 0;  // 超时或队列为空
            }
        }

        // 批量出队，最多取max_count个元素
        size_t count = 0;

        // 预先分配空间以减少可能的重新分配，提高性能和异常安全性
        try {
            items.reserve(items.size() + max_count);
        } catch (std::exception& e) {
            std::cerr << "Error reserving space for dequeue_batch: " << e.what()
                      << std::endl;
        }

        while (!queue_.empty() && count < max_count) {
            try {
                // 先保存元素到临时变量，确保移动操作成功后再弹出
                item_t temp = std::move(queue_.front());
                items.push_back(std::move(temp));
                queue_.pop();  // pop操作通常不会抛出异常
                count++;
            } catch (std::exception& e) {
                std::cerr << "Error dequeueing item: " << e.what() << std::endl;
                break;
            }
        }

        // 如果队列之前是满的，现在有空间了，通知等待的生产者
        if (count > 0) {
            cv_producer_.notify_one();
        }

        return count;
    } catch (std::exception& e) {
        std::cerr << "Error in dequeue_batch: " << e.what() << std::endl;
        return 0;
    }
}

/**
 * @brief 出队操作
 * @param item 出队的元素
 * @param timeout 超时时间
 * @return true 如果成功出队
 * @return false 如果队列为空或超时
 * @details 从队列中出队一个元素，阻塞直到队列非空或超时。
 */
template <typename T>
bool async_queue<T>::dequeue(item_t& item, duration_t timeout) {
    try {
        lock_t lock(mutex_);

        // 等待队列非空或超时或停止
        bool result = cv_consumer_.wait_for(lock, timeout, [this] {
            return !queue_.empty() || stopped_.load();
        });

        // 如果队列为空且已停止，返回false
        if (queue_.empty()) {
            return false;
        }

        // 出队操作，确保异常安全
        try {
            // 先保存元素到临时变量，确保移动操作成功后再弹出
            item_t temp = std::move(queue_.front());
            queue_.pop();            // pop操作通常不会抛出异常
            item = std::move(temp);  // 移动赋值到输出参数
        } catch (std::exception& e) {
            std::cerr << "Error dequeueing item: " << e.what() << std::endl;
            return false;
        }

        // 如果队列之前是满的，现在有空间了，通知等待的生产者
        if (queue_.size() == max_size_.load() - 1) {
            cv_producer_.notify_one();
        }

        return true;
    } catch (std::exception& e) {
        std::cerr << "Error in dequeue: " << e.what() << std::endl;
        return false;
    }
}

/**
 * @brief 检查队列是否为空
 * @return true 如果队列为空
 * @return false 如果队列非空
 */
template <typename T>
bool async_queue<T>::empty() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.empty();
}

/**
 * @brief 获取队列大小
 * @return 队列中的元素数量
 */
template <typename T>
size_t async_queue<T>::size() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.size();
}

/**
 * @brief 清空队列
 * @details 删除队列中的所有元素，并通知所有等待的线程。
 */
template <typename T>
void async_queue<T>::clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    while (!queue_.empty()) {
        queue_.pop();
    }

    cv_producer_.notify_all();  // 通知所有等待的生产者线程
    cv_consumer_.notify_all();  // 通知所有等待的消费者线程
}

/**
 * @brief 停止队列
 * @details 标记队列已停止，后续入队操作将被忽略，并通知所有等待的线程。
 */
template <typename T>
void async_queue<T>::stop() {
    stopped_.store(true);
    cv_producer_.notify_all();  // 通知所有等待的生产者线程
    cv_consumer_.notify_all();  // 通知所有等待的消费者线程
}

/**
 * @brief 检查队列是否已停止
 * @return true 如果队列已停止
 * @return false 如果队列未停止
 */
template <typename T>
bool async_queue<T>::stopped() const {
    return stopped_.load();
}

}  // namespace utils
}  // namespace yiicelogkit