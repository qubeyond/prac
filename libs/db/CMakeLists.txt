file(GLOB_RECURSE DB_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

add_library(dbms_db STATIC ${DB_SOURCES})

target_include_directories(dbms_db PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(dbms_db 
    PUBLIC 
        dbms_common
        nlohmann_json::nlohmann_json
    PRIVATE
        spdlog::spdlog
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()