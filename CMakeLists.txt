cmake_minimum_required(VERSION 3.14)
project(ShadowTextEngine VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(shadow_text_engine
    src/main.cpp
    src/TextEngine.cpp
)

target_include_directories(shadow_text_engine PRIVATE include)
target_compile_options(shadow_text_engine PRIVATE -Wall -Wextra -Wpedantic)
