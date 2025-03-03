# @copyright 2023-2024 ETAS GmbH. All rights reserved.

add_vrte_ut(AbstractUdsServiceSkeletonFactory_UT
    SOURCES_CPP
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactory.cpp"
    "AbstractUdsServiceSkeletonFactory_UT.cpp"

    INCLUDE_DIRS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/AbstractUdsServiceSkeletonFactory_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src"
)
