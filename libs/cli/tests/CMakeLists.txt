file(GLOB_RECURSE CLI_UNIT_TESTS CONFIGURE_DEPENDS "*.cpp")

create_dbms_test(cli_unit_tests "${CLI_UNIT_TESTS}" 
    "dbms_cli_lib"
)