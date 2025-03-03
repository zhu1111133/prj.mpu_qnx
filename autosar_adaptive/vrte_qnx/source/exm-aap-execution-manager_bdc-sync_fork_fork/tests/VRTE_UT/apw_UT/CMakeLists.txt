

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
    APW_Core_UT.cpp
    APW_Requests_UT.cpp
    APW_StartAndCancel_UT.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/src/ApplicationWorker.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/src/ApplicationWorkerRequest.cpp
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_worker/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
    ${CMAKE_SOURCE_DIR}/deliverables/inc
)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::APW
    PRIVATE EXM::UTILS
    PRIVATE EXM::REP
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support)
