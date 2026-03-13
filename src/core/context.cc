#include "core/context.h"
#include <mutex>

namespace yiicelogkit {
namespace context {

/**
 * @brief 获取线程局部的上下文存储
 * @return 当前线程的上下文引用
 */
core::log_context& get_local_context() {
    // 使用thread_local确保每个线程有自己的上下文存储
    static thread_local core::log_context context;
    return context;
}

/**
 * @brief 向当前线程的上下文存储中添加或更新键值对
 * @param key 键（字符串视图）
 * @param value 值（字符串）
 */
void put(std::string_view key, std::string value) {
    get_local_context()[std::string(key)] = std::move(value);
}

/**
 * @brief 从当前线程的上下文存储中移除指定键
 * @param key 键（字符串视图）
 */
void remove(std::string_view key) {
    auto& context = get_local_context();
    auto it = context.find(std::string(key));
    if (it != context.end()) {
        context.erase(it);
    }
}

/**
 * @brief 清空当前线程的上下文存储
 */
void clear() {
    get_local_context().clear();
}

/**
 * @brief 获取当前线程的上下文存储副本
 * @return 当前线程的上下文副本
 */
core::log_context current() {
    return get_local_context();
}

/**
 * @brief 合并当前线程上下文和局部上下文
 * @param local_context 局部上下文（键值对）
 * @return 合并后的上下文副本
 */
core::log_context merge(const core::log_context& local_context) {
    // 先拷贝线程上下文
    auto merged = current();

    // 然后用局部上下文覆盖（如果有相同键）
    for (const auto& [key, value] : local_context) {
        merged[key] = value;
    }

    return merged;
}

}  // namespace context
}  // namespace yiicelogkit