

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
    ExecutionManagerBase_UT.cpp
    exm_config/src/ExMConfig.cpp
    exm_config/src/ErrorHook.cpp
    ${EM_APPL}/deliverables/src/execution_manager_base/src/ExecutionManagerBase.cpp
    ${EM_APPL}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${EM_APPL}/tests/common
    ${EM_APPL}/deliverables/src/execution_manager_base/inc
    ${EM_APPL}/deliverables/src/fds/inc
    ${EM_APPL}/deliverables/src/prd_base/inc
    ${EM_APPL}/deliverables/src/app_launcher/inc
    ${EM_APPL}/deliverables/src/app_worker/inc
    ${EM_APPL}/deliverables/src/ses_reporter/inc
)

if("${TARGET}" STREQUAL "QNX")
    target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
        ${EM_APPL}/deliverables/src/prd_qnx/inc
    )
else()
    target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
        ${EM_APPL}/deliverables/src/prd_linux/inc
    )
endif()

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::EM_BASE
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_FCT_REPLACEMENT
    PRIVATE test_support)

add_subdirectory(exm_config)