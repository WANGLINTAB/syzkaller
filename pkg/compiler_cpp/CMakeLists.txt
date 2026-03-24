cmake_minimum_required(VERSION 3.10)
project(syz_compiler_cpp VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -g")

# 包含头文件目录
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# 明确列出源文件（推荐做法，避免 GLOB 的问题）
set(LEXER_SOURCES
    src/lexer.cpp
)

set(MAIN_SOURCES
    src/main.cpp
)

# 创建库（只包含 lexer.cpp）
add_library(syz_compiler_cpp STATIC ${LEXER_SOURCES})

# 创建可执行文件（包含 main.cpp）
add_executable(syz_lexer ${MAIN_SOURCES})

# 链接库到可执行文件
target_link_libraries(syz_lexer syz_compiler_cpp)

# 设置输出目录
set_target_properties(syz_lexer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# 可选：添加测试
enable_testing()
add_test(NAME lexer_test COMMAND syz_lexer ${CMAKE_CURRENT_SOURCE_DIR}/data/syzlang_examples/test.txt)