include(GoogleTest)

function(create_dbms_test NAME SOURCES LIBS)
    add_executable(${NAME} ${SOURCES})

    target_link_libraries(${NAME} PRIVATE
        ${LIBS}
        GTest::gtest_main
    )

    target_include_directories(${NAME} PRIVATE 
        "${PROJECT_SOURCE_DIR}/libs/storage/include"
        "${PROJECT_SOURCE_DIR}/libs/engine/include"
        "${PROJECT_SOURCE_DIR}/libs/cli/include"
    )

    gtest_discover_tests(${NAME})
endfunction()