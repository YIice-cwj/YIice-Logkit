#include "formatter/json_formatter.h"

namespace yiicelogkit {
namespace formatter {

/**
 * @brief 构造函数
 * @param format 格式化字符串
 */
json_formatter::json_formatter(const std::string& format)
    : format_(format), tokens_(parse_tokens(format)), formatted_log_() {
    formatted_log_.reserve(format_.size() + 64 + tokens_.size() * 4);
}

/**
 * @brief 析构函数
 */
json_formatter::~json_formatter() {
    // 清空格式化字符串
    format_.clear();
    // 清空令牌列表
    tokens_.clear();
    // 清空格式化后的日志字符串
    formatted_log_.clear();
}

/**
 * @brief 格式化日志记录
 * @param record 日志记录
 * @return 格式化后的日志字符串
 */
std::string json_formatter::format(const log_record& record) const {
    formatted_log_.clear();
    formatted_log_ += "{\n";
    // 遍历令牌列表，根据令牌类型格式化日志记录
    for (const auto& token : tokens_) {
        if (token.kind == token_kind::literal) {
            continue;
        }
        formatted_log_ += "\"" + placeholder_field(token, record) + "\": \"" +
                          placeholder_value(token, record) + "\",\n";
    }
    // 移除最后一个换行符
    formatted_log_.pop_back();
    // 移除最后一个逗号
    formatted_log_.pop_back();
    formatted_log_ += "\n}";
    return formatted_log_;
}

/**
 * @brief 设置格式化字符串
 * @param format 格式化字符串
 */
void json_formatter::set_format(const std::string& format) {
    format_ = format;
    // 解析格式化字符串，将占位符转换为令牌
    tokens_ = parse_tokens(format_);
    // 检查令牌是否为空
    if (tokens_.empty()) {
        throw std::invalid_argument("json_formatter: empty format");
    }
}

}  // namespace formatter
}  // namespace yiicelogkit