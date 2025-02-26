# \copyright (c) 2021 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#

add_vrte_ut(CAraComRbDiagMonitorSkeleton_UT
    SOURCES_CPP
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagMonitorSkeleton.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/CAraComRbDiagMonitorSkeleton_UT/CAraComRbDiagMonitorSkeleton_UT.cpp"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_Proxymock.cpp"

    INCLUDE_DIRS
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/CAraComRbDiagMonitorSkeleton_UT/"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/CAraComRbDiagMonitorSkeleton_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/ProxyMock"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/flatcfg"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/FlatCfgFactory"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/Logger"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/src/"
    "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/libs/rb-diag/include/"
)