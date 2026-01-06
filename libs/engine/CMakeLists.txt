file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

add_library(dbms_engine STATIC ${ENGINE_SOURCES})

target_include_directories(dbms_engine PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(dbms_engine 
    PUBLIC 
        dbms_storage
        nlohmann_json::nlohmann_json
    PRIVATE
        spdlog::spdlog
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()