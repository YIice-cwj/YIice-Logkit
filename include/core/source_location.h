#pragma once
#include <filesystem>
#include <string>

namespace yiicelogkit {
namespace core {

/**
 * @brief 日志来源位置
 */
struct source_location {
    std::filesystem::path file_name;  // 文件名
    uint32_t line_number;             // 行号
    std::string_view function_name;   // 函数名

    /**
     * @brief 构造函数
     * @param file_name 文件名
     * @param line_number 行号
     * @param function_name 函数名
     */
    source_location(std::filesystem::path file_name,
                    uint32_t line_number,
                    std::string_view function_name)
        : file_name(std::move(file_name)),
          line_number(line_number),
          function_name(function_name) {}

// 编译器内建兼容（GCC/Clang/MinGW 首选；MSVC 旧版回退）
#if defined(__clang__) || defined(__GNUC__)
#define YIICELOGKIT_SRC_FILE() __builtin_FILE()
#define YIICELOGKIT_SRC_FUNC() __builtin_FUNCTION()
#define YIICELOGKIT_SRC_LINE() __builtin_LINE()
#elif defined(_MSC_VER)
// MSVC 旧版没有 __builtin_*，回退到宏（会定位到头文件）
#define YIICELOGKIT_SRC_FILE() __FILE__
#define YIICELOGKIT_SRC_FUNC() __FUNCTION__
#define YIICELOGKIT_SRC_LINE() __LINE__
#else
#define YIICELOGKIT_SRC_FILE() __FILE__
#define YIICELOGKIT_SRC_FUNC() __func__
#define YIICELOGKIT_SRC_LINE() __LINE__
#endif

    /**
     * @brief 当前位置
     * @param file 文件名
     * @param function 函数名
     * @param line 行号
     * @return source_location 当前位置
     */
    static source_location current(
        const char* file = YIICELOGKIT_SRC_FILE(),
        const char* function = YIICELOGKIT_SRC_FUNC(),
        std::uint_least32_t line = YIICELOGKIT_SRC_LINE()) noexcept {
        return source_location{file, line, function};
    }
};

}  // namespace core
}  // namespace yiicelogkit