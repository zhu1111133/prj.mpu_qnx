# \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.

add_vrte_ut(IRbDiagMonitorSkeletonCallback_UT
    SOURCES_CPP
    "IRbDiagMonitorSkeletonCallback_UT.cpp"


    INCLUDE_DIRS
    "mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)
