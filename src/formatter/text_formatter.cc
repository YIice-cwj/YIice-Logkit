#include "formatter/text_formatter.h"

namespace yiicelogkit {
namespace formatter {

/**
 * @brief 构造函数
 * @param format 格式化字符串
 */
text_formatter::text_formatter(const std::string& format)
    : format_(format),
      tokens_(std::move(parse_tokens(format_))),
      formatted_log_() {
    formatted_log_.reserve(format_.size() + 64 + tokens_.size() * 4);
}

/**
 * @brief 析构函数
 */
text_formatter::~text_formatter() {
    format_.clear();
    tokens_.clear();
    formatted_log_.clear();
}

/**
 * @brief 格式化日志记录
 * @param record 日志记录
 * @return 格式化后的字符串
 */
std::string text_formatter::format(const log_record& record) const {
    formatted_log_.clear();
    for (const auto& token : tokens_) {
        if (token.kind == token_kind::literal) {
            formatted_log_ += token.literal;
        } else {
            std::string value = placeholder_value(token, record);
            formatted_log_ += value;
        }
    }
    return formatted_log_;
}

/**
 * @brief 设置格式化字符串
 * @param format 格式化字符串
 */
void text_formatter::set_format(const std::string& format) {
    format_ = format;
    tokens_ = std::move(parse_tokens(format_));
}

}  // namespace formatter
}  // namespace yiicelogkit
