#pragma once
#include "formatter/formatter_parse_token.h"
#include "formatter/i_log_formatter.h"

namespace yiicelogkit {
namespace formatter {
/**
 * @brief JSON日志格式化器
 * @details 将日志记录格式化为JSON字符串
 * 占位符：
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
 * @code
 *      根据格式化字符串，将日志记录格式化为JSON字符串
 *      %t %l %f %n %F %T %P %m %M %c %e
 * 示例：
 * @code
 *      {"timestamp": "2023-08-15 14:30:00",
 *       "level": "INFO",
 *       "file": "example.cpp",
 *       "line": 100,
 *       "function": "main",
 *       "thread_id": 12345,
 *       "process_id": 6789,
 *       "message": "Hello, World!",
 *       "category": "example",
 *       "error_code": 0
 *      }
 * @endcode
 */
class json_formatter : public i_log_formatter {
   private:
    std::string format_;                 // 格式化字符串
    std::vector<token> tokens_;          // 令牌列表
    mutable std::string formatted_log_;  // 格式化后的日志字符串

   public:
    /**
     * @brief 构造函数
     * @param format 格式化字符串
     */
    json_formatter(
        const std::string& format = "%t %l %f %n %F %T %P %m %M %c %e");

    /**
     * @brief 析构函数
     */
    ~json_formatter();

   public:
    /**
     * @brief 格式化日志记录
     * @param record 要格式化的日志记录
     * @return 格式化后的JSON字符串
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