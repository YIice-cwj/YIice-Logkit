#pragma once
#include "core/types.h"

namespace yiicelogkit {
namespace context {

/**
 * @brief 设置上下文键值对（线程局部存储）
 * @param key 键名
 * @param value 值
 */
void put(std::string_view key, std::string value);

/**
 * @brief 移除指定键的上下文
 * @param key 键名
 */
void remove(std::string_view key);

/**
 * @brief 清空当前线程的所有上下文
 */
void clear();

/**
 * @brief 获取当前线程的所有上下文（返回拷贝）
 * @return 当前线程的上下文
 */
core::log_context current();

/**
 * @brief 合并线程上下文和局部上下文
 * @param local_context 局部上下文
 * @return 合并后的上下文（线程上下文 + 局部上下文，后者覆盖前者）
 */
core::log_context merge(const core::log_context& local_context = {});

/**
 * @brief 线程作用域上下文
 */
class thread_scoped_context {
   private:
    std::string key_;            // 单个键
    core::log_context context_;  // 多个键值对
    bool owns_context_ = false;  // 是否拥有整个上下文

   public:
    /**
     * @brief 禁止拷贝
     */
    thread_scoped_context(const thread_scoped_context&) = delete;

    /**
     * @brief 禁止移动
     */
    thread_scoped_context(thread_scoped_context&&) = delete;

    /**
     * @brief 禁止拷贝赋值
     */
    thread_scoped_context& operator=(const thread_scoped_context&) = delete;

    /**
     * @brief 禁止移动赋值
     */
    thread_scoped_context& operator=(thread_scoped_context&&) = delete;

   public:
    /**
     * @brief 构造函数，设置单个键值对
     * @param key 键名
     * @param value 值
     */
    thread_scoped_context(std::string_view key, std::string value) : key_(key) {
        put(key, std::move(value));
    }

    /**
     * @brief 构造函数，设置多个键值对
     * @param context 上下文映射
     */
    explicit thread_scoped_context(core::log_context context)
        : context_(std::move(context)), owns_context_(true) {
        for (const auto& [key, value] : context_) {
            put(key, value);
        }
    }

    /**
     * @brief 析构函数，自动清理上下文
     */
    ~thread_scoped_context() {
        if (owns_context_) {
            // 如果拥有整个上下文，清理所有设置的键
            for (const auto& [key, _] : context_) {
                remove(key);
            }
        } else {
            // 只清理单个键
            remove(key_);
        }
    }
};

}  // namespace context
}  // namespace yiicelogkit