#pragma once
#include <atomic>
#include <condition_variable>
#include <memory>
#include <shared_mutex>
#include <vector>
#include "sink/i_log_sink.h"
#include "utils/async_queue.h"

namespace yiicelogkit {
namespace sink {
/**
 * @brief 异步日志sink装饰器
 * @details 该装饰器将日志记录操作放入异步队列中，以实现非阻塞日志记录。
 */
class async_sink_decorator : public i_log_sink {
    using async_queue_t = utils::i_async_queue<core::log_record>;
    using overflow_strategy_t = async_queue_t::overflow_strategy_t;

   private:
    std::shared_ptr<i_log_sink> sink_;            // 被装饰的sink
    std::shared_ptr<async_queue_t> async_queue_;  // 异步队列
    std::vector<core::log_record> records;   // 用于批量取出异步队列中的记录
    std::thread thread_;                     // 异步队列线程
    std::condition_variable cv_new_record_;  // 条件变量，用于通知线程有新记录
    mutable std::mutex state_mutex_;  // 互斥锁，用于保护条件变量和线程状态
    mutable std::shared_mutex config_mutex_;  // 读写锁，用于保护配置相关资源
    async_queue_t::duration_t timeout_;       // 超时时间
    std::atomic<bool> stop_;                  // 线程停止标志
    std::atomic<bool> enabled_;               // 是否启用

   private:
    /**
     * @brief 启动异步队列线程
     * @details 该线程从异步队列中取出日志记录，调用被装饰的sink进行记录。
     */
    void start_worker_thread();

    /**
     * @brief 停止异步队列线程
     * @details 停止异步队列线程，并等待其结束。
     */
    void stop_worker_thread();

    /**
     * @brief 异步队列线程函数
     * @details 该函数从异步队列中取出日志记录，调用被装饰的sink进行记录。
     */
    void worker_thread();

   public:
    /**
     * @brief 构造函数
     * @param sink 被装饰的sink
     * @param async_queue_max_size 异步队列最大大小
     * @param timeout 超时时间
     * @param strategy 队列满时的处理策略
     */
    async_sink_decorator(
        std::shared_ptr<i_log_sink> sink,
        size_t async_queue_max_size = 1024,
        async_queue_t::duration_t timeout = std::chrono::milliseconds(5000),
        overflow_strategy_t strategy = overflow_strategy_t::block);

    /**
     * @brief 析构函数
     * @details 停止异步队列线程，并等待其结束。
     */
    ~async_sink_decorator();

    /**
     * @brief 写入日志记录
     * @param record 日志记录
     */
    void write(const core::log_record& record) override;

    /**
     * @brief 刷新日志输出
     * @details 可选实现，用于刷新文件/缓冲中的日志记录。
     */
    void flush() override;

    /**
     * @brief 设置日志格式化器
     * @param formatter 日志格式化器
     */
    void set_formatter(
        formatter::i_log_formatter::formatter_shared_ptr formatter) override;

    /**
     * @brief 获取日志格式化器
     * @return 日志格式化器
     */
    formatter::i_log_formatter::formatter_shared_ptr formatter() const override;

    /**
     * @brief 获取队列满时的处理策略
     * @return 队列满时的处理策略
     */
    overflow_strategy_t overflow_strategy() const;

    /**
     * @brief 设置队列满时的处理策略
     * @param strategy 队列满时的处理策略
     */
    void set_overflow_strategy(overflow_strategy_t strategy);

    /**
     * @brief 获取异步队列最大大小
     * @return 异步队列最大大小
     */
    size_t async_queue_max_size() const;

    /**
     * @brief 设置异步队列最大大小
     * @param max_size 异步队列最大大小
     */
    void set_async_queue_max_size(size_t max_size);

    /**
     * @brief 获取超时时间
     * @return 超时时间
     */
    async_queue_t::duration_t timeout() const;

    /**
     * @brief 设置超时时间
     * @param timeout 超时时间
     */
    void set_timeout(async_queue_t::duration_t timeout);

    /**
     * @brief 获取被装饰的sink
     * @return 被装饰的sink
     */
    std::shared_ptr<i_log_sink> sink() const;

    /**
     * @brief 设置被装饰的sink
     * @param sink 被装饰的sink
     */
    void set_sink(std::shared_ptr<i_log_sink> sink);

    /**
     * @brief 获取日志输出是否启用
     * @return 是否启用日志输出
     */
    bool enabled() const override;

    /**
     * @brief 设置日志输出是否启用
     * @param enabled 是否启用日志输出
     */
    void set_enabled(bool enabled) override;
};

}  // namespace sink
}  // namespace yiicelogkit