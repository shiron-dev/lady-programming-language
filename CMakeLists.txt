cmake_minimum_required(VERSION 3.24)
project(lady_programming_language)

set(CMAKE_CXX_STANDARD 14)

set(SRCDIR ${PROJECT_SOURCE_DIR}/src)

include_directories(src)

add_executable(lady_programming_language
        ${SRCDIR}/main.cpp)

enable_testing()

add_test(
        NAME cpplint
        COMMAND cpplint
        --filter=-legal,-build/c++11,-build/include_subdir
        --exclude=include
        --recursive ${SRCDIR})
