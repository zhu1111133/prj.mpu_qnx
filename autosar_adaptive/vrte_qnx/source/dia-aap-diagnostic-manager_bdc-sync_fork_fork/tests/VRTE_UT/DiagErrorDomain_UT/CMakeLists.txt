# \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.

add_vrte_ut(DiagErrorDomain_UT
    SOURCES_CPP
    "DiagErrorDomain_UT.cpp"

    INCLUDE_DIRS
    "mocks"
    #"${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE/UT/DiagErrorDomain_UT/mocks/"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)
