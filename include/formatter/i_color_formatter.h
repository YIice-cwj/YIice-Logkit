#pragma once
#include <map>
#include "formatter/i_log_formatter.h"

namespace yiicelogkit {
namespace formatter {
/**
 * @brief 可着色日志格式化器接口
 * @details 扩展基本格式化器，添加颜色相关功能
 */
class i_color_formatter : public i_log_formatter {
   public:
    using color_map =
        std::map<core::log_level, std::map<std::string, std::string>>;
    using formatter_shared_ptr = std::shared_ptr<i_color_formatter>;
    using formatter_weak_ptr = std::weak_ptr<i_color_formatter>;
    using formatter_unique_ptr = std::unique_ptr<i_color_formatter>;

   public:
    /**
     * @brief 设置颜色映射表
     * @param color_map 颜色映射表
     */
    virtual void set_color_map(color_map color_map) = 0;

    /**
     * @brief 设置是否启用颜色输出
     * @param color_enabled 是否启用颜色输出
     */
    virtual void set_color_enabled(bool color_enabled) = 0;
};

}  // namespace formatter
}  // namespace yiicelogkit