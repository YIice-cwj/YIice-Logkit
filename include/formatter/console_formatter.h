#pragma once
#include "formatter/formatter_parse_token.h"
#include "formatter/i_color_formatter.h"

namespace yiicelogkit {
namespace formatter {

/**
 * @brief 控制台日志格式化器
 * @details
 * 在占位符格式化器的基础上，添加了对日志级别、线程ID、进程ID等的格式化支持，以及颜色输出功能。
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
class console_formatter : public i_color_formatter {
   public:
    using log_record = i_log_formatter::log_record;
    using ptr_shared = std::shared_ptr<console_formatter>;
    using color_map = i_color_formatter::color_map;

   private:
    color_map color_map_;                // 颜色映射表
    std::string format_;                 // 格式化字符串
    bool color_enabled_;                 // 是否启用颜色输出
    std::vector<token> tokens_;          // 令牌列表
    mutable std::string formatted_log_;  // 格式化后的日志字符串

    /**
     * @brief 应用颜色到文本
     * @param text 要着色的文本
     * @param record 日志记录
     * @param kind 令牌类型
     * @return 着色后的文本
     */
    std::string apply_color(const std::string& text,
                            const log_record& record,
                            token_kind kind) const;

    /**
     * @brief 处理单个令牌
     * @param token 令牌
     * @param record 日志记录
     * @return 处理后的字符串
     */
    std::string process_token(const token& token,
                              const log_record& record) const;

   public:
    static const color_map default_color_map;  // 默认颜色映射表

   public:
    /**
     * @brief 构造函数
     * @param formatter 日志格式化器
     * @param color_map 颜色映射表，用于根据日志级别设置控制台输出颜色
     * @param color_enabled 是否启用颜色输出
     */
    console_formatter(
        const std::string& format = "[%t]-[%l][%f:%n %F] [%T %P] %m %M %c %e",
        color_map color_map = default_color_map,
        bool color_enabled = true);

    /**
     * @brief 析构函数
     */
    ~console_formatter();

   public:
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

    /**
     * @brief 设置颜色映射表
     * @param color_map 颜色映射表
     */
    void set_color_map(color_map color_map) override;

    /**
     * @brief 设置是否启用颜色输出
     * @param color_enabled 是否启用颜色输出
     */
    void set_color_enabled(bool color_enabled) override;
};

}  // namespace formatter
}  // namespace yiicelogkit