#include "utils/file_utils.h"

namespace yiicelogkit {
namespace utils {
namespace auxiliary {
/**
 * @brief 生成临时文件路径
 * @param path 原始文件路径
 * @return 临时文件路径 格式：原始文件名_时间戳_线程id_随机数_序号.扩展名
 */
std::filesystem::path temp_file_path(const std::filesystem::path& path) {
    // 检查原始路径是否为空
    if (path.empty()) {
        return path;
    }

    std::filesystem::path dir = path.parent_path();

    // 检查临时文件夹是否存在
    if (!is_dir_exists(dir)) {
        // 如果不存在，创建临时文件夹
        if (!create_dir(dir)) {
            return path;
        }
    }

    // 序号
    static std::atomic<uint64_t> seq{0};
    // 时间戳
    auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    // 线程id
    auto tid = static_cast<uint64_t>(
        std::hash<std::thread::id>()(std::this_thread::get_id()));
    // 唯一标识符
    uint64_t uniq = (static_cast<uint64_t>(now) ^ tid) ^ seq.fetch_add(1);

    // 生成临时文件名
    std::string base = path.stem().string();
    // 扩展名
    std::string ext = path.extension().string();
    return dir / (base + ".tmp" + std::to_string(uniq) + ext);
}

/**
 * @brief 写入文件
 * @param path 文件路径
 * @param content 文件内容
 * @return 是否写入成功
 */
bool write_file(const std::filesystem::path& path,
                const std::string& content,
                std::ios_base::openmode mode) {
    if (path.empty() || content.empty()) {
        return false;
    }
    // 打开文件流
    std::ofstream ofs(path, mode | std::ios_base::out | std::ios::binary);
    if (!ofs.is_open()) {
        return false;
    }
    // 写入内容
    ofs.write(content.data(), content.size());
    // 检查写入是否成功
    if (!ofs.good()) {
        ofs.close();
        return false;
    }
    // 刷新文件缓冲区，确保写入持久化
    ofs.flush();
    // 关闭文件流
    ofs.close();
    return true;
}
/**
 * @brief 原子刷新文件缓冲区，确保写入持久化
 * @param path 目标文件路径
 */
bool atomic_flush(const std::filesystem::path& path) {
#if defined(_WIN32) || defined(_WIN64)
    // 打开文件句柄
    HANDLE h =
        CreateFileW(path.wstring().c_str(), GENERIC_WRITE,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    // 检查文件句柄是否有效
    if (h == INVALID_HANDLE_VALUE) {
        return false;
    }

    // 刷新文件缓冲区，确保写入持久化
    if (::FlushFileBuffers(h) == 0) {
        CloseHandle(h);
        return false;
    }
    // 关闭文件句柄
    CloseHandle(h);
    return true;
#else
    // 打开文件描述符
    int fd = ::open(path.string().c_str(), O_WRONLY);
    if (fd < 0) {
        return false;
    }
    // 刷新文件缓冲区，确保写入持久化
    if (::fsync(fd) != 0) {
        ::close(fd);
        return false;
    }
    // 关闭文件描述符
    ::close(fd);
    return true;
#endif
}

/**
 * @brief 原子替换文件
 * @param from 原始文件路径
 * @param to 目标文件路径
 * @return true 替换成功
 * @return false 替换失败
 */
bool atomic_replace(const std::filesystem::path& from,
                    const std::filesystem::path& to) {
#if defined(_WIN32) || defined(_WIN64)
    constexpr int max_retries = 50;      // 最大重试次数
    constexpr DWORD retry_delay_ms = 2;  // 重试间隔(毫秒)

    for (int i = 0; i < max_retries; ++i) {
        // 尝试原子替换文件
        if (MoveFileExW(from.wstring().c_str(), to.wstring().c_str(),
                        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            return true;
        }
        DWORD err = GetLastError();
        // 非共享类错误：无需重试，清理临时文件后返回失败
        if (err != ERROR_SHARING_VIOLATION && err != ERROR_ACCESS_DENIED) {
            DeleteFileW(from.wstring().c_str());
            return false;
        }
        // 重试仍失败
        Sleep(retry_delay_ms);
    }
    // 所有重试均失败，删除原始文件
    DeleteFileW(from.wstring().c_str());
    return false;
#else
    // 替换文件(可能需要刷新父目录)
    if (::rename(from.string().c_str(), to.string().c_str()) != 0) {
        // 如果替换失败，清理临时文件
        ::unlink(from.string().c_str());
        return false;
    }
    // 刷新父目录，确保目标文件可见
    (void)fsync_parent(to);
    return true;
#endif
}

}  // namespace auxiliary

/**
 * @brief 路径拼接
 * @param paths 路径列表
 * @return 拼接后的路径
 */
std::filesystem::path join_path(
    const std::vector<std::filesystem::path>& paths) {
    std::filesystem::path result;
    for (const auto& path : paths) {
        result /= path;
    }
    return result;
}

/**
 * @brief 判断文件是否存在
 * @param path 文件路径
 * @return true 文件存在
 * @return false 文件不存在
 */
bool is_file_exists(const std::filesystem::path& path) {
    return std::filesystem::exists(path) &&
           std::filesystem::is_regular_file(path);
}

/**
 * @brief 判断目录是否存在
 * @param path 目录路径
 * @return true 目录存在
 * @return false 目录不存在
 */
bool is_dir_exists(const std::filesystem::path& path) {
    return std::filesystem::exists(path) && std::filesystem::is_directory(path);
}

/**
 * @brief 创建文件
 * @param path 文件路径
 * @return 是否创建成功
 */
bool create_file(const std::filesystem::path& path) {
    // 如果路径为空或文件已存在，直接返回失败
    if (path.empty() || is_file_exists(path))
        return false;

    if (!is_dir_exists(path.parent_path())) {
        create_dir(path.parent_path());
    }

    try {
#if defined(_WIN32) || defined(_WIN64)
        FILE* file = _wfopen(path.wstring().c_str(), L"wb");
#else
        FILE* file = fopen(path.string().c_str(), "wb");
#endif
        if (!file) {
            return false;
        }
        fclose(file);
        return is_file_exists(path);
    } catch (...) {
        return false;
    }
}

/**
 * @brief 创建目录（递归创建）
 * @param path 目录路径
 * @return 是否创建成功
 */
bool create_dir(const std::filesystem::path& path) {
    if (path.empty())
        return false;
    std::error_code err_code;
    std::filesystem::create_directories(path, err_code);
    if (err_code)
        return false;
    return is_dir_exists(path);
}

/**
 * @brief 原子写入文件
 * @param path 文件路径
 * @param content 文件内容
 * @return true 写入成功
 * @return false 写入失败
 */
bool write_file_atomic(const std::filesystem::path& path,
                       const std::string& content) {
    // 如果内容为空或路径为空，直接返回失败
    if (path.empty()) {
        return false;
    }
    // 创建临时文件
    auto temp_path = auxiliary::temp_file_path(path);
    if (!create_file(temp_path)) {
        return false;
    }

    // 写入临时文件
    if (!auxiliary::write_file(temp_path, content, std::ios_base::trunc)) {
        std::error_code err_code;
        std::filesystem::remove(temp_path, err_code);
        return false;
    }

    // 刷新临时文件缓冲区，确保写入持久化
    if (!auxiliary::atomic_flush(temp_path)) {
        std::error_code err_code;
        std::filesystem::remove(temp_path, err_code);
        return false;
    }

    // 临时文件替换源文件
    if (!auxiliary::atomic_replace(temp_path, path)) {
        std::error_code err_code;
        std::filesystem::remove(temp_path, err_code);
        return false;
    }
    return true;
}

/**
 * @brief 原子追加写入文件
 * @param path 文件路径
 * @param content 文件内容
 * @return true 写入成功
 * @return false 写入失败
 */
bool append_file_atomic(const std::filesystem::path& path,
                        const std::string& content) {
    if (path.empty()) {
        return false;
    }

#if defined(_WIN32) || defined(_WIN64)
    HANDLE h =
        CreateFileW(path.wstring().c_str(), FILE_APPEND_DATA,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return false;
    }

    if (!content.empty()) {
        DWORD written = 0;
        BOOL ok =
            WriteFile(h, content.data(), static_cast<DWORD>(content.size()),
                      &written, nullptr);
        if (!ok || written != content.size()) {
            CloseHandle(h);
            return false;
        }
    }

    if (!FlushFileBuffers(h)) {
        CloseHandle(h);
        return false;
    }
    CloseHandle(h);
    return true;
#else
    int fd = ::open(path.string().c_str(), O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd < 0) {
        return false;
    }
    // 内容指针
    const char* content_ptr = content.data();
    // 内容大小
    size_t content_size = content.size();
    while (content_size > 0) {
        ssize_t n = ::write(fd, content_ptr, content_size);
        if (n < 0) {
            if (errno == EINTR)
                continue;
            ::close(fd);
            return false;
        }
        content_size -= static_cast<size_t>(n);
        content_ptr += static_cast<size_t>(n);
    }
    if (::fdatasync(fd) != 0) {
        ::close(fd);
        return false;
    }
    ::close(fd);
    return true;
#endif
}

}  // namespace utils
}  // namespace yiicelogkit
