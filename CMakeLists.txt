cmake_minimum_required(VERSION 3.14)
project(markdown-to-html-cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(md2html_lib STATIC
    src/md2html.cpp
)
target_include_directories(md2html_lib PUBLIC
    include
)
target_compile_definitions(md2html_lib PUBLIC
    MD2HTML_NO_MAIN
)

add_executable(md2html
    src/md2html.cpp
)
target_include_directories(md2html PRIVATE
    include
)

enable_testing()
add_executable(test_md2html
    tests/test_md2html.cpp
)
target_link_libraries(test_md2html PRIVATE
    md2html_lib
)
add_test(NAME md2html_unit_tests COMMAND test_md2html)

if(MSVC)
    target_compile_options(md2html_lib PRIVATE /W4)
    target_compile_options(md2html PRIVATE /W4)
    target_compile_options(test_md2html PRIVATE /W4)
else()
    target_compile_options(md2html_lib PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(md2html PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(test_md2html PRIVATE -Wall -Wextra -Wpedantic)
endif()
