# 格式化模块

# 格式化模块源文件
set(FORMATTER_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/text_formatter.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/console_formatter.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/formatter_parse_token.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/json_formatter.cc
)

# 添加为库
add_library(formatter STATIC ${FORMATTER_SOURCES})

# 公开头文件目录
target_include_directories(formatter PUBLIC ${INCLUDE_DIRS})

# 公开 C++17 标准
target_compile_features(formatter PUBLIC cxx_std_17)

# 链接 utils 库
target_link_libraries(formatter PUBLIC utils)


