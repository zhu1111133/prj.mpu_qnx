
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

# initializing QT
init_qt_2_0()

# defining output directory for installed files
set(QT_INSTALL_DIR tests/VRTE_BT/mp/${THIS_TEST_NAME})

# setup mp QT
setup_qt_application_2_0(
    TARGET qt_iprocdatabasecl
    SUBFOLDER ${QT_INSTALL_DIR}
    SOURCES T_iprocdatabasecl_mp.cpp
    LIBRARIES EXM::PSC EXM::TEST_SUPPORT EXM::TEST_COMMON
    INCLUDES ${CMAKE_SOURCE_DIR}/deliverables/src/process_state_client/inc  ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc/
)