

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
    ManifestFrontEnd_UT.cpp
    ManifestFrontEnd_Alt_UT.cpp
    Database_UT.cpp
    FuncGroupData_UT.cpp
    ResourceGroupData_UT.cpp
    FuncGroupDefinition_UT.cpp
    FuncGroupStateDefinition_UT.cpp
    DependencyVerifier_UT.cpp
    exm_config/src/ErrorHook.cpp
    exm_config/src/ExMConfig.cpp
    ${EM_APPL}/deliverables/src/manifest_front_end/src/Database.cpp
    ${EM_APPL}/deliverables/src/manifest_front_end/src/DependencyVerifier.cpp
    ${EM_APPL}/deliverables/src/manifest_front_end/src/FuncGroupData.cpp
    ${EM_APPL}/deliverables/src/manifest_front_end/src/ResourceGroupData.cpp
    ${EM_APPL}/deliverables/src/manifest_front_end/src/FuncGroupDefinition.cpp
    ${EM_APPL}/deliverables/src/manifest_front_end/src/ManifestFrontEndPlatform.cpp
    ${EM_APPL}/deliverables/src/manifest_front_end/src/FuncGroupStateDefinition.cpp
    ${EM_APPL}/deliverables/src/manifest_front_end/src/LoaderRegistrar.cpp
    ${EM_APPL}/deliverables/src/manifest_front_end/src/InstancePriv.cpp
    ${EM_APPL}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${EM_APPL}/deliverables/src/manifest_front_end/inc
    ${EM_APPL}/deliverables/src/app_launcher/inc
    ${EM_APPL}/deliverables/src/execution_manager_base/inc
    ${EM_APPL}/deliverables/src/ldr/inc
    ${EM_APPL}/deliverables/src/log/inc
    ${EM_APPL}/deliverables/src/prd_base/inc
    ${EM_APPL}/deliverables/src/utils/inc
    ${EM_APPL}/deliverables/inc
)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::MFE
    PRIVATE EXM::UTILS
    PRIVATE ${GTEST_LIBS}
    PRIVATE EXM::TEST_COMMON
    PRIVATE test_support)
