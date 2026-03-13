#include "yiicelogkit.h"
using namespace yiicelogkit;
int main() {
    // 创建默认的日志记录器
    auto logger = std::make_shared<yiicelogkit::core::base_logger>(
        yiicelogkit::core::log_level::trace,
        std::make_shared<yiicelogkit::formatter::json_formatter>());

    // 记录不同级别的日志
    logger->trace("这是一条追踪日志");
    logger->debug("这是一条调试日志");
    logger->info("这是一条信息日志");
    logger->warn("这是一条警告日志");
    logger->error("这是一条错误日志");
    logger->fatal("这是一条致命错误日志");

    return 0;
}