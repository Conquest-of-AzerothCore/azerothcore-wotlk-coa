set_property(GLOBAL APPEND PROPERTY ACORE_MODULE_TEST_INCLUDES
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/src"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/src/DuckHunt"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/src/VerticalAscent"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/src/WonkaWonka"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/src/RainbowRace"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/src/ShadowEye"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/src/Abyss"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/src/BulletRomper")
set_property(GLOBAL APPEND PROPERTY ACORE_MODULE_TEST_SOURCES
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/tests/AzzarFairePortalTest.cpp"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/tests/DuckHunt/AzzarFaireDuckHuntRulesTest.cpp"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/tests/VerticalAscent/AzzarFaireVerticalAscentRulesTest.cpp"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/tests/WonkaWonka/AzzarFaireWonkaWonkaRulesTest.cpp"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/tests/RainbowRace/AzzarFaireRainbowRaceRulesTest.cpp"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/tests/ShadowEye/AzzarFaireShadowEyeRulesTest.cpp"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/tests/Abyss/AzzarFaireAbyssRulesTest.cpp"
    "${CMAKE_SOURCE_DIR}/modules/mod-azzar-faire/tests/BulletRomper/AzzarFaireBulletRomperRulesTest.cpp")
