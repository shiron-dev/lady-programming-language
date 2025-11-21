cmake_minimum_required(VERSION 3.24)
project(lady_programming_language)

find_package(FLEX 2.6 REQUIRED)
find_package(BISON 3.0 REQUIRED)

set(CMAKE_CXX_STANDARD 14)

set(SRC_DIR ${PROJECT_SOURCE_DIR}/src)

set(PARSER_DIR "${SRC_DIR}/parse")
set(LEXER_OUT "${PARSER_DIR}/lexer.c")
set(PARSER_OUT "${PARSER_DIR}/parser.c" src/parse/myFunction.h)

include_directories(src)

flex_target(LEXER "${PARSER_DIR}/lady.l" "${LEXER_OUT}" DEFINES_FILE "${PARSER_DIR}/lexer.h")
bison_target(PARSER "${PARSER_DIR}/lady.y" "${PARSER_OUT}" DEFINES_FILE "${PARSER_DIR}/parser.h")
add_flex_bison_dependency(LEXER PARSER)

add_executable(lady_programming_language
        ${SRC_DIR}/main.cpp "${LEXER_OUT}" "${PARSER_OUT}" src/parse/myFunction.c)

enable_testing()

add_test(
        NAME cpplint
        COMMAND cpplint
        --filter=-legal,-build/c++11,-build/include_subdir
        --exclude=include
        --recursive ${SRC_DIR})
