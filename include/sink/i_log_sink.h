#pragma once
#include <vector>
#include "core/types.h"
#include "formatter/i_log_formatter.h"

namespace yiicelogkit {

namespace sink {
/**
 * @brief 日志输出接口
 */
class i_log_sink {
   public:
    using sink_shared_ptr = std::shared_ptr<i_log_sink>;
    using sink_weak_ptr = std::weak_ptr<i_log_sink>;
    using sink_unique_ptr = std::unique_ptr<i_log_sink>;

   public:
    /**
     * @brief 析构函数
     */
    virtual ~i_log_sink() = default;

   public:
    /**
     * @brief 写入日志记录
     * @param formatted 格式化后的日志字符串
     * @param rec 日志记录
     */
    virtual void write(const core::log_record& record) = 0;

    /**
     * @brief 刷新日志输出
     * @details 可选实现，用于刷新文件/缓冲中的日志记录。
     */
    virtual void flush() = 0;

    /**
     * @brief 设置日志格式化器
     * @param formatter 日志格式化器
     */
    virtual void set_formatter(
        formatter::i_log_formatter::formatter_shared_ptr formatter) = 0;

    /**
     * @brief 获取日志格式化器
     * @return 日志格式化器
     */
    virtual formatter::i_log_formatter::formatter_shared_ptr formatter()
        const = 0;

    /**
     * @brief 获取日志输出是否启用
     * @return 是否启用日志输出
     */
    virtual bool enabled() const = 0;

    /**
     * @brief 设置日志输出是否启用
     * @param enabled 是否启用日志输出
     */
    virtual void set_enabled(bool enabled) = 0;
};

}  // namespace sink
}  // namespace yiicelogkit