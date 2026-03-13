#include "utils/ac_automaton.h"

namespace yiicelogkit {
namespace utils {

/**
 * @brief 初始化字典树
 */
void ac_automaton::init_trie(const std::vector<std::string>& keywords) {
    // 清空现有字典树
    trie_.clear();
    // 创建根节点（索引为0）
    trie_.push_back(trie_node());

    // 插入所有关键字到字典树中
    for (const auto& keyword : keywords) {
        if (keyword.empty())
            continue;  // 跳过空字符串

        int current_node = 0;  // 从根节点开始
        for (size_t i = 0; i < keyword.size(); ++i) {
            char ch = keyword[i];
            // 如果当前字符不在当前节点的子节点中，创建新节点
            if (trie_[current_node].next.find(ch) ==
                trie_[current_node].next.end()) {
                trie_.push_back(trie_node());  // 创建新节点
                trie_[current_node].next[ch] =
                    trie_.size() - 1;  // 设置子节点索引
            }
            // 移动到子节点
            current_node = trie_[current_node].next[ch];
        }
        // 在关键字的最后一个字符对应的节点上标记out值为关键字长度
        trie_[current_node].out = static_cast<int>(keyword.size());
    }
}

/**
 * @brief 构建失败指针
 */
void ac_automaton::build_fail() {
    if (trie_.empty() || trie_.size() <= 1) {
        return;  // 空字典树或只有根节点时无需构建
    }

    std::queue<int> q;  // 使用队列进行BFS

    // 根节点的所有直接子节点的失败指针指向根节点(0)
    for (const auto& [ch, child_index] : trie_[0].next) {
        trie_[child_index].fail = 0;
        q.push(child_index);  // 将子节点加入队列
    }

    // 层序遍历构建失败指针
    while (!q.empty()) {
        int current_node = q.front();
        q.pop();

        // 遍历当前节点的所有子节点
        for (const auto& [ch, child_index] : trie_[current_node].next) {
            // 获取当前节点的失败指针
            int fail_node = trie_[current_node].fail;

            // 沿着失败指针链查找，直到找到有相同字符ch的子节点或者到达根节点
            while (fail_node != 0) {
                auto it = trie_[fail_node].next.find(ch);
                if (it != trie_[fail_node].next.end()) {
                    // 找到匹配的子节点，设置失败指针
                    trie_[child_index].fail = it->second;
                    break;
                }
                fail_node = trie_[fail_node].fail;
            }

            // 如果到达根节点还没找到，失败指针指向根节点
            if (fail_node == 0) {
                auto it = trie_[fail_node].next.find(ch);
                if (it != trie_[fail_node].next.end()) {
                    trie_[child_index].fail = it->second;
                } else {
                    trie_[child_index].fail = 0;
                }
            }

            // 将子节点加入队列
            q.push(child_index);
        }
    }
}

/**
 * @brief 构建AC自动机
 * @param keywords 要过滤的关键字集合
 */
void ac_automaton::build_ac_automaton(
    const std::vector<std::string>& keywords) {
    // 初始化字典树
    init_trie(keywords);
    // 构建失败指针
    build_fail();
}

/**
 * @brief 构造函数
 * @param keywords 要过滤的关键字集合
 * @param empty_match 是否匹配空字符串
 */
ac_automaton::ac_automaton(const std::vector<std::string>& keywords,
                           bool empty_match)
    : empty_match_(empty_match) {
    // 构建AC自动机
    build_ac_automaton(keywords);
}

/**
 * @brief 查找字符串中所有匹配的关键字
 * @param text 要查找的字符串
 * @return 所有匹配的关键字集合
 */
std::vector<std::string> ac_automaton::find(const std::string& text) const {
    std::vector<std::string> result;

    // 如果启用了空字符串匹配，并且文本为空，返回空字符串
    if (empty_match_ && text.empty()) {
        result.push_back("");
        return result;
    }

    if (text.empty() || trie_.empty() || trie_.size() <= 1) {
        return result;
    }

    int current_node = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];

        // 查找当前字符的匹配节点
        while (current_node != 0 && trie_[current_node].next.find(ch) ==
                                        trie_[current_node].next.end()) {
            current_node = trie_[current_node].fail;
        }

        // 如果存在匹配的子节点，移动到该节点
        auto it = trie_[current_node].next.find(ch);
        if (it != trie_[current_node].next.end()) {
            current_node = it->second;
        }

        // 检查当前节点及其失败链上的所有节点是否是结束节点
        int check_node = current_node;
        while (check_node != 0) {
            if (trie_[check_node].out > 0) {
                // 计算匹配的起始位置并提取匹配的关键字
                int start_pos = static_cast<int>(i) - trie_[check_node].out + 1;
                if (start_pos >= 0 && start_pos <= static_cast<int>(i)) {
                    result.push_back(
                        text.substr(start_pos, trie_[check_node].out));
                }
            }
            check_node = trie_[check_node].fail;
        }
    }

    return result;
}

/**
 * @brief 析构函数
 */
ac_automaton::~ac_automaton() {
    // 清空字典树
    trie_.clear();
}

}  // namespace utils
}  // namespace yiicelogkit
