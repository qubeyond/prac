include(DependenciesFetch)

if(ENABLE_COVERAGE)
    find_program(LCOV_PATH lcov)
    find_program(GENHTML_PATH genhtml)
    
    if(NOT LCOV_PATH OR NOT GENHTML_PATH)
        message(FATAL_ERROR "Coverage tools (lcov, genhtml) not found! Install them or disable ENABLE_COVERAGE.")
    else()
        message(STATUS "Coverage tools found: ${LCOV_PATH}")
    endif()
endif()