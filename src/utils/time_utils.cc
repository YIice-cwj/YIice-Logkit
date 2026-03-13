#include "utils/time_utils.h"

namespace yiicelogkit {
namespace utils {
namespace auxiliary {
/**
 * @brief 读取字符串中的指定位数的数字
 * @param s_ptr 字符串指针
 * @param s_end 字符串结束指针
 * @param digits 读取的位数
 * @return 读取到的数字
 */
int read_digits(char*& s_ptr, char*& s_end, int digits) {
    std::string num_str{};
    int digits_d = digits;
    while (s_ptr < s_end && digits > 0) {
        if (std::isdigit(*s_ptr)) {
            num_str += *s_ptr;
            s_ptr++;
            digits--;

        } else {
            // 如果读取了字符又遇到了非数字字符，说明格式错误
            if (digits_d != digits) {
                return 0;
            }
            s_ptr++;
        }
    }
    return std::stoi(num_str);
}
}  // namespace auxiliary

/**
 * @brief 将时间戳转换为本地时间结构体
 * @param tt 时间戳
 * @return 本地时间结构体
 */
std::tm to_local_tm(std::time_t tt) {
    std::tm tm{};
#if defined(_WIN32) || defined(_WIN64)
    // Windows 平台
    localtime_s(&tm, &tt);
#else
    // 非 Windows 平台
    localtime_r(&tt, &tm);
#endif
    return tm;
}

/**
 * @brief 将时间戳转换为 UTC 时间结构体
 * @param tt 时间戳
 * @return UTC 时间结构体
 */
std::tm to_utc_tm(std::time_t tt) {
    std::tm tm{};
#if defined(_WIN32) || defined(_WIN64)
    // Windows 平台
    gmtime_s(&tm, &tt);
#else
    // 非 Windows 平台
    gmtime_r(&tt, &tm);
#endif
    return tm;
}

/**
 * @brief 将时间结构体转换为本地时间戳
 * @param tm 时间结构体
 * @return 时间戳
 */
std::time_t tm_to_local(std::tm tm) {
    return std::mktime(&tm);
}

/**
 * @brief 将时间结构体转换为UTC时间戳
 * @param tm 时间结构体
 * @return 时间戳
 */
std::time_t tm_to_utc(std::tm tm) {
#if defined(_WIN32) || defined(_WIN64)
    // Windows 平台
    return _mkgmtime(&tm);
#else
    // 非 Windows 平台
    return timegm(&tm);
#endif
}

/**
 * @brief 将时间点转换为时间戳
 * @param tp 时间点
 * @param suffix 后缀（a/ns/us/ms/s）
 * @note a : 自动根据时间点的精度选择输出后缀
 * @note ns : 纳秒
 * @note us : 微秒
 * @note ms : 毫秒
 * @note s  :  秒
 * @return 时间戳
 */
std::time_t to_time_t(sys_clock::time_point tp, std::string_view suffix) {
    if (suffix == "a") {
        /**
         * 纳秒(ns) : 19以上
         * 微秒(us) : 16 - 17位
         * 毫秒(ms) : 13 - 14位
         * 秒  (s)  : 10 - 11位
         */
        int digits = 0;
        std::time_t t = tp.time_since_epoch().count();
        while (t > 0) {
            t /= 10;
            digits++;
        }
        if (digits <= 11) {
            suffix = "s";
        } else if (digits <= 14) {
            suffix = "ms";
        } else if (digits <= 17) {
            suffix = "us";
        } else {
            suffix = "ns";
        }
    }

    if (suffix == "ns") {
        return tp.time_since_epoch().count();
    } else if (suffix == "us") {
        return std::chrono::duration_cast<std::chrono::microseconds>(
                   tp.time_since_epoch())
            .count();
    } else if (suffix == "ms") {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
                   tp.time_since_epoch())
            .count();
    } else {
        return std::chrono::duration_cast<std::chrono::seconds>(
                   tp.time_since_epoch())
            .count();
    }
}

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
sys_clock::time_point from_time_t(std::time_t tt, std::string_view suffix) {
    if (suffix == "a") {
        /**
         * 纳秒(ns) : 19以上
         * 微秒(us) : 16 - 17位
         * 毫秒(ms) : 13 - 14位
         * 秒  (s)  : 10 - 11位
         */
        int digits = 0;
        std::time_t t = tt;
        while (t > 0) {
            t /= 10;
            digits++;
        }
        if (digits <= 11) {
            suffix = "s";
        } else if (digits <= 14) {
            suffix = "ms";
        } else if (digits <= 17) {
            suffix = "us";
        } else {
            suffix = "ns";
        }
    }

    if (suffix == "ns") {
        return sys_clock::time_point(std::chrono::nanoseconds(tt));
    } else if (suffix == "us") {
        return sys_clock::time_point(std::chrono::microseconds(tt));
    } else if (suffix == "ms") {
        return sys_clock::time_point(std::chrono::milliseconds(tt));
    } else {
        return sys_clock::time_point(std::chrono::seconds(tt));
    }
}

/**
 * @brief 格式化时间点为 ISO-8601 字符串
 * @param tp 时间点
 * @param utc 是否使用 UTC 时间
 * @param with_microseconds 是否包含微秒
 * @return 格式化后的字符串
 */
std::string format_iso8601(sys_clock::time_point tp,
                           bool utc,
                           bool with_microseconds) {
    char buf[64]{};
    std::tm tm{};

    // 计算微秒数
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(
                  tp.time_since_epoch())
                  .count() %
              1000000;
    // 处理负数微秒
    if (us < 0) {
        us += 1000000;
        tm.tm_sec--;
    }

    // 转换为本地时间或 UTC 时间
    if (utc) {
        tm = to_utc_tm(to_time_t(tp, "s"));
    } else {
        tm = to_local_tm(to_time_t(tp, "s"));
    }

    // 格式化时间结构体为字符串
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);

