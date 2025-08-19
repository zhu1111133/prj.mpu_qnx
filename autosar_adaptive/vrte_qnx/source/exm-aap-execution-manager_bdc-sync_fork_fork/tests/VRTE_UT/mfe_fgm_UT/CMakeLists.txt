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

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
    main.cpp
    MFE_FGM_FuncGroupData_UT.cpp
    MFE_FGM_UT.cpp
    exm_config/src/ErrorHook.cpp
    exm_config/src/ExMConfig.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/Database.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/DependencyVerifier.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/FuncGroupData.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/ResourceGroupData.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/FuncGroupDefinition.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/ManifestFrontEndPlatform.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/FuncGroupStateDefinition.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/LoaderRegistrar.cpp
    ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/src/InstancePriv.cpp
    ${CMAKE_SOURCE_DIR}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/deliverables/src/function_group_manager/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/manifest_front_end/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/ldr/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/log/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/app_launcher/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/execution_manager_base/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/prd_base/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc
)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::MFE
    PRIVATE EXM::FGM
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE test_support)
