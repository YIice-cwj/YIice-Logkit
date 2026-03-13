# 日志输出模块

# 日志输出模块源文件
set(SINK_SOURCES
     ${CMAKE_CURRENT_SOURCE_DIR}/console_sink.cc
     ${CMAKE_CURRENT_SOURCE_DIR}/async_sink_decorator.cc
)

# 添加为库
add_library(sink STATIC ${SINK_SOURCES})

# 公开头文件目录
target_include_directories(sink PUBLIC ${INCLUDE_DIRS})

# 公开 C++17 标准
target_compile_features(sink PUBLIC cxx_std_17)

# 链接 formatter 库
target_link_libraries(sink PUBLIC formatter)