    // 格式化微秒
    if (with_microseconds) {
        std::snprintf(buf + strlen(buf), sizeof(buf) - strlen(buf), ".%06lld",
                      us);
    }

    if (utc) {
        std::strcat(buf, "Z");
    }
    return std::string(buf, strlen(buf));
}

/**
 * @brief 解析 ISO-8601 字符串为时间点
 * @param s ISO-8601 字符串
 * @param utc 是否使用 UTC 时间
 * @return 解析后的时间点
 */
sys_clock::time_point parse_iso8601(std::string_view s, std::string_view fmt) {
    if (s.empty() || fmt.empty()) {
        return sys_clock::time_point();
    }

    std::tm tm{};
    char* fmt_ptr = const_cast<char*>(fmt.data());
    char* fmt_end = fmt_ptr + fmt.size();
    char* s_ptr = const_cast<char*>(s.data());
    char* s_end = s_ptr + s.size();
    long long us = 0;
    bool utc = false;

    // 检查是否为 UTC 时间
    if (*(s_end - 1) == 'Z') {
        utc = true;
        s_end--;
    }

    if (*(fmt_end - 1) == 'Z') {
        utc = true;
        fmt_end--;
    }

    // 解析时间字符串
    while (fmt_ptr < fmt_end && s_ptr < s_end) {
        if (*fmt_ptr == '%') {
            fmt_ptr++;
            switch (*fmt_ptr) {
                case 'Y':
                    tm.tm_year = auxiliary::read_digits(s_ptr, s_end, 4) - 1900;
                    if (tm.tm_year < 0) {
                        return sys_clock::time_point();
                    }
                    break;
                case 'm':
                    tm.tm_mon = auxiliary::read_digits(s_ptr, s_end, 2) - 1;
                    if (tm.tm_mon < 0 || tm.tm_mon > 11) {
                        return sys_clock::time_point();
                    }
                    break;
                case 'd':
                    tm.tm_mday = auxiliary::read_digits(s_ptr, s_end, 2);
                    if (tm.tm_mday < 1 || tm.tm_mday > 31) {
                        return sys_clock::time_point();
                    }
                    break;
                case 'H':
                    tm.tm_hour = auxiliary::read_digits(s_ptr, s_end, 2);
                    if (tm.tm_hour < 0 || tm.tm_hour > 23) {
                        return sys_clock::time_point();
                    }
                    break;
                case 'M':
                    tm.tm_min = auxiliary::read_digits(s_ptr, s_end, 2);
                    if (tm.tm_min < 0 || tm.tm_min > 59) {
                        return sys_clock::time_point();
                    }
                    break;
                case 'S':
                    tm.tm_sec = auxiliary::read_digits(s_ptr, s_end, 2);
                    if (tm.tm_sec < 0 || tm.tm_sec > 59) {
                        return sys_clock::time_point();
                    }
                    break;
                case 'u':
                    int count = 0;
                    while (s_ptr < s_end && !isdigit(*s_ptr)) {
                        s_ptr++;
                    }
                    while (s_ptr < s_end && count < 6 && isdigit(*s_ptr)) {
                        us = us * 10 + (*s_ptr - '0');
                        s_ptr++;
                        count++;
                    }

                    if (count == 0) {
                        return sys_clock::time_point();
                    }

                    static const int pow10[7] = {1,     10,     100,    1000,
                                                 10000, 100000, 1000000};

                    us *= pow10[6 - std::min(count, 6)];
            }
        }
        fmt_ptr++;
    }
    // 检查是否解析完时间字符串和格式字符串
    if ((fmt_ptr != fmt_end) || (s_ptr != s_end)) {
        return sys_clock::time_point();
    }

    // 转换为时间点
    if (utc) {
        return from_time_t(tm_to_utc(tm)) + std::chrono::microseconds(us);
    } else {
        return from_time_t(tm_to_local(tm)) + std::chrono::microseconds(us);
    }
}

/**
 * @brief 获取当前时间点的 ISO-8601 字符串表示
 * @param utc 是否使用 UTC 时间
 * @param with_microseconds 是否包含微秒
 * @return 当前时间点的 ISO-8601 字符串表示
 */
std::string now_iso8601(bool utc, bool with_microseconds) {
    return format_iso8601(sys_clock::now(), utc, with_microseconds);
}
/**
 * @brief 获取当前时间戳
 * @param suffix 后缀（/ns/us/ms/s）
 * @note ns : 纳秒
 * @note us : 微秒
 * @note ms : 毫秒
 * @note s  :  秒
 * @return 当前时间戳
 */
std::uint64_t now_timestamp(std::string_view suffix) {
    return to_time_t(sys_clock::now(), suffix);
}

}  // namespace utils
}  // namespace yiicelogkit