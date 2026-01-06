file(GLOB INTEGRATION_TEST_SOURCES "*.cpp")

create_dbms_test(
    dbms_integration_tests 
    "${INTEGRATION_TEST_SOURCES}" 
    "dbms_engine;dbms_storage;dbms_cli_lib"
)