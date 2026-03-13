#pragma once
#include <atomic>
#include <iostream>
#include <map>
#include <mutex>
#include "sink/i_log_sink.h"

namespace yiicelogkit {
namespace sink {
/**
 * @brief 控制台日志接收器
 * @details 该类实现了将日志记录输出到控制台的功能。
 */
class console_sink : public i_log_sink {
   private:
    formatter::i_log_formatter::formatter_shared_ptr formatter_;      // 日志格式化器
    std::atomic<bool> enabled_;    // 日志输出是否启用
    mutable std::mutex mutex_;     // 互斥锁，用于保护日志格式化器的访问
    std::ostream& output_stream_;  // 输出流，通过依赖注入

   public:
    /**
     * @brief 构造函数
     * @param formatter 日志格式化器
     * @param enabled 日志输出是否启用
     * @param output_stream 输出流，默认为std::cout
     */
    console_sink(formatter::i_log_formatter::formatter_shared_ptr formatter,
                 bool enabled = true,
                 std::ostream& output_stream = std::cout);

    /**
     * @brief 析构函数
     */
    ~console_sink();

   public:
    /**
     * @brief 写入日志记录
     * @param record 日志记录
     */
    void write(const core::log_record& record) override;

    /**
     * @brief 刷新日志输出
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
     * @brief 设置日志输出是否启用
     * @param enabled 是否启用日志输出
     */
    void set_enabled(bool enabled) override;

    /**
     * @brief 获取日志输出是否启用
     * @return 是否启用日志输出
     */
    bool enabled() const override;
};

}  // namespace sink
}  // namespace yiicelogkit