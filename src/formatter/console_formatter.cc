#include "formatter/console_formatter.h"

namespace yiicelogkit {
namespace formatter {

// 颜色映射表
/**
 * - %t: 时间戳
 * - %l: 日志级别
 * - %f: 文件路径
 * - %n: 行号
 * - %F: 函数名
 * - %T: 线程ID
 * - %P: 进程ID
 * - %m: 日志消息
 * - %M: 日志消息（包含上下文中的所有消息）
 * - %c: 日志分类
 * - %e: 错误码
 */
const console_formatter::color_map console_formatter::default_color_map = {
    {core::log_level::trace,
     {
         {"%t", "2;37"},
         {"%l", "2;37"},
         {"%f", "2;36"},
         {"%n", "2;36"},
         {"%F", "2;35"},
         {"%T", "2;90"},
         {"%P", "2;90"},
         {"%m", "0;37"},
         {"%M", "0;37"},
         {"%c", "2;33"},
         {"%e", "2;31"},
     }},
    {core::log_level::debug,
     {
         {"%t", "0;36"},
         {"%l", "1;34"},
         {"%f", "0;36"},
         {"%n", "0;36"},
         {"%F", "0;35"},
         {"%T", "0;90"},
         {"%P", "0;90"},
         {"%m", "0;34"},
         {"%M", "0;34"},
         {"%c", "0;33"},
         {"%e", "0;31"},
     }},
    {core::log_level::info,
     {
         {"%t", "0;32"},
         {"%l", "1;32"},
         {"%f", "0;36"},
         {"%n", "0;36"},
         {"%F", "0;35"},
         {"%T", "2;36"},
         {"%P", "2;36"},
         {"%m", "0;51"},
         {"%M", "0;51"},
         {"%c", "0;32"},
         {"%e", "0;31"},
     }},
    {core::log_level::warn,
     {
         {"%t", "0;33"},
         {"%l", "1;33"},
         {"%f", "0;33"},
         {"%n", "0;33"},
         {"%F", "0;35"},
         {"%T", "1;90"},
         {"%P", "0;90"},
         {"%m", "0;33"},
         {"%M", "0;33"},
         {"%c", "0;33"},
         {"%e", "1;33"},
     }},
    {core::log_level::error,
     {
         {"%t", "0;31"},
         {"%l", "1;31"},
         {"%f", "0;37"},
         {"%n", "0;37"},
         {"%F", "0;35"},
         {"%T", "0;90"},
         {"%P", "0;90"},
         {"%m", "0;31"},
         {"%M", "0;31"},
         {"%c", "0;33"},
         {"%e", "1;31"},
     }},
    {core::log_level::fatal,
     {
         {"%t", "1;31"},
         {"%l", "97;41"},
         {"%f", "0;37"},
         {"%n", "0;37"},
         {"%F", "0;35"},
         {"%T", "0;90"},
         {"%P", "0;90"},
         {"%m", "97;41"},
         {"%M", "97;41"},
         {"%c", "1;31"},
         {"%e", "97;41"},
     }},
};

/**
 * @brief 构造函数
 * @param formatter 日志格式化器
 * @param color_map 颜色映射表，用于根据日志级别设置控制台输出颜色
 * @param color_enabled 是否启用颜色输出
 */
console_formatter::console_formatter(const std::string& format,
                                     color_map color_map,
                                     bool color_enabled)
    : format_(format),
      color_map_(std::move(color_map)),
      color_enabled_(color_enabled),
      tokens_(std::move(parse_tokens(format_))),
      formatted_log_() {
    formatted_log_.reserve(format_.size() + 64 + tokens_.size() * 4);
}

/**
 * @brief 析构函数
 */
console_formatter::~console_formatter() {
    format_.clear();
    color_map_.clear();
}

/**
 * @brief 应用颜色到文本
 * @param text 要着色的文本
 * @param record 日志记录
 * @param token_kind 令牌类型
 * @return 着色后的文本
 */
std::string console_formatter::apply_color(const std::string& text,
                                           const log_record& record,
                                           token_kind kind) const {
    auto it_level = color_map_.find(record.level);
    if (it_level != color_map_.end()) {
        const auto& color = it_level->second;
        const auto* key = placeholder_key(kind);
        auto it_color = color.find(key);
        if (it_color != color.end()) {
            return "\033[" + it_color->second + "m" + text + "\033[0m";
        }
    }
    return text;
}

/**
 * @brief 处理单个令牌
 * @param token 令牌
 * @param record 日志记录
 * @return 处理后的字符串
 */
std::string console_formatter::process_token(const token& token,
                                             const log_record& record) const {
    if (token.kind == token_kind::literal) {
        return token.literal;
    }

    std::string value = placeholder_value(token, record);
    if (color_enabled_) {
        return apply_color(value, record, token.kind);
    }

    return value;
}

/**
 * @brief 格式化日志记录
 * @param record 日志记录
 * @return 格式化后的字符串
 */
std::string console_formatter::format(const log_record& record) const {
    formatted_log_.clear();
    for (const auto& token : tokens_) {
        formatted_log_ += process_token(token, record);
    }

    return formatted_log_;
}

/**
 * @brief 设置格式化字符串
 * @param format 格式化字符串
 */
void console_formatter::set_format(const std::string& format) {
    format_ = format;
    tokens_ = std::move(parse_tokens(format));
}

/**
 * @brief 设置颜色映射表
 * @param color_map 颜色映射表
 */
void console_formatter::set_color_map(color_map color_map) {
    color_map_ = std::move(color_map);
}

/**
 * @brief 设置是否启用颜色输出
 * @param color_enabled 是否启用颜色输出
 */
void console_formatter::set_color_enabled(bool color_enabled) {
    color_enabled_ = color_enabled;
}

}  // namespace formatter
}  // namespace yiicelogkit