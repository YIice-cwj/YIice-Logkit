#include "sink/console_sink.h"

namespace yiicelogkit {
namespace sink {

/**
 * @brief 构造函数
 * @param formatter 日志格式化器
 * @param enabled 日志输出是否启用
 */
console_sink::console_sink(
    formatter::i_log_formatter::formatter_shared_ptr formatter,
    bool enabled,
    std::ostream& output_stream)
    : formatter_(formatter), enabled_(enabled), output_stream_(output_stream) {}

/**
 * @brief 析构函数
 */
console_sink::~console_sink() = default;

/**
 * @brief 写入日志记录
 * @param record 日志记录
 */
void console_sink::write(const core::log_record& record) {
    if (!enabled_) {
        return;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    if (formatter_) {
        output_stream_ << formatter_->format(record) << std::endl;
    }
}

/**
 * @brief 刷新日志输出
 */
void console_sink::flush() {
    output_stream_.flush();
}

/**
 * @brief 设置日志格式化器
 * @param formatter 日志格式化器
 */
void console_sink::set_formatter(
    formatter::i_log_formatter::formatter_shared_ptr formatter) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!formatter) {
        return;
    }
    formatter_ = formatter;
}

/**
 * @brief 获取日志格式化器
 * @return 日志格式化器
 */
formatter::i_log_formatter::formatter_shared_ptr console_sink::formatter()
    const {
    std::lock_guard<std::mutex> lock(mutex_);
    return formatter_;
}

/**
 * @brief 设置日志输出是否启用
 * @param enabled 是否启用日志输出
 */
void console_sink::set_enabled(bool enabled) {
    enabled_.store(enabled, std::memory_order_release);
}

/**
 * @brief 获取日志输出是否启用
 * @return 是否启用日志输出
 */
bool console_sink::enabled() const {
    return enabled_.load(std::memory_order_acquire);
}

}  // namespace sink
}  // namespace yiicelogkit