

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
include(vrteb_fs_cli)
setup_unit_test_base()

file(GLOB_RECURSE
    ARXML_FILES
    LIST_DIRECTORIES true
    ${CMAKE_CURRENT_SOURCE_DIR}/arxml/*.arxml
)

set(fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/gen/exm_flatcfg.fbs")
set(json_bin "${CMAKE_CURRENT_BINARY_DIR}/gen/prp_class1_swcl/exm__prp_class1_SWCL_flatcfg.json" "${CMAKE_CURRENT_BINARY_DIR}/gen/prp_class2_swcl//exm__prp_class2_SWCL_flatcfg.json")

# Disable the parts of the build that does the ARXML configuration.

# vrteb_generate_ecucfg(
# OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/gen
# ECUCFG_LIB "cfgldr_config"
# ARXML ${ARXML_FILES}
# ECUCFG_COMMAND "flatbuffers"
# FC_NAME "EXM"
# HEADER_SCHEMA  ${fbs_bin}
# BINARY_SCHEMA ${fbs_bin}
# BINARY_JSON_DATA ${json_bin}
# )
target_sources(${THIS_TEST_NAME}
    PRIVATE
    main.cpp
    ConfigGetter_UT.cpp
    ConfigLoader_UT.cpp
    ConfigLoaderAlt_UT.cpp
    FlatCfgUtils_UT.cpp
    ${EM_APPL}/deliverables/src/config_loader/src/ConfigGetter.cpp
    ${EM_APPL}/deliverables/src/config_loader/src/ConfigLoader.cpp
    ${EM_APPL}/deliverables/src/config_loader/src/FlatCfgUtils.cpp
    ${EM_APPL}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp

    # ${CMAKE_SOURCE_DIR}/deliverables/src/config_loader/src/FuncGroupChecker.cpp
)

include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${EM_APPL}tests/common/mocks_flatcfg
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${EM_APPL}/deliverables/src/config_loader/inc
    ${EM_APPL}/deliverables/src/manifest_front_end/inc
    ${EM_APPL}/deliverables/src/app_launcher/inc
    ${EM_APPL}/deliverables/src/execution_manager_base/inc
    ${EM_APPL}/deliverables/src/ldr/inc
    ${EM_APPL}/deliverables/src/prd_base/inc
    ${EM_APPL}/deliverables/src/utils/inc
)

add_test(COMPONENT.CFGLDR ${THIS_TEST_NAME})

set_tests_properties(COMPONENT.CFGLDR
    PROPERTIES
    TIMEOUT 120)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::CFGLDR
    PRIVATE EXM::MFE
    PRIVATE EXM::UTILS
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_SUPPORT
    PRIVATE EXM::TEST_FCT_REPLACEMENT
)
