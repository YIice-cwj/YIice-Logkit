#include "utils/ring_buffer.h"
namespace yiicelogkit {
namespace utils {

/**
 * @brief 构造函数
 */
template <typename T, std::size_t N>
ring_buffer<T, N>::ring_buffer() : head_(0), tail_(0), size_(0) {}

/**
 * @brief 析构函数
 */
template <typename T, std::size_t N>
ring_buffer<T, N>::~ring_buffer() {}

/**
 * @brief 索引访问操作符
 * @param index 索引
 * @return value_type& 元素引用
 */
template <typename T, std::size_t N>
typename ring_buffer<T, N>::value_type& ring_buffer<T, N>::operator[](
    size_type index) {
    return buffer_[(head_ + index) % N];
}

/**
 * @brief 入队操作（拷贝语义）
 * @param value 要入队的值
 * @return true 入队成功
 * @return false 入队失败（缓冲区已满）
 */
template <typename T, std::size_t N>
bool ring_buffer<T, N>::enqueue(const value_type& value) {
    if (full())
        return false;
    buffer_[tail_] = value;
    tail_ = (tail_ + 1) % N;
    ++size_;
    return true;
}

/**
 * @brief 入队操作（移动语义）
 * @param value 要入队的值
 * @return true 入队成功
 * @return false 入队失败（缓冲区已满）
 */
template <typename T, std::size_t N>
bool ring_buffer<T, N>::enqueue(value_type&& value) {
    if (full())
        return false;
    buffer_[tail_] = std::move(value);
    tail_ = (tail_ + 1) % N;
    ++size_;
    return true;
}

/**
 * @brief 出队操作（拷贝语义）
 * @param value 出队的值
 * @return true 出队成功
 * @return false 出队失败（缓冲区为空）
 */
template <typename T, std::size_t N>
bool ring_buffer<T, N>::dequeue(value_type& value) {
    if (empty())
        return false;
    value = std::move(buffer_[head_]);
    head_ = (head_ + 1) % N;
    --size_;
    return true;
}

/**
 * @brief 出队操作（移动语义）
 * @param value 出队的值
 * @return true 出队成功
 * @return false 出队失败（缓冲区为空）
 */
template <typename T, std::size_t N>
bool ring_buffer<T, N>::dequeue(value_type&& value) {
    if (empty())
        return false;
    value = std::move(buffer_[head_]);
    head_ = (head_ + 1) % N;
    --size_;
    return true;
}

/**
 * @brief 检查缓冲区是否为空
 * @return true 缓冲区为空
 * @return false 缓冲区不为空
 */
template <typename T, std::size_t N>
bool ring_buffer<T, N>::empty() const {
    return size_ == 0;
}

/**
 * @brief 获取缓冲区当前大小
 * @return size_type 缓冲区当前大小
 */
template <typename T, std::size_t N>
typename ring_buffer<T, N>::size_type ring_buffer<T, N>::size() const {
    return size_;
}

/**
 * @brief 清空缓冲区
 */
template <typename T, std::size_t N>
void ring_buffer<T, N>::clear() {
    head_ = 0;
    tail_ = 0;
    size_ = 0;
}

/**
 * @brief 检查缓冲区是否已满
 * @return true 缓冲区已满
 * @return false 缓冲区未满
 */
template <typename T, std::size_t N>
bool ring_buffer<T, N>::full() const {
    return size_ == N;
}

}  // namespace utils
}  // namespace yiicelogkit