cmake_minimum_required(VERSION 3.14)
project(markdown-to-html-cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(md2html
    src/md2html.cpp
)

target_include_directories(md2html PRIVATE
    include
)

if(MSVC)
    target_compile_options(md2html PRIVATE /W4)
else()
    target_compile_options(md2html PRIVATE -Wall -Wextra -Wpedantic)
endif()
