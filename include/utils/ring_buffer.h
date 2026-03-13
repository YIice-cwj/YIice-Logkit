#pragma once
#include <cstddef>

namespace yiicelogkit {
namespace utils {

/**
 * @brief 环形缓冲区
 * @tparam T 元素类型
 * @tparam N 缓冲区大小
 */
template <typename T, std::size_t N>
class ring_buffer {
   public:
    using value_type = T;
    using size_type = std::size_t;

   private:
    // 缓冲区数组
    value_type buffer_[N];
    // 缓冲区当前大小
    size_type size_ = 0;
    // 缓冲区头指针
    size_type head_ = 0;
    // 缓冲区尾指针
    size_type tail_ = 0;

   public:
    /**
     * @brief 构造函数
     */
    ring_buffer();

    /**
     * @brief 析构函数
     */
    ~ring_buffer();

   public:
    /**
     * @brief 索引访问操作符
     * @param index 索引
     * @return value_type& 元素引用
     */
    value_type& operator[](size_type index);

   public:
    /**
     * @brief 入队操作（拷贝语义）
     * @param value 要入队的值
     * @return true 入队成功
     * @return false 入队失败（缓冲区已满）
     */
    bool enqueue(const value_type& value);

    /**
     * @brief 入队操作（移动语义）
     * @param value 要入队的值
     * @return true 入队成功
     * @return false 入队失败（缓冲区已满）
     */
    bool enqueue(value_type&& value);

    /**
     * @brief 出队操作（拷贝语义）
     * @param value 出队的值
     * @return true 出队成功
     * @return false 出队失败（缓冲区为空）
     */
    bool dequeue(value_type& value);

    /**
     * @brief 出队操作（移动语义）
     * @param value 出队的值
     * @return true 出队成功
     * @return false 出队失败（缓冲区为空）
     */
    bool dequeue(value_type&& value);

    /**
     * @brief 检查缓冲区是否为空
     * @return true 缓冲区为空
     * @return false 缓冲区不为空
     */
    bool empty() const;

    /**
     * @brief 获取缓冲区当前大小
     * @return size_type 缓冲区当前大小
     */
    size_type size() const;

    /**
     * @brief 清空缓冲区
     */
    void clear();

    /**
     * @brief 检查缓冲区是否已满
     * @return true 缓冲区已满
     * @return false 缓冲区未满
     */
    bool full() const;
};

}  // namespace utils
}  // namespace yiicelogkit
#include "utils/ring_buffer.tcc"