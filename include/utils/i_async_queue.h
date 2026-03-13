#pragma once
#include <chrono>
#include <vector>

namespace yiicelogkit {
namespace utils {

/**
 * @brief 异步队列接口
 * @tparam T 队列元素类型
 * @details 该接口定义了异步队列的基本操作，包括入队、出队、获取队列大小等。
 */
template <typename T>
class i_async_queue {
   public:
    using item_t = T;
    using queue_t = std::queue<item_t>;
    using lock_t = std::unique_lock<std::mutex>;
    using time_point = std::chrono::time_point<std::chrono::system_clock>;
    using duration_t = std::chrono::duration<double>;
    using overflow_strategy_t = core::overflow_policy;

    /**
     * @brief 入队操作
     * @details 将元素入队，根据策略处理队列满的情况
     * @param item 要入队的元素
     * @param timeout 超时时间
     * @return true 如果成功入队
     * @return false 如果入队失败（队列已停止或超时）
     */
    virtual bool enqueue(item_t item,
                         duration_t timeout = std::chrono::seconds(30)) = 0;

    /**
     * @brief 批量入队操作
     * @details 批量将多个元素入队，提高处理效率
     * @param items 要入队的元素集合
     * @param timeout 超时时间
     * @return 成功入队的元素数量
     */
    virtual size_t enqueue_batch(
        std::vector<item_t>&& items,
        duration_t timeout = std::chrono::seconds(30)) = 0;

    /**
     * @brief 批量出队操作
     * @details 批量从队列中出队多个元素，提高处理效率
     * @param items 用于存储出队元素的集合
     * @param max_count 最大出队数量
     * @param timeout 超时时间
     * @return 成功出队的元素数量
     */
    virtual size_t dequeue_batch(
        std::vector<item_t>& items,
        size_t max_count,
        duration_t timeout = std::chrono::seconds(1)) = 0;

    /**
     * @brief 获取队列最大大小
     * @return 队列最大大小
     */
    virtual size_t max_size() const = 0;

    /**
     * @brief 设置队列最大大小
     * @param max_size 最大大小
     */
    virtual void set_max_size(size_t max_size) = 0;

    /**
     * @brief 获取队列满时的处理策略
     * @return 队列满时的处理策略
     */
    virtual overflow_strategy_t overflow_strategy() const = 0;

    /**
     * @brief 设置队列满时的处理策略
     * @param strategy 处理策略
     */
    virtual void set_overflow_strategy(overflow_strategy_t strategy) = 0;

    /**
     * @brief 获取队列剩余空间
     * @return 队列剩余空间
     */
    virtual size_t remaining_capacity() const = 0;

    /**
     * @brief 出队操作
     * @details 从队列中出队一个元素，阻塞直到队列非空或超时。
     * @param item 出队的元素
     * @return true 如果成功出队
     * @return false 如果队列为空
     */
    virtual bool dequeue(item_t& item,
                         duration_t timeout = std::chrono::seconds(1)) = 0;

    /**
     * @brief 检查队列是否为空
     * @return true 如果队列为空
     * @return false 如果队列非空
     */
    virtual bool empty() const = 0;

    /**
     * @brief 获取队列大小
     * @return 队列中的元素数量
     */
    virtual size_t size() const = 0;

    /**
     * @brief 清空队列
     */
    virtual void clear() = 0;

    /**
     * @brief 停止队列
     * @details 标记队列已停止，后续入队操作将被忽略。
     */
    virtual void stop() = 0;

    /**
     * @brief 检查队列是否已停止
     * @return true 如果队列已停止
     * @return false 如果队列未停止
     */
    virtual bool stopped() const = 0;
};

}  // namespace utils
}  // namespace yiicelogkit