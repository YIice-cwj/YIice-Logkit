#pragma once
#include "filter/i_log_filter.h"

namespace yiicelogkit {
namespace filter {

/**
 * @brief 日志级别过滤器
 * 过滤日志记录，只保留指定级别及以上的日志记录。
 */
class level_filter : public i_log_filter {
   private:
    core::log_level level_;

   public:
    /**
     * @brief 构造函数
     * @param level 日志级别
     */
    level_filter(core::log_level level);

    /**
     * @brief 析构函数
     */
    ~level_filter();

    /**
     * @brief 判断日志记录是否允许通过
     * @param record 日志记录
     * @return 如果日志级别大于等于设定级别则返回true，否则返回false
     */
    bool allow(const core::log_record& record) const override;
};
}  // namespace filter
}  // namespace yiicelogkit