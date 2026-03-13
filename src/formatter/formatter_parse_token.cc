#include "formatter/formatter_parse_token.h"

namespace yiicelogkit {
namespace formatter {

/**
 * @brief 令牌解析器
 * @details 用于将格式化字符串解析为令牌列表
 * @param format 格式化字符串
 * @return 令牌列表
 */
std::vector<token> parse_tokens(const std::string& format) {
    std::vector<token> tokens;  // 令牌列表
    std::string literal;        // 字面量

    // 用于将当前解析的字面量添加到令牌列表中
    auto push_literal = [&]() {
        if (!literal.empty()) {
            tokens.push_back({token_kind::literal, literal});
            literal.clear();
        }
    };

    // 用于判断字符是否为占位符
    auto kind_of = [](char ch) -> token_kind {
        switch (ch) {
            case 't':
                return token_kind::t;
            case 'l':
                return token_kind::l;
            case 'f':
                return token_kind::f;
            case 'n':
                return token_kind::n;
            case 'F':
                return token_kind::F;
            case 'T':
                return token_kind::T;
            case 'P':
                return token_kind::P;
            case 'm':
                return token_kind::m;
            case 'M':
                return token_kind::M;
            case 'c':
                return token_kind::c;
            case 'e':
                return token_kind::e;
            default:
                return token_kind::literal;
        }
    };

    for (size_t i = 0; i < format.size(); ++i) {
        char ch = format[i];
        // 遇到占位符字符 '%'
        if ((ch == '%') && (i + 1 < format.size())) {
            char placeholder = format[i + 1];
            // 解析上下文键值对
            if (placeholder == 'M' && i + 2 < format.size() &&
                format[i + 2] == '{') {
                size_t end_pos = format.find('}', i);
                if (end_pos == std::string::npos) {
                    // 没有找到对应的花括号，处理错误
                    continue;
                }
                // 先将当前解析的字面量添加到令牌列表中
                push_literal();
                // 提取花括号中的键名列表
                std::string keys_str = format.substr(i + 3, end_pos - i - 3);

                std::vector<std::string> keys;
                std::string key;
                for (size_t j = 0; j < keys_str.size(); ++j) {
                    char ch = keys_str[j];
                    if (ch == ',') {
                        // 去除key两端的空白字符
                        key.erase(0, key.find_first_not_of(" \t"));
                        key.erase(key.find_last_not_of(" \t") + 1);
                        if (!key.empty()) {
                            keys.push_back(key);
                        }
                        key.clear();
                    } else {
                        key.push_back(ch);
                    }
                }
                // 处理最后一个键名
                key.erase(0, key.find_first_not_of(" \t"));
                key.erase(key.find_last_not_of(" \t") + 1);
                if (!key.empty()) {
                    keys.push_back(key);
                }

                // 只添加一个M_key令牌，并存储所有keys
                if (!keys.empty()) {
                    token token{token_kind::M_key, ""};
                    token.keys = keys;
                    tokens.push_back(token);
                }

                // 移动索引到花括号结束位置
                i = end_pos;
                continue;
            }
            // 检查占位符是否为有效字符
            token_kind kind = kind_of(placeholder);
            // 如果占位符有效，则添加到令牌列表中
            if (kind != token_kind::literal) {
                // 先将当前解析的字面量添加到令牌列表中
                push_literal();
                // 占位符有效，添加到令牌列表中
                tokens.push_back({kind, std::string(1, placeholder)});
                ++i;
            } else {
                literal.push_back(ch);
            }
        } else {
            // 非占位符字符，直接添加到字面量中
            literal.push_back(ch);
        }
    }
    push_literal();
    return tokens;
}

/**
 * @brief 占位符值解析器
 * @details 用于将令牌列表解析为日志记录字段
 * @param token 令牌
 * @param record 日志记录
 * @return 日志记录字段
 */
std::string placeholder_field(const token& token,
                              const core::log_record& record) {
    switch (token.kind) {
        case token_kind::t:
            return "time";
        case token_kind::l:
            return "level";
        case token_kind::f:
            return "file";
        case token_kind::n:
            return "line";
        case token_kind::F:
            return "function";
        case token_kind::T:
            return "thread_id";
        case token_kind::P:
            return "process_id";
        case token_kind::m:
            return "message";
        case token_kind::M:
            return "context_messages";
        case token_kind::M_key:
            return "context_messages";
        case token_kind::c:
            return "category";
        case token_kind::e:
            return "error_code";
        default:
            return "";
    }
}

/**
 * @brief 占位符值解析器
 * @details 用于将令牌列表解析为占位符值
 * @param token 令牌
 * @param record 日志记录
 * @return 占位符值
 */
std::string placeholder_value(const token& token,
                              const core::log_record& record) {
    switch (token.kind) {
        case token_kind::t:
            return utils::format_iso8601(record.timestamp);
        case token_kind::l:
            return utils::to_string(record.level);
        case token_kind::f:
            return record.file_name.filename().string();
        case token_kind::n:
            return std::to_string(record.line_number);
        case token_kind::F:
            return std::string(record.function_name);
        case token_kind::T:
            return std::to_string(record.thread_id);
        case token_kind::P:
            return std::to_string(record.process_id);
        case token_kind::m:
            return record.message;
        case token_kind::M:
            return utils::to_json(record.context);
        case token_kind::M_key:
            return utils::to_json(record.context, token.keys);
        case token_kind::c:
            return std::string(record.category);
        case token_kind::e:
            return std::to_string(record.error_code);
        default:
            return token.literal;
    }
}

/**
 * @brief 占位符键解析器
 * @details 用于将令牌列表解析为占位符键
 * @param key 令牌类型
 * @return 占位符键
 */
const char* placeholder_key(token_kind key) {
    switch (key) {
        case token_kind::t:
            return "%t";
        case token_kind::l:
            return "%l";
        case token_kind::f:
            return "%f";
        case token_kind::n:
            return "%n";
        case token_kind::F:
            return "%F";
        case token_kind::T:
            return "%T";
        case token_kind::P:
            return "%P";
        case token_kind::m:
            return "%m";
        case token_kind::M:
            return "%M";
        case token_kind::M_key:
            return "%M";
        case token_kind::c:
            return "%c";
        case token_kind::e:
            return "%e";
        default:
            return "";
    }
}

}  // namespace formatter
}  // namespace yiicelogkit