#pragma once
#include <chrono>
#include <filesystem>
#include <string>
#include <unordered_map>

namespace yiicelogkit {
namespace core {
/**
 * @brief 日志级别
 */
enum class log_level : int {
    trace = 0,
    debug = 1,
    info = 2,
    warn = 3,
    error = 4,
    fatal = 5
};

/**
 * @brief 日志上下文
 */
using log_context = std::unordered_map<std::string, std::string>;

/**
 * @brief 日志事件
 */
struct log_record {
    std::chrono::system_clock::time_point timestamp;  // 时间戳
    log_level level;                                  // 日志级别
    std::filesystem::path file_name;                  // 文件名
    uint32_t line_number;                             // 行号
    std::string_view function_name;                   // 函数名
    uint64_t thread_id;                               // 线程ID
    uint64_t process_id;                              // 进程ID
    std::string message;                              // 日志消息
    log_context context;                              // 日志上下文
    std::string_view category;                        // 日志分类
    int error_code = 0;                               // 错误码

    /**
     * @brief 构造函数
     * @param level 日志级别
     * @param file_name 文件名
     * @param line_number 行号
     * @param function_name 函数名
     * @param thread_id 线程ID
     * @param process_id 进程ID
     * @param message 日志消息
     * @param context 日志上下文
     * @param category 日志分类
     * @param error_code 错误码
     */
    log_record(log_level level,
               std::filesystem::path file_name,
               uint32_t line_number,
               std::string_view function_name,
               uint64_t thread_id,
               uint64_t process_id,
               std::string message,
               log_context context = {},
               std::string_view category = "",
               int error_code = 0)
        : timestamp(std::chrono::system_clock::now()),
          level(level),
          file_name(std::move(file_name)),
          line_number(line_number),
          function_name(std::move(function_name)),
          thread_id(thread_id),
          process_id(process_id),
          message(std::move(message)),
          context(std::move(context)),
          category(category),
          error_code(error_code) {}
};

/**
 * @brief 队列满策略
 */
enum class overflow_policy {
    drop_oldest,  // 丢弃旧记录
    drop_new,     // 丢弃新记录
    block         // 阻塞等待
};

/**
 * @brief 异步日志选项
 */
struct async_options {
    size_t queue_capacity = 65536;                 // 队列容量
    size_t batch_size = 64;                        // 每次批处理记录数
    std::chrono::milliseconds flush_interval{10};  // 刷新间隔
    overflow_policy on_overflow =
        overflow_policy::drop_oldest;                  // 队列满时的处理策略
    size_t worker_threads = 1;                         // 默认单线程保证局部顺序
    std::chrono::milliseconds shutdown_timeout{2000};  // 关闭超时时间
};

}  // namespace core
}  // namespace yiicelogkit