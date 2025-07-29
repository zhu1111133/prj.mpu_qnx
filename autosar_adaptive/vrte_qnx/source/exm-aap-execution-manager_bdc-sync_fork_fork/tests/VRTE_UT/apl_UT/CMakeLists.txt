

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

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
        PRIVATE
        main.cpp
        APL_Instance_UT.cpp
        APL_Launcher_UT.cpp
        APL_Operation_UT.cpp
        APL_PJIF_14622_UT.cpp
        APL_StartStop_UT.cpp
        APL_StartStop_Dependencies_UT.cpp
        APL_StartStop_Timeout_UT.cpp
        APL_Timeout_UT.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/ApplicationInstance.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/ApplicationLauncher.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Notifiers.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Timeout.cpp
        ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/src/Operation.cpp
)

add_test(COMPONENT.APL ${THIS_TEST_NAME})

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
        ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/ses_reporter/inc
        ${CMAKE_SOURCE_DIR}/deliverables/inc
        ${CMAKE_SOURCE_DIR}/deliverables/src/process_state_notifier/inc
)

set_tests_properties(COMPONENT.APL
        PROPERTIES
        TIMEOUT 120)
target_link_libraries(${THIS_TEST_NAME}
        PRIVATE EXM::APL
        PRIVATE EXM::LOG
        PRIVATE EXM::UTILS
        PRIVATE EXM::REP
        PRIVATE EXM::SES_REPORTER
        PRIVATE ${GTEST_LIBS}
        PRIVATE EXM::TEST_COMMON
        PRIVATE EXM::TEST_FCT_REPLACEMENT
        PRIVATE test_support)
