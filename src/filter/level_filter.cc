#include "filter/level_filter.h"

namespace yiicelogkit {
namespace filter {
/**
 * @brief 构造函数
 * @param level 日志级别
 */
level_filter::level_filter(core::log_level level) : level_(level) {}

/**
 * @brief 析构函数
 */
level_filter::~level_filter() {}

/**
 * @brief 判断日志记录是否允许通过
 * @param record 日志记录
 * @return 如果日志级别大于等于设定级别则返回true，否则返回false
 */
bool level_filter::allow(const core::log_record& record) const {
    return record.level >= level_;
}

}  // namespace filter
}  // namespace yiicelogkit
