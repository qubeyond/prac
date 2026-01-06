file(GLOB STORAGE_UNIT_TESTS CONFIGURE_DEPENDS "*.cpp")

create_dbms_test(storage_unit_tests "${STORAGE_UNIT_TESTS}" 
    "dbms_storage"
)