#pragma once
#include <filesystem>
#include <mutex>
#include "sink/i_log_sink.h"
#include "utils/file_utils.h"
#include "utils/ring_buffer.h"

namespace yiicelogkit {
namespace sink {

/**
 * @brief 文件日志接收器
 * @details 该类实现了将日志记录输出到文件的功能，支持缓冲区管理，
 */
template <size_t BufferSize = 256>
class file_sink : public i_log_sink {
    using ring_buffer_t = utils::ring_buffer<std::string, BufferSize>;

   private:
    formatter::i_log_formatter::formatter_shared_ptr formatter_;  // 格式化器
    mutable std::string buffer_content_;  // 日志记录所有的内容
    std::string filename_;                // 文件名称
    std::filesystem::path filepath_;      // 文件路径
    ring_buffer_t buffer_;                // 环形缓冲区
    bool enabled_;                        // 是否启用日志输出
    mutable std::mutex mutex_;            // 互斥锁，用于保护缓冲区访问

   private:
    /**
     * @brief 获取缓冲区内容
     * @return 缓冲区内容
     */
    std::string get_buffer_content() const;

    /**
     * @brief 刷新缓冲区内容到文件
     */
    void flush_buffer_to_file(size_t max_flush_size = BufferSize);

   public:
    /**
     * @brief 构造函数
     * @details 初始化文件日志输出器，设置日志文件名和路径。
     * @param formatter 日志格式化器
     * @param filename 日志文件名
     * @param filepath 日志文件路径
     */
    file_sink(formatter::i_log_formatter::formatter_shared_ptr formatter,
              const std::string& filename,
              const std::filesystem::path& filepath);

    /**
     * @brief 析构函数
     */
    ~file_sink();

   public:
    /**
     * @brief 写入日志记录
     * @param record 日志记录
     */
    virtual void write(const core::log_record& record) override;

    /**
     * @brief 刷新日志输出
     * @details 将缓冲区中的日志记录写入文件。
     */
    virtual void flush() override;

    /**
     * @brief 设置日志格式化器
     * @param formatter 日志格式化器
     */
    virtual void set_formatter(
        formatter::i_log_formatter::formatter_shared_ptr formatter) override;

    /**
     * @brief 获取日志格式化器
     * @return 日志格式化器
     */
    virtual formatter::i_log_formatter::formatter_shared_ptr formatter()
        const override;

    /**
     * @brief 设置日志输出是否启用
     * @param enabled 是否启用日志输出
     */
    virtual void set_enabled(bool enabled) override;

    /**
     * @brief 获取日志输出是否启用
     * @return 是否启用日志输出
     */
    virtual bool enabled() const override;
};

}  // namespace sink
}  // namespace yiicelogkit

#include "sink/file_sink.tcc"