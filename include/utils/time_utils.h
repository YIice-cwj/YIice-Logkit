#pragma once
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <map>
#include <regex>
#include <string>

/**
 * @brief 时间工具
 */
namespace yiicelogkit {
namespace utils {

// 系统时钟
using sys_clock = std::chrono::system_clock;

/**
 * @brief 将时间戳转换为本地时间结构体
 * @param tt 时间戳
 * @return 本地时间结构体
 */
std::tm to_local_tm(std::time_t tt);

/**
 * @brief 将时间戳转换为 UTC 时间结构体
 * @param tt 时间戳
 * @return UTC 时间结构体
 */
std::tm to_utc_tm(std::time_t tt);

/**
 * @brief 将时间结构体转换为本地时间戳
 * @param tm 时间结构体
 * @return 时间戳
 */
std::time_t tm_to_local(std::tm tm);

/**
 * @brief 将时间结构体转换为UTC时间戳
 * @param tm 时间结构体
 * @return 时间戳
 */
std::time_t tm_to_utc(std::tm tm);

/**
 * @brief 将时间点转换为时间戳
 * @param tp 时间点
 * @param suffix 后缀（a/ns/us/ms/s）
 * @note a : 自动根据时间点的精度选择后缀(输出时间戳和前缀一致)
 * @note ns : 纳秒
 * @note us : 微秒
 * @note ms : 毫秒
 * @note s  :  秒
 * @return 时间戳
 */
std::time_t to_time_t(sys_clock::time_point tp, std::string_view suffix = "a");

/**
 * @brief 将时间戳转换为时间点
 * @param tt 时间戳
 * @param suffix 后缀（a/ns/us/ms/s）
 * @note a : 自动根据时间点的精度选择后缀
 * @note ns : 纳秒
 * @note us : 微秒
 * @note ms : 毫秒
 * @note s  :  秒
 * @return 时间点
 */
sys_clock::time_point from_time_t(std::time_t tt,
                                  std::string_view suffix = "a");

/**
 * @brief 格式化时间点为 ISO-8601 字符串
 * @param tp 时间点
 * @param utc 是否使用 UTC 时间
 * @param with_microseconds 是否包含微秒
 * @return 格式化后的字符串
 */
std::string format_iso8601(sys_clock::time_point tp,
                           bool utc = false,
                           bool with_microseconds = false);

/**
 * @brief 解析 ISO-8601 字符串为时间点
 * @param s ISO-8601 字符串
 * @param fmt 解析格式
 * @note
 * %Y : 四位数年份
 * %m : 两位数月份
 * %d : 两位数日期
 * %H : 两位数小时
 * %M : 两位数分钟
 * %S : 两位数秒
 * %u : 微秒（6位）
 * Z : 时区偏移量（Z 表示 UTC 时间）必须在字符串末尾
 * @return 解析后的时间点
 */
sys_clock::time_point parse_iso8601(std::string_view s,
                                    std::string_view fmt = "%Y-%m-%d %H:%M:%S");

/**
 * @brief 获取当前时间点的 ISO-8601 字符串表示
 * @param utc 是否使用 UTC 时间
 * @param with_microseconds 是否包含微秒
 * @return 当前时间点的 ISO-8601 字符串表示
 */
std::string now_iso8601(bool utc = false, bool with_microseconds = false);

/**
 * @brief 获取当前时间戳
 * @param suffix 后缀（/ns/us/ms/s）
 * @note ns : 纳秒
 * @note us : 微秒
 * @note ms : 毫秒
 * @note s  :  秒
 * @return 当前时间戳
 */
std::uint64_t now_timestamp(std::string_view suffix = "s");

}  // namespace utils
}  // namespace yiicelogkit