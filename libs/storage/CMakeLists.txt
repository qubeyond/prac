file(GLOB_RECURSE STORAGE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

add_library(dbms_storage STATIC ${STORAGE_SOURCES})

target_include_directories(dbms_storage PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_options(dbms_storage PRIVATE -O3) 

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()