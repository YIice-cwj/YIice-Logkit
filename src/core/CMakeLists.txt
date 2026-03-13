# 日志核心模块

# 日志输出模块源文件
set(CORE_SOURCES
     ${CMAKE_CURRENT_SOURCE_DIR}/base_logger.cc
     ${CMAKE_CURRENT_SOURCE_DIR}/context.cc
)

# 添加为库
add_library(core STATIC ${CORE_SOURCES})  

# 公开头文件目录
target_include_directories(core PUBLIC ${INCLUDE_DIRS})

# 公开 C++17 标准
target_compile_features(core PUBLIC cxx_std_17)

# 链接 formatter、sink 库
target_link_libraries(core PUBLIC formatter sink)





