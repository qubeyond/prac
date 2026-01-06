find_program(CLANG_FORMAT_EXE NAMES clang-format)

if(CLANG_FORMAT_EXE)
    file(GLOB_RECURSE ALL_FORMAT_SOURCES CONFIGURE_DEPENDS
        "${PROJECT_SOURCE_DIR}/libs/*.cpp"
        "${PROJECT_SOURCE_DIR}/libs/*.hpp"
        "${PROJECT_SOURCE_DIR}/tests/*.cpp"
    )

    set(FORMAT_FILE_LIST "${CMAKE_BINARY_DIR}/format_files.txt")
    file(WRITE ${FORMAT_FILE_LIST} "")
    foreach(file ${ALL_FORMAT_SOURCES})
        file(APPEND ${FORMAT_FILE_LIST} "${file}\n")
    endforeach()

    add_custom_target(format
        COMMAND xargs -a ${FORMAT_FILE_LIST} ${CLANG_FORMAT_EXE} -i -style=file
        COMMENT "CLANG: Formatting code..."
        VERBATIM
    )
else()
    message(WARNING "Clang-format not found!")
endif()