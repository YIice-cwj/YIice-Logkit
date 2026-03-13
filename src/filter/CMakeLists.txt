# 过滤器模块

# 过滤器资源文件
set(FILTER_RESOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/level_filter.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/keyword_filter.cc
)

# 添加为库
add_library(filter STATIC ${FILTER_RESOURCES})

# 公开头文件目录
target_include_directories(filter PUBLIC ${INCLUDE_DIRS})

# 公开 C++17 标准
target_compile_features(filter PUBLIC cxx_std_17)





