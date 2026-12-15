set_property(GLOBAL APPEND PROPERTY ACORE_MODULE_TEST_INCLUDES
    "${CMAKE_SOURCE_DIR}/modules/mod-coa-combatlog/src")
set_property(GLOBAL APPEND PROPERTY ACORE_MODULE_TEST_SOURCES
    "${CMAKE_SOURCE_DIR}/modules/mod-coa-combatlog/tests/CombatLogEligibilityTest.cpp")
if(MODULE_MOD-COA-COMBATLOG STREQUAL "static")
    set_property(GLOBAL APPEND PROPERTY ACORE_MODULE_TEST_SOURCES
        "${CMAKE_SOURCE_DIR}/modules/mod-coa-combatlog/tests/CombatLogCollectorTest.cpp")
    set_property(GLOBAL APPEND PROPERTY ACORE_MODULE_TEST_SOURCES
        "${CMAKE_SOURCE_DIR}/modules/mod-coa-combatlog/tests/CombatLogSpoolTest.cpp")
else()
    set_property(GLOBAL APPEND PROPERTY ACORE_MODULE_TEST_SOURCES
        "${CMAKE_SOURCE_DIR}/modules/mod-coa-combatlog/src/CombatLogEvents.cpp")
endif()

# CombatLogSpool.cpp compresses finished logs with zlib (deflate with a gzip header); its tests inflate them.
if(TARGET modules AND TARGET zlib)
    target_link_libraries(modules PUBLIC zlib)
endif()
