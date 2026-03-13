# YIice Logkit 📝

YIice Logkit 是一个高性能、灵活且易于使用的 C++日志库，专为现代 C++应用程序设计。

## 🚀 主要特性

- **多级别日志支持**：从详细的 trace 到严重的 fatal，满足不同场景需求
- **自定义格式化**：支持丰富的占位符系统，灵活控制日志输出格式
- **彩色控制台输出**：在支持 ANSI 颜色的终端中提供可视化的日志级别区分
- **可扩展的输出目标**：易于添加新的日志输出接收器（sink）
- **强大的过滤机制**：通过级别过滤器和关键词过滤器精确控制日志流向
- **异步日志处理**：高效的异步日志处理，减少对主线程的性能影响
- **完整的上下文信息**：自动捕获文件名、行号、函数名、线程 ID 和进程 ID
- **跨平台兼容**：支持 Windows 和类 Unix 系统

## 📁 项目结构

```
yIice_logkit/
├── include/            # 公共头文件
│   ├── core/           # 核心模块头文件
│   ├── filter/         # 过滤模块头文件
│   ├── formatter/      # 格式化模块头文件
│   ├── sink/           # 输出模块头文件
│   ├── utils/          # 工具模块头文件
│   └── yiicelogkit.h   # 主头文件
├── src/                # 源代码实现
│   ├── core/           # 核心模块实现
│   ├── filter/         # 过滤模块实现
│   ├── formatter/      # 格式化模块实现
│   ├── sink/           # 输出模块实现
│   └── utils/          # 工具模块实现
├── tests/              # 测试代码
├── docs/               # 文档
├── build/              # 构建目录
└── CMakeLists.txt      # CMake构建脚本
```

## 📖 快速开始

### 基本用法

```cpp
#include "yiicelogkit.h"

int main() {
    // 创建默认的日志记录器
    auto logger = std::make_shared<yiicelogkit::core::base_logger>(
        yiicelogkit::core::log_level::trace);

    // 添加控制台输出
    auto console_sink = std::make_shared<yiicelogkit::sink::console_sink>();
    // 添加文件输出
    auto file_sink = std::make_shared<yiicelogkit::sink::file_sink>("log.txt",
                                                                     "./");
    logger->add_sink(console_sink);
    logger->add_sink(file_sink);

    // 记录不同级别的日志
    logger->trace("这是一条追踪日志");
    logger->debug("这是一条调试日志");
    logger->info("这是一条信息日志");
    logger->warn("这是一条警告日志");
    logger->error("这是一条错误日志");
    logger->fatal("这是一条致命错误日志");

    return 0;
}
```

### 自定义格式化

```cpp
// 创建自定义格式的控制台格式化器
auto formatter = std::make_shared<yiicelogkit::formatter::console_formatter>(
    "[%t] [%l] %m %f:%n",  // 自定义格式
    yiicelogkit::formatter::console_formatter::default_color_map,
    true  // 启用颜色
);

// 设置到sink
console_sink->set_formatter(formatter);
```

### 使用过滤器

```cpp
// 添加级别过滤器，只输出info及以上级别的日志
auto level_filter = std::make_shared<yiicelogkit::filter::level_filter>(
    yiicelogkit::core::log_level::info
);
logger->add_filter(level_filter);
```

## 🔧 构建与安装

### 前提条件

- CMake 3.15 或更高版本
- C++17 兼容的编译器

### 构建步骤

```bash
# 创建构建目录
mkdir build
cd build

# 配置项目
cmake ..

# 编译项目
cmake --build .

# 运行测试（可选）
ctest

# 安装（可选）
cmake --install .
```

## 📚 详细文档

更多详细文档可以在项目的`docs/`目录中找到：

- [核心模块文档](docs/核心模块文档.md)
- [格式化模块文档](docs/格式化模块文档.md)
- [输出端模块文档](docs/输出端模块文档.md)
- [过滤器模块文档](docs/过滤器模块文档.md)
- [工具模块文档](docs/工具模块文档.md)
- [API 模块文档](docs/API模块文档.md)
- [配置模块文档](docs/配置模块文档.md)
- [上下文模块文档](docs/上下文模块文档.md)
- [日志库开发文档](docs/日志库开发文档.md)

## 🤝 贡献

欢迎贡献代码、提出问题或建议！请遵循项目的编码规范，并确保所有测试通过。

## 📄 许可证

本项目采用 MIT 许可证。详情请查看 LICENSE 文件。
