file(GLOB_RECURSE CLI_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

set(CLI_LIB_SOURCES ${CLI_SOURCES})
list(FILTER CLI_LIB_SOURCES EXCLUDE REGEX "main.cpp")

add_library(dbms_cli_lib STATIC ${CLI_LIB_SOURCES})

target_include_directories(dbms_cli_lib PUBLIC 
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(dbms_cli_lib PUBLIC 
    dbms_engine
)

add_executable(no_sql_dbms "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

target_link_libraries(no_sql_dbms PRIVATE 
    dbms_cli_lib
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()