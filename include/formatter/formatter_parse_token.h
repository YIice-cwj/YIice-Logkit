#pragma once
#include <string>
#include <vector>
#include "core/types.h"
#include "utils/str_utils.h"
#include "utils/time_utils.h"

namespace yiicelogkit {
namespace formatter {

/**
 * @brief 令牌类型
 */
enum class token_kind {
    literal,
    t,
    l,
    f,
    n,
    F,
    T,
    P,
    m,
    M,
    M_key,
    c,
    e
};  // 令牌类型

/**
 * @brief 令牌
 */
struct token {
    token_kind kind;
    std::string literal;
    std::vector<std::string> keys;
};

/**
 * @brief 令牌解析器
 * @details 用于将格式化字符串解析为令牌列表
 * @param format 格式化字符串
 * @return 令牌列表
 */
std::vector<token> parse_tokens(const std::string& format);

/**
 * @brief 占位符值解析器
 * @details 用于将令牌列表解析为日志记录字段
 * @param token 令牌
 * @param record 日志记录
 * @return 日志记录字段
 */
std::string placeholder_field(const token& token,
                              const core::log_record& record);
/**
 * @brief 占位符值解析器
 * @details 用于将令牌列表解析为占位符值
 * @param token 令牌
 * @param record 日志记录
 * @return 占位符值
 */
std::string placeholder_value(const token& token,
                              const core::log_record& record);

/**
 * @brief 占位符键解析器
 * @details 用于将令牌列表解析为占位符键
 * @param key 令牌类型
 * @return 占位符键
 */
const char* placeholder_key(token_kind key);

}  // namespace formatter
}  // namespace yiicelogkit