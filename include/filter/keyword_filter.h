#pragma once
#include <array>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "filter/i_log_filter.h"

namespace yiicelogkit {
namespace filter {
/**
 * @brief 关键字过滤器
 * @details 过滤日志事件中包含指定关键字的事件
 * @param keyword 要过滤的关键字
 */
class keyword_filter : public i_log_filter {
    using automaton_type = utils::ac_automaton;

   public:
    /**
     * @brief 过滤类型
     */
    enum class filter_field { message, context };

   private:
    std::unordered_set<std::string> keywords_;  // 存储所有关键词
    filter_field type_;                         // 过滤类型
    bool match_any_empty_;                      // 是否匹配空字符串
    automaton_type automaton_;                  // AC自动机

   public:
    /**
     * @brief 构造函数（多关键字）
     * @param keywords 要过滤的关键字集合
     * @param type 过滤类型
     * @param match_any_empty 是否匹配空字符串
     */
    keyword_filter(const std::vector<std::string>& keywords,
                   filter_field type = filter_field::message,
                   bool match_any_empty = false);

    /**
     * @brief 析构函数
     */
    ~keyword_filter();

   public:
    /**
     * @brief 过滤日志事件
     * @param record 要过滤的日志记录
     * @return 如果记录包含关键字则返回true，否则返回false
     */
    bool allow(const core::log_record& record) const override;
};
}  // namespace filter
}  // namespace yiicelogkit