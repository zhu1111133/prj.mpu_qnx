# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.

add_vrte_ut(Logger_UT
    SOURCES_CPP
        "Logger_UT.cpp"
        "${PROJECT_SOURCE_DIR}/libs/rb-diag/src/bosch/vrte/dia/rb_diag_common/Logger.cpp"
    INCLUDE_DIRS
        "${PROJECT_SOURCE_DIR}/libs/rb-diag/src"
        "${PROJECT_SOURCE_DIR}/tests/VRTE_UT/Logger_UT/mocks"
        "${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks"
)
