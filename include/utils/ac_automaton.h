#pragma once
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

namespace yiicelogkit {
namespace utils {

/**
 * @brief Aho-Corasick自动机
 */
class ac_automaton {
   private:
    /**
     * @brief 节点结构体
     */
    struct trie_node {
        std::unordered_map<char, int> next;  // 快速路径
        int out;                             // 结束指针
        int fail;                            // 失败指针

        /**
         * @brief 构造函数
         */
        trie_node() : out(0), fail(0) {}
    };

   private:
    std::vector<trie_node> trie_;  // 字典树
    bool empty_match_;             // 是否匹配空字符串

   private:
    /**
     * @brief 初始化字典树
     * @param keywords 要过滤的关键字集合
     */
    void init_trie(const std::vector<std::string>& keywords);

    /**
     * @brief 构建失败指针
     */
    void build_fail();

    /**
     * @brief 构建AC自动机
     * @param keywords 要过滤的关键字集合
     */
    void build_ac_automaton(const std::vector<std::string>& keywords);

   public:
    /**
     * @brief 构造函数
     * @param keywords 要过滤的关键字集合
     * @param empty_match 是否匹配空字符串
     */
    ac_automaton(const std::vector<std::string>& keywords,
                 bool empty_match = false);

    /**
     * @brief 析构函数
     */
    ~ac_automaton();

   public:
    /**
     * @brief 是否匹配空字符串
     * @return 如果匹配空字符串则返回true，否则返回false
     */
    bool empty_match() const { return empty_match_; }

    /**
     * @brief 查找字符串中所有匹配的关键字
     * @param text 要查找的字符串
     * @return 所有匹配的关键字集合
     */
    std::vector<std::string> find(const std::string& text) const;
};
}  // namespace utils
}  // namespace yiicelogkit
