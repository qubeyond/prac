file(GLOB_RECURSE DB_UNIT_TESTS CONFIGURE_DEPENDS "*.cpp")

create_dbms_test(db_unit_tests "${DB_UNIT_TESTS}" 
    "dbms_db"
)