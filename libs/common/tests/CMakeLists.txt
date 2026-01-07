file(GLOB_RECURSE COMMON_UNIT_TESTS CONFIGURE_DEPENDS "*.cpp")

create_dbms_test(common_unit_tests "${COMMON_UNIT_TESTS}" 
    "dbms_common"
)