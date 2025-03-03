#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
include(vrteb_fs_cli)
setup_unit_test_base()

file(GLOB_RECURSE
    ARXML_FILES
    LIST_DIRECTORIES true
    ${CMAKE_CURRENT_SOURCE_DIR}/arxml/*.arxml
)

set(fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/gen/exm_flatcfg.fbs")
set(json_bin "${CMAKE_CURRENT_BINARY_DIR}/gen/prp_class1_swcl/exm__prp_class1_SWCL_flatcfg.json" "${CMAKE_CURRENT_BINARY_DIR}/gen/prp_class2_swcl//exm__prp_class2_SWCL_flatcfg.json" )

# Disable the parts of the build that does the ARXML configuration.

# vrteb_generate_ecucfg(
#     OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/gen
#     ECUCFG_LIB "cfgldr_config"
#     ARXML ${ARXML_FILES}
#     ECUCFG_COMMAND "flatbuffers"
#     FC_NAME "EXM"
#     HEADER_SCHEMA  ${fbs_bin}
#     BINARY_SCHEMA ${fbs_bin}
#     BINARY_JSON_DATA ${json_bin}
# )

target_sources(${THIS_TEST_NAME}
                PRIVATE
                main.cpp
                ConfigGetter_UT.cpp
                ConfigLoader_UT.cpp
                ConfigLoaderAlt_UT.cpp
                # FlatCfgUtils_UT.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/config_loader/src/ConfigGetter.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/config_loader/src/ConfigLoader.cpp
                ${CMAKE_SOURCE_DIR}/deliverables/src/config_loader/src/FlatCfgUtils.cpp
                # ${CMAKE_SOURCE_DIR}/deliverables/src/config_loader/src/FuncGroupChecker.cpp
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
    # PRIVATE cfgldr_config
    )

# install (FILES
#           ${CMAKE_CURRENT_BINARY_DIR}/gen/flatc/exm__prp_class1_SWCL_flatcfg.bin
#           ${CMAKE_CURRENT_BINARY_DIR}/gen/flatc/exm__prp_class2_SWCL_flatcfg.bin
#           DESTINATION ${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/UT/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-20-11)