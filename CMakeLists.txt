cmake_minimum_required(VERSION 3.10)
project(FileStatTool)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 创建可执行文件
add_executable(file_stat main.cpp)

# 添加运行目标（扩展功能）
if(UNIX)
    add_custom_target(run
        COMMAND ./file_stat test.txt
        COMMAND python3 ${CMAKE_CURRENT_SOURCE_DIR}/plot.py
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        DEPENDS file_stat
        COMMENT "Running file_stat and generating plot..."
    )
else()
    add_custom_target(run
        COMMAND file_stat test.txt
        COMMAND python ${CMAKE_CURRENT_SOURCE_DIR}/plot.py
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        DEPENDS file_stat
        COMMENT "Running file_stat and generating plot..."
    )
endif()