#pragma once
#include <atomic>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <vector>
#include "core/context.h"
#include "core/i_logger.h"
#include "core/source_location.h"
#include "core/types.h"
#include "filter/filter.h"
#include "formatter/formatter.h"
#include "sink/sink.h"

namespace yiicelogkit {
namespace core {
/**
 * @brief 基础日志记录器
 */
class base_logger : public i_logger {
   public:
    using sink_ptr = i_logger::sink_ptr;
    using filter_ptr = i_logger::filter_ptr;
    using formatter_ptr = i_logger::formatter_ptr;
    using async_sink_decorator_t = sink::async_sink_decorator;
    using async_sink_decorator_ptr = std::shared_ptr<async_sink_decorator_t>;

   private:
    std::vector<sink_ptr> sinks_;             // 日志输出目标列表
    std::vector<filter_ptr> filters_;         // 日志过滤函数列表
    std::atomic<core::log_level> log_level_;  // 日志级别
    async_options async_options_;             // 异步日志输出选项
    std::atomic<bool> async_;                 // 是否异步输出日志
    std::atomic<bool> enabled_;               // 是否启用日志输出
    mutable std::mutex sinks_mutex_;          // 保护sinks_的互斥锁
    mutable std::mutex filters_mutex_;        // 保护filters_的互斥锁
    mutable std::shared_mutex config_mutex_;  // 保护读写配置的共享互斥锁

   private:
    /**
     * @brief 创建日志记录
     * @param level 日志级别
     * @param message 日志消息
     * @param category 日志分类
     * @param context 日志上下文
     * @param error_code 错误码
     * @param location 日志位置
     * @return log_record 日志记录
     */
    log_record create_log_record(core::log_level level,
                                 std::string message,
                                 std::string_view category,
                                 log_context context,
                                 int error_code,
                                 source_location location);

    /**
     * @brief 开启异步日志输出
     */
    void enable_async();

    /**
     * @brief 关闭异步日志输出
     */
    void disable_async();

   public:
    /**
     * @brief 构造函数（带自定义格式化器）
     * @param log_level 日志级别
     * @param default_formatter 默认格式化器接口
     */
    base_logger(core::log_level log_level = core::log_level::info,
                formatter_ptr default_formatter =
                    std::make_shared<formatter::console_formatter>(),
                async_options async_options = {});

    /**
     * @brief 析构函数
     */
    virtual ~base_logger();

   public:
    /**
     * @brief 日志记录函数
     * @param level 日志级别
     * @param message 日志消息
     * @param category 日志分类
     * @param context 日志上下文
     * @param error_code 错误码
     */
    virtual void log(
        core::log_level level,
        std::string message,
        std::string_view category = "",
        log_context context = {},
        int error_code = 0,
        source_location location = source_location::current()) override;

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
        source_location location = source_location::current()) override;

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
        source_location location = source_location::current()) override;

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
        source_location location = source_location::current()) override;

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
        source_location location = source_location::current()) override;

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
        source_location location = source_location::current()) override;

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
        source_location location = source_location::current()) override;

    /**
     * @brief 刷新日志输出
     */
    virtual void flush() override;

    /**
     * @brief 添加日志输出目标
     * @param sink 日志输出目标
     */
    virtual void add_sink(sink_ptr sink) override;

    /**
     * @brief 移除日志输出目标
     * @param sink 日志输出目标
     */
    virtual void remove_sink(sink_ptr sink) override;

    /**
     * @brief 获取所有日志输出目标
     * @return 日志输出目标列表
     */
    virtual std::vector<sink_ptr> sinks() const override;

    /**
     * @brief 添加日志过滤函数
     * @param filter 日志过滤
     */
    virtual void add_filter(filter_ptr filter) override;

    /**
     * @brief 移除日志过滤函数
     * @param filter 日志过滤函数
     */
    virtual void remove_filter(filter_ptr filter) override;

    /**
     * @brief 获取所有日志过滤函数
     * @return 日志过滤函数列表
     */
    virtual std::vector<filter_ptr> filters() const override;

    /**
     * @brief 获取日志级别
     * @return 日志级别
     */
    virtual core::log_level log_level() const override;

    /**
     * @brief 设置日志级别
     * @param log_level 日志级别
     */
    virtual void set_log_level(core::log_level log_level) override;

    /**
     * @brief 获取日志输出是否启用
     * @return 是否启用日志输出
     */
    virtual bool enabled() const override;

    /**
     * @brief 设置日志输出是否启用
     * @param enabled 是否启用日志输出
     */
    virtual void set_enabled(bool enabled) override;

    /**
     * @brief 获取是否启用异步日志输出
     * @return 是否启用异步日志输出
     */
    virtual bool async() const override;

    /**
     * @brief 启用异步日志输出
     * @param async 是否启用异步日志输出
     */
    virtual void set_async(bool async) override;

    /**
     * @brief 获取异步日志输出选项
     * @return 异步日志输出选项
     */
    virtual async_options async_option() const override;

    /**
     * @brief 设置异步日志输出选项
     * @param async_options 异步日志输出选项
     */
    virtual void set_async_option(async_options async_options) override;
};

/**
 * @brief 用于日志记录的全局日志记录器实例
 */
static inline base_logger::logger_ptr logger;
}  // namespace core
}  // namespace yiicelogkit