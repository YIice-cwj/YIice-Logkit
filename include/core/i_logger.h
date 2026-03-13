#pragma once
#include <memory>
#include <vector>
#include "core/source_location.h"
#include "core/types.h"

namespace yiicelogkit {
namespace sink {
class i_log_sink;
}

namespace filter {
class i_log_filter;
}

namespace formatter {
class i_log_formatter;
}

namespace core {
/**
 * @brief 日志记录器接口
 */
class i_logger {
   public:
    using logger_ptr = std::shared_ptr<i_logger>;
    using sink_ptr = std::shared_ptr<sink::i_log_sink>;
    using filter_ptr = std::shared_ptr<filter::i_log_filter>;
    using formatter_ptr = std::shared_ptr<formatter::i_log_formatter>;

   public:
    /**
     * @brief 析构函数
     */
    virtual ~i_logger() = default;

   public:
    /**
     * @brief 日志记录函数
     * @param level 日志级别
     * @param message 日志消息
     * @param category 日志分类
     * @param context 日志上下文
     * @param error_code 错误码
     */
    virtual void log(core::log_level level,
                     std::string message,
                     std::string_view category = "",
                     log_context context = {},
                     int error_code = 0,
                     source_location location = source_location::current()) = 0;

    /**
     * @brief 追踪日志记录
     * @param message 日志消息
     * @param category 日志分类
     * @param context 日志上下文
     * @param error_code 错误码
     */
    virtual void trace(
        std::string message,
        std::string_view category = "",
        log_context context = {},
        int error_code = 0,
        source_location location = source_location::current()) = 0;

    /**
     * @brief 调试日志记录
     * @param message 日志消息
     * @param category 日志分类
     * @param context 日志上下文
     * @param error_code 错误码
     */
    virtual void debug(
        std::string message,
        std::string_view category = "",
        log_context context = {},
        int error_code = 0,
        source_location location = source_location::current()) = 0;

    /**
     * @brief 信息日志记录
     * @param message 日志消息
     * @param category 日志分类
     * @param context 日志上下文
     * @param error_code 错误码
     */
    virtual void info(
        std::string message,
        std::string_view category = "",
        log_context context = {},
        int error_code = 0,
        source_location location = source_location::current()) = 0;

    /**
     * @brief 警告日志记录
     * @param message 日志消息
     * @param category 日志分类
     * @param context 日志上下文
     * @param error_code 错误码
     */
    virtual void warn(
        std::string message,
        std::string_view category = "",
        log_context context = {},
        int error_code = 0,
        source_location location = source_location::current()) = 0;

    /**
     * @brief 错误日志记录
     * @param message 日志消息
     * @param category 日志分类
     * @param context 日志上下文
     * @param error_code 错误码
     */
    virtual void error(
        std::string message,
        std::string_view category = "",
        log_context context = {},
        int error_code = 0,
        source_location location = source_location::current()) = 0;

    /**
     * @brief 严重错误日志记录
     * @param message 日志消息
     * @param category 日志分类
     * @param context 日志上下文
     * @param error_code 错误码
     */
    virtual void fatal(
        std::string message,
        std::string_view category = "",
        log_context context = {},
        int error_code = 0,
        source_location location = source_location::current()) = 0;

    /**
     * @brief 刷新日志输出
     */
    virtual void flush() = 0;

    /**
     * @brief 添加日志输出目标
     * @param sink 日志输出目标
     */
    virtual void add_sink(sink_ptr sink) = 0;

    /**
     * @brief 移除日志输出目标
     * @param sink 日志输出目标
     */
    virtual void remove_sink(sink_ptr sink) = 0;

    /**
     * @brief 获取所有日志输出目标
     * @return 日志输出目标列表
     */
    virtual std::vector<sink_ptr> sinks() const = 0;

    /**
     * @brief 添加日志过滤函数
     * @param filter 日志过滤
     */
    virtual void add_filter(filter_ptr filter) = 0;

    /**
     * @brief 移除日志过滤函数
     * @param filter 日志过滤函数
     */
    virtual void remove_filter(filter_ptr filter) = 0;

    /**
     * @brief 获取所有日志过滤函数
     * @return 日志过滤函数列表
     */
    virtual std::vector<filter_ptr> filters() const = 0;

    /**
     * @brief 获取日志级别
     * @return 日志级别
     */
    virtual core::log_level log_level() const = 0;

    /**
     * @brief 设置日志级别
     * @param log_level 日志级别
     */
    virtual void set_log_level(core::log_level log_level) = 0;

    /**
     * @brief 获取日志输出是否启用
     * @return 是否启用日志输出
     */
    virtual bool enabled() const = 0;

    /**
     * @brief 设置日志输出是否启用
     * @param enabled 是否启用日志输出
     */
    virtual void set_enabled(bool enabled) = 0;

    /**
     * @brief 获取是否启用异步日志输出
     * @return 是否启用异步日志输出
     */
    virtual bool async() const = 0;

    /**
     * @brief 启用异步日志输出
     * @param async 是否启用异步日志输出
     */
    virtual void set_async(bool async) = 0;

    /**
     * @brief 获取异步日志输出选项
     * @return 异步日志输出选项
     */
    virtual async_options async_option() const = 0;

    /**
     * @brief 设置异步日志输出选项
     * @param async_options 异步日志输出选项
     */
    virtual void set_async_option(async_options async_options) = 0;
};
}  // namespace core
}  // namespace yiicelogkit