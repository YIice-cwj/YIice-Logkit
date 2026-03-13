#pragma once
#include <atomic>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <thread>
#include <vector>
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

/**
 * @brief 文件操作工具类
 */
namespace yiicelogkit {
namespace utils {

/**
 * @brief 路径拼接
 * @param paths 路径列表
 * @return 拼接后的路径
 */
std::filesystem::path join_path(
    const std::vector<std::filesystem::path>& paths);

/**
 * @brief 判断文件是否存在
 * @param path 文件路径
 * @return 文件是否存在
 */
bool is_file_exists(const std::filesystem::path& path);

/**
 * @brief 判断目录是否存在
 * @param path 目录路径
 * @return 目录是否存在
 */
bool is_dir_exists(const std::filesystem::path& path);

/**
 * @brief 创建文件
 * @param path 文件路径
 * @return 是否创建成功
 */
bool create_file(const std::filesystem::path& path);

/**
 * @brief 创建目录（递归创建）
 * @param path 目录路径
 * @return 是否创建成功
 */
bool create_dir(const std::filesystem::path& path);

/**
 * @brief 原子写入文件：写到临时文件后重命名到目标
 * @param path 目标文件路径
 * @param content 写入内容
 * @return 是否写入成功
 */
bool write_file_atomic(const std::filesystem::path& path,
                       const std::string& content);

/**
 * @brief 原子追加写入：复制旧文件到临时文件并追加，再重命名
 * @param path 目标文件路径
 * @param content 追加内容
 * @return 是否追加成功
 */
bool append_file_atomic(const std::filesystem::path& path,
                        const std::string& content);

}  // namespace utils
}  // namespace yiicelogkit