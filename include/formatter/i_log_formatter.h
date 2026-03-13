#pragma once
#include "core/types.h"

namespace yiicelogkit {
namespace formatter {
/**
 * @brief 日志格式化器接口
 */
class i_log_formatter {
   public:
    using log_record = core::log_record;
    using formatter_shared_ptr = std::shared_ptr<i_log_formatter>;
    using formatter_weak_ptr = std::weak_ptr<i_log_formatter>;
    using formatter_unique_ptr = std::unique_ptr<i_log_formatter>;

   public:
    /**
     * @brief 析构函数
     */
    virtual ~i_log_formatter() = default;

   public:
    /**
     * @brief 格式化日志记录
     * @param record 日志记录
     * @return 格式化后的字符串
     */
    virtual std::string format(const log_record& record) const = 0;

    /**
     * @brief 设置格式化字符串
     * @param format 格式化字符串
     */
    virtual void set_format(const std::string& format) = 0;
};

}  // namespace formatter
}  // namespace yiicelogkit