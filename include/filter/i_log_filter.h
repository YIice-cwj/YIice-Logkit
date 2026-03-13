#pragma once
#include "core/types.h"
#include "utils/utils.h"

namespace yiicelogkit {
namespace filter {
/**
 * @brief 日志过滤器接口
 */
class i_log_filter {
   public:
    using filter_shared_ptr = std::shared_ptr<i_log_filter>;
    using filter_weak_ptr = std::weak_ptr<i_log_filter>;
    using filter_unique_ptr = std::unique_ptr<i_log_filter>;

   public:
    /**
     * @brief 析构函数
     */
    virtual ~i_log_filter() = default;

   public:
    /**
     * @brief 判断日志记录是否允许通过
     * @param record 要检查的日志记录
     * @return 如果允许日志通过则返回true，否则返回false
     */
    virtual bool allow(const core::log_record& record) const = 0;
};

}  // namespace filter
}  // namespace yiicelogkit