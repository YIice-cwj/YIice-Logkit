# 工具模块

# 工具模块源文件
set(UTILS_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/time_utils.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/file_utils.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/str_utils.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/ac_automaton.cc
)

# 添加为库
add_library(utils STATIC ${UTILS_SOURCES})

# 公开头文件目录
target_include_directories(utils PUBLIC ${INCLUDE_DIRS})

# 公开 C++17 标准
target_compile_features(utils PUBLIC cxx_std_17)

