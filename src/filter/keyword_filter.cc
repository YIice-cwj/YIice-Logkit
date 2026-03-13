#include "filter/keyword_filter.h"

namespace yiicelogkit {
namespace filter {

/**
 * @brief 构造函数（多关键字）
 * @param keywords 要过滤的关键字集合
 * @param type 过滤类型
 * @param match_any_empty 是否匹配空字符串
 */
keyword_filter::keyword_filter(const std::vector<std::string>& keywords,
                               filter_field type,
                               bool match_any_empty)
    : keywords_(keywords.begin(), keywords.end()),
      type_(type),
      match_any_empty_(match_any_empty),
      automaton_(keywords, match_any_empty) {}

/**
 * @brief 析构函数
 */
keyword_filter::~keyword_filter() {}

/**
 * @brief 判断日志记录是否允许通过
 * @param record 要检查的日志记录
 * @return 如果记录不包含关键字则返回true（允许通过），否则返回false
 */
bool keyword_filter::allow(const core::log_record& record) const {
    if (type_ == filter_field::message) {
        return automaton_.find(record.message).empty();
    } else {
        return automaton_.find(utils::to_json(record.context)).empty();
    }
}

}  // namespace filter
}  // namespace yiicelogkit