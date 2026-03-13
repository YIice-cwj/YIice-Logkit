#include "utils/str_utils.h"

namespace yiicelogkit {
namespace utils {
std::string to_string(core::log_level level) {
    switch (level) {
        case core::log_level::trace:
            return "TRACE";
        case core::log_level::debug:
            return "DEBUG";
        case core::log_level::info:
            return "INFO";
        case core::log_level::warn:
            return "WARN";
        case core::log_level::error:
            return "ERROR";
        case core::log_level::fatal:
            return "FATAL";
        default:
            return "UNKNOWN";
    }
}

/**
 * @brief 将日志上下文转换为JSON字符串
 * @param context 日志上下文
 * @return JSON字符串
 */
std::string to_json(const core::log_context& context) {
    std::string json = "{";
    for (const auto& [key, value] : context) {
        json += "\"" + key + "\":\"" + value + "\",";
    }
    if (!context.empty()) {
        json.pop_back();
    }
    json += "}";
    return json;
}

/**
 * @brief 根据指定的key列表将日志上下文转换为JSON字符串
 * @param context 日志上下文
 * @param keys 要包含的key列表
 * @return JSON字符串
 */
std::string to_json(const core::log_context& context, const std::vector<std::string>& keys) {
    std::string json = "{";
    bool first = true;
    for (const auto& key : keys) {
        auto it = context.find(key);
        if (it != context.end()) {
            if (!first) {
                json += ",";
            }
            json += "\"" + key + "\":\"" + it->second + "\"";
            first = false;
        }
    }
    json += "}";
    return json;
}

}  // namespace utils
}  // namespace yiicelogkit
