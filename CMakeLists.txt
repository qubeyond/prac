cmake_minimum_required(VERSION 3.14)
project(no_sql_dbms CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

if (CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -Wpedantic -Werror -O2)
endif()

include(Dependencies)
include(Formatting)

if(BUILD_TESTING)
    enable_testing()
    include(Tests)
endif()

add_subdirectory(libs/storage)
add_subdirectory(libs/engine)
add_subdirectory(libs/cli)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()