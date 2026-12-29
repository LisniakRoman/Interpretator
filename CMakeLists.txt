cmake_minimum_required(VERSION 3.20)
project(Interpretator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

add_executable(interpretator
    src/main.cpp
    src/parser.cpp
)

target_include_directories(interpretator PRIVATE include)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(interpretator PRIVATE
        -Wfatal-errors
        -Wall
        -Wextra
    )
endif()
