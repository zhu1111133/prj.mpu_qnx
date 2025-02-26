# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

add_vrte_ut(AraUdsServiceHandler_UT
    SOURCES_CPP
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/AraUdsServiceHandler_UT/AraUdsServiceHandler_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/ara/diag/internal/AraUdsServiceHandler.cpp"
    INCLUDE_DIRS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/AraUdsServiceHandler_UT"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/AraUdsServiceHandler_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Logger"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
)
