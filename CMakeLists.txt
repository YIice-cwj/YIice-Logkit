cmake_minimum_required(VERSION 3.10)

set(VERSION_MAJOR 1)
set(VERSION_MINOR 0)
set(VERSION_PATCH 0)

set(PROJECT_NAME YIiceLogKit)

project(${PROJECT_NAME} VERSION ${VERSION_MAJOR}.${VERSION_MINOR}.${VERSION_PATCH})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(SRC_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(TESTS_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/tests)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)

include_directories(${INCLUDE_DIRS})

add_subdirectory(${SRC_DIRS}/core)
add_subdirectory(${SRC_DIRS}/utils)
add_subdirectory(${SRC_DIRS}/formatter)
add_subdirectory(${SRC_DIRS}/filter)
add_subdirectory(${SRC_DIRS}/sink)

enable_testing()
add_subdirectory(${TESTS_DIRS})

# 创建主库目标，组合所有子模块的库
add_library(${PROJECT_NAME} SHARED
    $<TARGET_OBJECTS:core>
    $<TARGET_OBJECTS:utils>
    $<TARGET_OBJECTS:formatter>
    $<TARGET_OBJECTS:filter>
    $<TARGET_OBJECTS:sink>
)

# 链接所有子库到主库
target_link_libraries(${PROJECT_NAME} core utils formatter filter sink)

# 设置库版本
set_target_properties(${PROJECT_NAME} PROPERTIES
    VERSION ${VERSION_MAJOR}.${VERSION_MINOR}.${VERSION_PATCH}
    SOVERSION ${VERSION_MAJOR}
)

# 安装主库
install(TARGETS ${PROJECT_NAME} core utils formatter filter sink
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

# 安装头文件，移除include目录本身
install(DIRECTORY ${INCLUDE_DIRS}/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
    PATTERN "*.tcc"
)

# 安装配置文件（如果有）
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
    install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/cmake
        DESTINATION lib/cmake/${PROJECT_NAME}
    )
endif()