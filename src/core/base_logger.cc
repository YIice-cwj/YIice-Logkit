#include "core/base_logger.h"

#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace yiicelogkit {
namespace core {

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
log_record base_logger::create_log_record(core::log_level level,
                                          std::string message,
                                          std::string_view category,
                                          log_context context,
                                          int error_code,
                                          source_location location) {
    // 获取协程
    uint64_t process_id = 0;
#ifdef _WIN32
    process_id = static_cast<uint64_t>(GetCurrentProcessId());
#elif defined(__unix__) || defined(__APPLE__)
    process_id = static_cast<uint64_t>(getpid());
#endif

    // 合并线程上下文和局部上下文（局部上下文覆盖线程上下文）
    auto merged_context = context::merge(context);

    // 创建日志记录
    log_record record(
        level, location.file_name, location.line_number, location.function_name,
        static_cast<uint64_t>(
            std::hash<std::thread::id>{}(std::this_thread::get_id())),
        process_id, message, merged_context, category, error_code);
    return record;
}

/**
 * @brief 开启异步日志输出
 */
void base_logger::enable_async() {
    set_async(true);
    flush();
    std::lock_guard<std::mutex> lock(sinks_mutex_);
    for (int i = 0; i < sinks_.size(); ++i) {
        sinks_[i] = async_sink_decorator_ptr(
            std::make_shared<async_sink_decorator_t>(sinks_[i]));
    }
}

/**
 * @brief 关闭异步日志输出
 */
void base_logger::disable_async() {
    if (!async_.load(std::memory_order_acquire)) {
        return;
    }
    set_async(false);
    flush();
    std::lock_guard<std::mutex> lock(sinks_mutex_);
    for (int i = 0; i < sinks_.size(); ++i) {
        // 关闭异步sink
        sinks_[i]->set_enabled(false);
        // 恢复同步sink
        sinks_[i] = std::dynamic_pointer_cast<async_sink_decorator_t>(sinks_[i])
                        ->sink();
    }
}

/**
 * @brief 构造函数（带自定义格式化器）
 * @param log_level 日志级别
 * @param default_formatter 默认格式化器接口
 * @param async_options 异步日志输出选项
 */
base_logger::base_logger(core::log_level log_level,
                         formatter_ptr default_formatter,
                         async_options async_options)
    : sinks_(),
      filters_(),
      log_level_(log_level),
      async_(false),
      enabled_(true),
      sinks_mutex_(),
      filters_mutex_() {
    // 创建默认的控制台sink
    auto console_sink = std::make_shared<sink::console_sink>(default_formatter);
    // 添加默认的控制台sink
    add_sink(console_sink);
}

/**
 * @brief 析构函数
 */
base_logger::~base_logger() {
    std::lock_guard<std::mutex> sinks_lock(sinks_mutex_);
    std::lock_guard<std::mutex> filters_lock(filters_mutex_);
    sinks_.clear();
    filters_.clear();
}

/**
 * @brief 日志记录函数
 * @param level 日志级别
 * @param message 日志消息
 * @param category 日志分类
 * @param context 日志上下文
 * @param error_code 错误码
 */
void base_logger::log(core::log_level level,
                      std::string message,
                      std::string_view category,
                      log_context context,
                      int error_code,
                      source_location location) {
    // 使用原子操作读取日志级别
    if (level < log_level_.load(std::memory_order_acquire)) {
        return;
    }

    // 创建日志记录
    auto record = create_log_record(level, message, category, context,
                                    error_code, location);

    // 过滤日志记录 - 如果任何过滤器不允许，则丢弃日志
    std::vector<filter_ptr> filters_copy;
    {
        std::lock_guard<std::mutex> lock(filters_mutex_);
        filters_copy = filters_;
    }
    for (const auto& filter : filters_copy) {
        if (!filter->allow(record)) {
            return;
        }
    }

    // 调用所有注册的日志接收器
    std::vector<sink_ptr> sinks_copy;
    {
        std::lock_guard<std::mutex> lock(sinks_mutex_);
        sinks_copy = sinks_;
    }
    for (const auto& sink : sinks_copy) {
        // 调用日志接收器的写入方法
        sink->write(record);
    }
}

/**
 * @brief 追踪日志记录
 * @param message 日志消息
 * @param category 日志分类
 * @param context 日志上下文
 * @param error_code 错误码
 */
void base_logger::trace(std::string message,
                        std::string_view category,
                        log_context context,
                        int error_code,
                        source_location location) {
    log(core::log_level::trace, message, category, context, error_code,
        location);
}

/**
 * @brief 调试日志记录
 * @param message 日志消息
 * @param category 日志分类
 * @param context 日志上下文
 * @param error_code 错误码
 */
void base_logger::debug(std::string message,
                        std::string_view category,
                        log_context context,
                        int error_code,
                        source_location location) {
    log(core::log_level::debug, message, category, context, error_code,
        location);
}

/**
 * @brief 信息日志记录
 * @param message 日志消息
 * @param category 日志分类
 * @param context 日志上下文
 * @param error_code 错误码
 */
void base_logger::info(std::string message,
                       std::string_view category,
                       log_context context,
                       int error_code,
                       source_location location) {
    log(core::log_level::info, message, category, context, error_code,
        location);
}

/**
 * @brief 警告日志记录
 * @param message 日志消息
 * @param category 日志分类
 * @param context 日志上下文
 * @param error_code 错误码
 */
void base_logger::warn(std::string message,
                       std::string_view category,
                       log_context context,
                       int error_code,
                       source_location location) {
    log(core::log_level::warn, message, category, context, error_code,
        location);
}

/**
 * @brief 错误日志记录
 * @param message 日志消息
 * @param category 日志分类
 * @param context 日志上下文
 * @param error_code 错误码
 */
void base_logger::error(std::string message,
                        std::string_view category,
                        log_context context,
                        int error_code,
                        source_location location) {
    log(core::log_level::error, message, category, context, error_code,
        location);
}

/**
 * @brief 严重错误日志记录
 * @param message 日志消息
 * @param category 日志分类
 * @param context 日志上下文
 * @param error_code 错误码
 */
void base_logger::fatal(std::string message,
                        std::string_view category,
                        log_context context,
                        int error_code,
                        source_location location) {
    log(core::log_level::fatal, message, category, context, error_code,
        location);
}

/**
 * @brief 添加日志输出目标
 * @param sink 日志输出目标
 */
void base_logger::add_sink(sink_ptr sink) {
    std::lock_guard<std::mutex> lock(sinks_mutex_);
    sinks_.push_back(sink);
}

/**
 * @brief 移除日志输出目标
 * @param sink 日志输出目标
 */
void base_logger::remove_sink(sink_ptr sink) {
    std::lock_guard<std::mutex> lock(sinks_mutex_);
    sinks_.erase(std::remove(sinks_.begin(), sinks_.end(), sink), sinks_.end());
}

/**
 * @brief 获取所有日志输出目标
 * @return 日志输出目标列表
 */
std::vector<base_logger::sink_ptr> base_logger::sinks() const {
    std::lock_guard<std::mutex> lock(sinks_mutex_);
    return sinks_;
}

/**
 * @brief 添加日志过滤函数
 * @param filter 日志过滤函数
 */
void base_logger::add_filter(filter_ptr filter) {
    std::lock_guard<std::mutex> lock(filters_mutex_);
    filters_.push_back(filter);
}

void base_logger::remove_filter(filter_ptr filter) {
    std::lock_guard<std::mutex> lock(filters_mutex_);
    filters_.erase(std::remove(filters_.begin(), filters_.end(), filter),
                   filters_.end());
}

/**
 * @brief 获取所有日志过滤函数
 * @return 日志过滤函数列表
 */
std::vector<base_logger::filter_ptr> base_logger::filters() const {
    std::lock_guard<std::mutex> lock(filters_mutex_);
    return filters_;
}

/**
 * @brief 获取日志级别
 * @return 日志级别
 */
core::log_level base_logger::log_level() const {
    return log_level_.load(std::memory_order_acquire);
}

/**
 * @brief 设置日志级别
 * @param log_level 日志级别
 */
void base_logger::set_log_level(core::log_level log_level) {
    log_level_.store(log_level, std::memory_order_release);
}

void base_logger::flush() {
    std::vector<sink_ptr> sinks_copy;
    {
        std::lock_guard<std::mutex> lock(sinks_mutex_);
        sinks_copy = sinks_;
    }
    for (const auto& sink : sinks_copy) {
        sink->flush();
    }
}

/**
 * @brief 获取日志输出是否启用
 * @return 是否启用日志输出
 */
bool base_logger::enabled() const {
    return enabled_.load(std::memory_order_acquire);
}

/**
 * @brief 设置日志输出是否启用
 * @param enabled 是否启用日志输出
 */
void base_logger::set_enabled(bool enabled) {
    enabled_.store(enabled, std::memory_order_release);
    std::lock_guard<std::mutex> lock(sinks_mutex_);
    for (const auto& sink : sinks_) {
        if (!sink)
            continue;
        sink->set_enabled(enabled);
    }
}

/**
 * @brief 获取是否启用异步日志输出
 * @return 是否启用异步日志输出
 */
bool base_logger::async() const {
    return async_.load(std::memory_order_acquire);
}

/**
 * @brief 启用异步日志输出
 * @param async 是否启用异步日志输出
 */
void base_logger::set_async(bool async) {
    async_.store(async, std::memory_order_release);
    std::lock_guard<std::mutex> lock(sinks_mutex_);
    // 如果异步状态没有改变，直接返回
    if (async == async_) {
        return;
    }

    // 如果启用异步日志输出，需要设置所有sink为异步
    if (async) {
        enable_async();
    } else {
        disable_async();
    }
}

/**
 * @brief 获取异步日志输出选项
 * @return 异步日志输出选项
 */
async_options base_logger::async_option() const {
    std::shared_lock<std::shared_mutex> lock(config_mutex_);
    return async_options_;
}

/**
 * @brief 设置异步日志输出选项
 * @param async_options 异步日志输出选项
 */
void base_logger::set_async_option(async_options async_options) {
    std::lock_guard<std::shared_mutex> lock(config_mutex_);
    async_options_ = async_options;
}

}  // namespace core
}  // namespace yiicelogkit