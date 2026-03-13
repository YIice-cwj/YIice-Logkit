#pragma once
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>
#include "core/types.h"

namespace yiicelogkit {
namespace utils {

/**
 * @brief 将日志级别转换为字符串
 * @param level 日志级别
 * @return 日志级别字符串
 */
std::string to_string(core::log_level level);

/**
 * @brief 将日志上下文转换为JSON字符串
 * @param context 日志上下文
 * @return JSON字符串
 */
std::string to_json(const core::log_context& context);

/**
 * @brief 根据指定的key列表将日志上下文转换为JSON字符串
 * @param context 日志上下文
 * @param keys 要包含的key列表
 * @return JSON字符串
 */
std::string to_json(const core::log_context& context, const std::vector<std::string>& keys);

}  // namespace utils
}  // namespace yiicelogkit