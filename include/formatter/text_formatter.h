#pragma once
#include "formatter/formatter_parse_token.h"
#include "formatter/i_log_formatter.h"

namespace yiicelogkit {
namespace formatter {
/**
 * @brief 占位符格式化器
 * @details 该类实现了将日志记录格式化为自定义占位符的功能。
 * - %t: 时间戳
 * - %l: 日志级别
 * - %f: 文件路径
 * - %n: 行号
 * - %F: 函数名
 * - %T: 线程ID
 * - %P: 进程ID
 * - %m: 日志消息
 * - %M: 日志消息（包含上下文中的所有消息）
 *    -  格式：%M 为所有上下文消息
 *    -  格式：%M{key1, key2, ...} 获取上下文中的键值对
 * - %c: 日志分类
 * - %e: 错误码
 */
class text_formatter : public i_log_formatter {
   private:
    std::string format_;                 // 格式化字符串
    std::vector<token> tokens_;          // 令牌列表
    mutable std::string formatted_log_;  // 格式化后的日志字符串

   public:
    /**
     * @brief 构造函数
     * @param format 格式化字符串
     */
    text_formatter(
        const std::string& format = "[%t]-[%l][%f:%n %F] [%T %P] %m %M %c %e");

    /**
     * @brief 析构函数
     */
    ~text_formatter();

    /**
     * @brief 格式化日志记录
     * @param record 日志记录
     * @return 格式化后的字符串
     */
    std::string format(const log_record& record) const override;

    /**
     * @brief 设置格式化字符串
     * @param format 格式化字符串
     */
    void set_format(const std::string& format) override;
};
}  // namespace formatter
}  // namespace yiicelogkit
