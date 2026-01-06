file(GLOB ENGINE_UNIT_TESTS CONFIGURE_DEPENDS "*.cpp")

create_dbms_test(engine_unit_tests "${ENGINE_UNIT_TESTS}" 
    "dbms_engine"
)