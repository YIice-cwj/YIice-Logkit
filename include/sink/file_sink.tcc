#include "sink/file_sink.h"

namespace yiicelogkit {
namespace sink {

/**
 * @brief 获取缓冲区内容
 * @return 缓冲区内容
 */
template <size_t BufferSize>
std::string file_sink<BufferSize>::get_buffer_content() const {
    buffer_content_.clear();
    ring_buffer_t& non_const_buffer = const_cast<ring_buffer_t&>(buffer_);
    for (size_t i = 0; i < non_const_buffer.size(); ++i) {
        buffer_content_ += non_const_buffer[i] + '\n';
    }
    return buffer_content_;
}

/**
 * @brief 刷新缓冲区内容到文件
 * @param max_flush_size 最大刷新大小
 */
template <size_t BufferSize>
void file_sink<BufferSize>::flush_buffer_to_file(size_t max_flush_size) {
    if (!enabled_) {
        return;
    }
    if (!buffer_.empty() && buffer_.size() <= max_flush_size) {
        std::string log_str = get_buffer_content();
        try {
            utils::append_file_atomic(filepath_ / filename_, log_str);
        } catch (const std::exception& e) {
            std::cerr << "Failed to append to file:" << filepath_ / filename_
                      << ": " << e.what() << std::endl;
        }
        buffer_.clear();
    }
}

/**
 * @brief 构造函数
 * @details 初始化文件日志输出器，设置日志文件名和路径。
 * @param filename 日志文件名
 * @param filepath 日志文件路径
 */
template <size_t BufferSize>
file_sink<BufferSize>::file_sink(
    formatter::i_log_formatter::formatter_shared_ptr formatter,
    const std::string& filename,
    const std::filesystem::path& filepath)
    : formatter_(formatter),
      filename_(filename),
      filepath_(filepath),
      buffer_content_(),
      enabled_(true) {
    try {
        std::filesystem::create_directories(filepath_);
    } catch (const std::exception& e) {
        std::cerr << "Failed to create directory: " << filepath_ << ": "
                  << e.what() << std::endl;
    }
    // 避免频繁分配内存，提前分配内存
    buffer_content_.reserve(BufferSize * 100);
}

/**
 * @brief 析构函数
 */
template <size_t BufferSize>
file_sink<BufferSize>::~file_sink() {
    // 最后刷新一次缓冲区
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (enabled_ && !buffer_.empty()) {
            flush_buffer_to_file(buffer_.size());
        }
        buffer_.clear();
        enabled_ = false;
        formatter_ = nullptr;
        filename_.clear();
        filepath_.clear();
    }
}

/**
 * @brief 写入日志记录
 * @param record 日志记录
 */
template <size_t BufferSize>
void file_sink<BufferSize>::write(const core::log_record& record) {
    if (!enabled_) {
        return;
    }
    if (formatter_) {
        std::string formatted = formatter_->format(record);
        std::lock_guard<std::mutex> lock(mutex_);
        buffer_.enqueue(formatted);

        // 当缓冲区满时自动刷新
        if (buffer_.full()) {
            flush_buffer_to_file(buffer_.size());
        }
    }
}

/**
 * @brief 刷新日志输出
 * @details 可选实现，用于刷新文件/缓冲中的日志记录。
 */
template <size_t BufferSize>
void file_sink<BufferSize>::flush() {
    if (!enabled_) {
        return;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    flush_buffer_to_file(buffer_.size());
}

/**
 * @brief 设置日志格式化器
 * @param formatter 日志格式化器
 */
template <size_t BufferSize>
void file_sink<BufferSize>::set_formatter(
    formatter::i_log_formatter::formatter_shared_ptr formatter) {
    std::lock_guard<std::mutex> lock(mutex_);
    formatter_ = formatter;
}

/**
 * @brief 获取日志格式化器
 * @return 日志格式化器
 */
template <size_t BufferSize>
typename formatter::i_log_formatter::formatter_shared_ptr
file_sink<BufferSize>::formatter() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return formatter_;
}

/**
 * @brief 设置日志输出是否启用
 * @param enabled 是否启用日志输出
 */
template <size_t BufferSize>
void file_sink<BufferSize>::set_enabled(bool enabled) {
    std::lock_guard<std::mutex> lock(mutex_);
    enabled_ = enabled;
}

/**
 * @brief 获取日志输出是否启用
 * @return 是否启用日志输出
 */
template <size_t BufferSize>
bool file_sink<BufferSize>::enabled() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return enabled_;
}

}  // namespace sink
}  // namespace yiicelogkit