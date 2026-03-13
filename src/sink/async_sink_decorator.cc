#include "sink/async_sink_decorator.h"

namespace yiicelogkit {
namespace sink {

/**
 * @brief 启动异步队列线程
 * @details 该线程从异步队列中取出日志记录，调用被装饰的sink进行记录。
 */
void async_sink_decorator::start_worker_thread() {
    // 检查线程是否已加入，如果未加入则创建新线程
    if (!thread_.joinable()) {
        stop_.store(false, std::memory_order_release);
        thread_ = std::thread(&async_sink_decorator::worker_thread, this);
    }
}

/**
 * @brief 停止异步队列线程
 * @details 停止异步队列线程，并等待其结束。
 */
void async_sink_decorator::stop_worker_thread() {
    // 标记异步队列线程为已停止
    stop_.store(true, std::memory_order_release);

    // 通知条件变量，唤醒可能在等待的线程
    {
        std::lock_guard<std::mutex> state_lock(state_mutex_);
        cv_new_record_.notify_one();
    }

    // 检查线程是否已加入，等待线程结束
    if (thread_.joinable()) {
        thread_.join();
    }
}

/**
 * @brief 异步队列线程函数
 * @details 该函数从异步队列中取出日志记录，调用被装饰的sink进行记录。
 */
void async_sink_decorator::worker_thread() {
    while (!stop_.load(std::memory_order_acquire)) {
        try {
            // 等待条件变量通知有新记录
            std::unique_lock<std::mutex> state_lock(state_mutex_);
            cv_new_record_.wait(state_lock, [this] {
                std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
                return async_queue_ && !async_queue_->empty() ||
                       stop_.load(std::memory_order_acquire);
            });

            // 如果已经停止，退出循环
            if (stop_.load(std::memory_order_acquire)) {
                break;
            }

            // 预先获取所有需要的资源副本，减少锁的持有时间
            std::shared_ptr<async_queue_t> current_queue;
            async_queue_t::duration_t current_timeout;
            std::shared_ptr<i_log_sink> current_sink;
            {
                std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
                current_queue = async_queue_;
                current_timeout = timeout_;
                current_sink = sink_;
            }

            if (current_queue) {
                // 先释放状态锁，避免在处理日志时阻塞其他线程的通知
                state_lock.unlock();

                records.clear();
                // 预先分配空间以避免多次重新分配
                records.reserve(current_queue->size());
                current_queue->dequeue_batch(records, current_queue->size(),
                                             current_timeout);

                // 处理日志记录 - 使用移动语义减少拷贝
                if (current_sink) {
                    for (auto& record : records) {
                        current_sink->write(std::move(record));  // 使用移动语义
                    }
                }

                // 重新获取锁以继续循环
                state_lock.lock();
            }
        } catch (const std::exception& e) {
            std::cerr << "AsyncSinkDecorator: Exception in worker thread: "
                      << e.what() << std::endl;
            continue;
        } catch (...) {
            // 捕获所有其他异常
            continue;
        }
    }
}

/**
 * @brief 构造函数
 * @param sink 被装饰的sink
 * @param async_queue_max_size 异步队列最大大小
 * @param timeout 超时时间
 * @param strategy 队列满时的处理策略
 */
async_sink_decorator::async_sink_decorator(std::shared_ptr<i_log_sink> sink,
                                           std::size_t async_queue_max_size,
                                           async_queue_t::duration_t timeout,
                                           overflow_strategy_t strategy)
    : timeout_(timeout), stop_(false), enabled_(true) {
    {
        std::unique_lock<std::shared_mutex> config_lock(config_mutex_);
        sink_ = sink;
        async_queue_ = std::make_shared<utils::async_queue<core::log_record>>(
            async_queue_max_size, strategy);
    }
    start_worker_thread();
}

/**
 * @brief 析构函数
 * @details 停止异步队列线程，并等待其结束，确保资源正确释放。
 */
async_sink_decorator::~async_sink_decorator() {
    try {
        // 停止异步队列线程并等待其结束
        stop_worker_thread();

        // 确保异步队列中的所有记录都被处理
        std::shared_ptr<i_log_sink> current_sink;
        {
            std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
            current_sink = sink_;
        }
        if (current_sink && !records.empty()) {
            for (auto& record : records) {
                current_sink->write(record);
            }
            records.clear();
        }
    } catch (...) {
    }
}

/**
 * @brief 写入日志记录
 * @param record 日志记录
 */
void async_sink_decorator::write(const core::log_record& record) {
    if (!enabled_.load(std::memory_order_acquire)) {
        return;
    }

    // 获取当前队列和超时值的副本
    std::shared_ptr<async_queue_t> current_queue;
    async_queue_t::duration_t current_timeout;
    {
        std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
        current_queue = async_queue_;
        current_timeout = timeout_;
    }

    if (!current_queue) {
        return;
    }

    // 将日志记录放入异步队列
    current_queue->enqueue(record, current_timeout);

    // 通知异步队列线程有新记录（使用互斥锁保护条件变量通知）
    {
        std::lock_guard<std::mutex> state_lock(state_mutex_);
        cv_new_record_.notify_one();
    }
}

/**
 * @brief 刷新日志输出
 * @details 可选实现，用于刷新文件/缓冲中的日志记录。
 */
void async_sink_decorator::flush() {
    // 使用共享锁保护获取当前sink的副本
    std::shared_ptr<i_log_sink> current_sink;
    {
        std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
        current_sink = sink_;
    }
    if (current_sink) {
        current_sink->flush();
    }
}

/**
 * @brief 设置日志格式化器
 * @param formatter 日志格式化器
 */
void async_sink_decorator::set_formatter(
    formatter::i_log_formatter::formatter_shared_ptr formatter) {
    // 使用共享锁保护获取当前sink的副本
    std::shared_ptr<i_log_sink> current_sink;
    {
        std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
        current_sink = sink_;
    }
    if (current_sink) {
        current_sink->set_formatter(formatter);
    }
}

/**
 * @brief 获取日志格式化器
 * @return 日志格式化器
 */
typename formatter::i_log_formatter::formatter_shared_ptr
async_sink_decorator::formatter() const {
    std::shared_ptr<i_log_sink> current_sink;
    {
        std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
        current_sink = sink_;
    }
    if (current_sink) {
        return current_sink->formatter();
    }
    return nullptr;
}

/**
 * @brief 获取队列满时的处理策略
 * @return 队列满时的处理策略
 */
async_sink_decorator::overflow_strategy_t
async_sink_decorator::overflow_strategy() const {
    std::shared_ptr<async_queue_t> current_queue;
    {
        std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
        current_queue = async_queue_;
    }
    if (current_queue) {
        return current_queue->overflow_strategy();
    }
    return overflow_strategy_t::block;  // 返回默认策略
}

/**
 * @brief 设置队列满时的处理策略
 * @param strategy 队列满时的处理策略
 */
void async_sink_decorator::set_overflow_strategy(overflow_strategy_t strategy) {
    std::shared_ptr<async_queue_t> current_queue;
    {
        std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
        current_queue = async_queue_;
    }
    if (current_queue) {
        current_queue->set_overflow_strategy(strategy);
    }
}

/**
 * @brief 获取日志输出是否启用
 * @return 是否启用日志输出
 */
bool async_sink_decorator::enabled() const {
    return enabled_.load(std::memory_order_acquire);
}

/**
 * @brief 设置日志输出是否启用
 * @param enabled 是否启用日志输出
 */
void async_sink_decorator::set_enabled(bool enabled) {
    enabled_.store(enabled, std::memory_order_release);
}

/**
 * @brief 获取异步队列最大大小
 * @return 异步队列最大大小
 */
size_t async_sink_decorator::async_queue_max_size() const {
    std::shared_ptr<async_queue_t> current_queue;
    {
        std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
        current_queue = async_queue_;
    }
    if (current_queue) {
        return current_queue->max_size();
    }
    return 0;
}

/**
 * @brief 设置异步队列最大大小
 * @param max_size 异步队列最大大小
 */
void async_sink_decorator::set_async_queue_max_size(size_t max_size) {
    std::shared_ptr<async_queue_t> current_queue;
    {
        std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
        current_queue = async_queue_;
    }
    if (current_queue) {
        current_queue->set_max_size(max_size);
    }
}

/**
 * @brief 获取超时时间
 * @return 超时时间
 */
async_sink_decorator::async_queue_t::duration_t async_sink_decorator::timeout()
    const {
    std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
    return timeout_;
}

/**
 * @brief 设置超时时间
 * @param timeout 超时时间
 */
void async_sink_decorator::set_timeout(async_queue_t::duration_t timeout) {
    std::unique_lock<std::shared_mutex> config_lock(config_mutex_);
    timeout_ = timeout;
}

/**
 * @brief 获取被装饰的sink
 * @return 被装饰的sink
 */
std::shared_ptr<i_log_sink> async_sink_decorator::sink() const {
    std::shared_lock<std::shared_mutex> config_lock(config_mutex_);
    return sink_;
}

/**
 * @brief 设置被装饰的sink
 * @param sink 被装饰的sink
 */
void async_sink_decorator::set_sink(std::shared_ptr<i_log_sink> sink) {
    // 使用排他锁保护设置sink，确保线程安全
    std::unique_lock<std::shared_mutex> config_lock(config_mutex_);
    sink_ = std::move(sink);
}

}  // namespace sink
}  // namespace yiicelogkit