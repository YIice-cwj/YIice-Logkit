#pragma once
#include <atomic>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <optional>
#include <queue>
#include <thread>
#include <vector>
#include "core/types.h"
#include "utils/i_async_queue.h"

/**
 * @brief 异步队列实现
 * @tparam T 队列元素类型
 * @details 该类实现了异步队列的基本操作，包括入队、出队、获取队列大小等。
 */
namespace yiicelogkit {
namespace utils {
template <typename T>
class async_queue : public i_async_queue<T> {
   public:
    using item_t = T;
    using queue_t = std::queue<item_t>;
    using lock_t = std::unique_lock<std::mutex>;
    using time_point = std::chrono::time_point<std::chrono::system_clock>;
    using duration_t = std::chrono::duration<double>;
    using overflow_strategy_t = core::overflow_policy;

   public:
   private:
    queue_t queue_;  // 异步队列
    mutable std::mutex
        mutex_;  // 互斥锁，保护队列操作（mutable允许在const函数中修改）
    std::condition_variable cv_producer_;  // 生产者条件变量
    std::condition_variable cv_consumer_;  // 消费者条件变量
    std::atomic<bool> stopped_ =
        false;  // 标志位，用于停止消费者线程（原子操作）
    std::atomic<size_t> max_size_ = 10000;  // 队列最大大小限制（原子操作）
    std::atomic<overflow_strategy_t> strategy_ =
        overflow_strategy_t::block;  // 默认策略（原子操作）

   public:
    /**
     * @brief 构造函数
     * @details 初始化异步队列，创建消费者线程。
     * @param max_size 队列最大大小限制
     * @param strategy 队列满时的处理策略
     */
    async_queue(size_t max_size = 10000,
                overflow_strategy_t strategy = overflow_strategy_t::block);

    /**
     * @brief 析构函数
     * @details 停止消费者线程，等待队列中的所有消息处理完成。
     */
    ~async_queue();

   public:
    /**
     * @brief 入队操作
     * @details 将元素入队，根据策略处理队列满的情况
     * @param item 要入队的元素
     * @param timeout 超时时间
     * @return true 如果成功入队
     * @return false 如果入队失败（队列已停止或超时）
     */
    bool enqueue(item_t item, duration_t timeout = std::chrono::seconds(30));

    /**
     * @brief 批量入队操作
     * @details 批量将多个元素入队，提高处理效率
     * @param items 要入队的元素集合
     * @param timeout 超时时间
     * @return 成功入队的元素数量
     */
    size_t enqueue_batch(std::vector<item_t>&& items,
                         duration_t timeout = std::chrono::seconds(30));

    /**
     * @brief 批量出队操作
     * @details 批量从队列中出队多个元素，提高处理效率
     * @param items 用于存储出队元素的集合
     * @param max_count 最大出队数量
     * @param timeout 超时时间
     * @return 成功出队的元素数量
     */
    size_t dequeue_batch(std::vector<item_t>& items,
                         size_t max_count,
                         duration_t timeout = std::chrono::seconds(1));

    /**
     * @brief 获取队列最大大小
     * @return 队列最大大小
     */
    size_t max_size() const;

    /**
     * @brief 设置队列最大大小
     * @param max_size 最大大小
     */
    void set_max_size(size_t max_size);

    /**
     * @brief 获取队列满时的处理策略
     * @return 队列满时的处理策略
     */
    overflow_strategy_t overflow_strategy() const;

    /**
     * @brief 设置队列满时的处理策略
     * @param strategy 处理策略
     */
    void set_overflow_strategy(overflow_strategy_t strategy);

    /**
     * @brief 获取队列剩余空间
     * @return 队列剩余空间
     */
    size_t remaining_capacity() const;

    /**
     * @brief 出队操作
     * @details 从队列中出队一个元素，阻塞直到队列非空或超时。
     * @param item 出队的元素
     * @return true 如果成功出队
     * @return false 如果队列为空
     */
    bool dequeue(item_t& item, duration_t timeout = std::chrono::seconds(1));

    /**
     * @brief 检查队列是否为空
     * @return true 如果队列为空
     * @return false 如果队列非空
     */
    bool empty() const;

    /**
     * @brief 获取队列大小
     * @return 队列中的元素数量
     */
    size_t size() const;

    /**
     * @brief 清空队列
     */
    void clear();

    /**
     * @brief 停止队列
     * @details 标记队列已停止，后续入队操作将被忽略。
     */
    void stop();

    /**
     * @brief 检查队列是否已停止
     * @return true 如果队列已停止
     * @return false 如果队列未停止
     */
    bool stopped() const;
};

}  // namespace utils
}  // namespace yiicelogkit

#include "utils/async_queue.tcc"