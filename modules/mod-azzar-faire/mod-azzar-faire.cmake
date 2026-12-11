set_property(GLOBAL APPEND PROPERTY ACORE_MODULE_TEST_INCLUDES
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/src"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/src/DuckHunt")
set_property(GLOBAL APPEND PROPERTY ACORE_MODULE_TEST_SOURCES
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/tests/AzzarFairePortalTest.cpp"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/tests/DuckHunt/AzzarFaireDuckHuntRulesTest.cpp")
