# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

# initializing QT
init_qt_2_0()

# defining output directory for installed files
set(QT_INSTALL_DIR tests/VRTE_BT/mp/${THIS_TEST_NAME})

# setup mp QT
setup_qt_application_2_0(
    TARGET qt_Execution T_Execution_Error_event_header_mp
    SUBFOLDER ${QT_INSTALL_DIR}
    SOURCES T_execution_error_event_header_mp_QT.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::TEST_SUPPORT EXM::TEST_COMMON
    INCLUDES ${EM_APPL}/deliverables/src/ara_exec_state_client/inc ${EM_APPL}/deliverables/inc/${AR_VERSION}/ ${EM_APPL}/deliverables/src/ara_exec_state_client/inc/
)