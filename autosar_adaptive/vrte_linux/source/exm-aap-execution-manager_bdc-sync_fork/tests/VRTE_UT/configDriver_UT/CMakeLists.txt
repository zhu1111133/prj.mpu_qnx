# ********************************************************************************************************************
# *                                                                                                                  *
# * Copyright (c) 2022 DENSO Corporation. All rights reserved.                                                       *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************
include(vrteb_fs_cli)

setup_unit_test_base()

file(GLOB_RECURSE
    ARXML_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}/*.arxml
)

set(fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/gen/exm_flatcfg.fbs")
set(json_bin "${CMAKE_CURRENT_BINARY_DIR}/gen/prp_class1_swcl/exm__prp_class1_SWCL_flatcfg.json" "${CMAKE_CURRENT_BINARY_DIR}/gen/prp_class2_swcl//exm__prp_class2_SWCL_flatcfg.json" )

vrteb_generate_ecucfg(
    OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/gen
    ECUCFG_LIB "${THIS_TEST_NAME}_cfg"
    ARXML ${ARXML_FILES}
    ECUCFG_COMMAND "flatbuffers"
    ECUCFGALL
    FC_NAME "EXM"
    HEADER_SCHEMA  ${fbs_bin}
    BINARY_SCHEMA ${fbs_bin}
    BINARY_JSON_DATA ${json_bin}
)

target_sources(${THIS_TEST_NAME} PRIVATE 
    main.cpp
    T_CFGDRIVER_UT.cpp
)

target_link_libraries(${THIS_TEST_NAME}
    INTERFACE "${THIS_TEST_NAME}_cfg"
    PRIVATE EXM::CFGLDR
    PRIVATE EXM::MFE
    PRIVATE EXM::UTILS
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_SUPPORT
)

target_include_directories(${THIS_TEST_NAME}
     PRIVATE ${EM_APPL}/deliverables/src/config_loader/inc/cfgldr/
)



add_dependencies(${THIS_TEST_NAME}
     "${THIS_TEST_NAME}_cfg"
)

add_custom_command(TARGET ${THIS_TEST_NAME} POST_BUILD
    COMMAND  COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_SOURCE_DIR}/_bin/${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/bin/FS1/
    COMMAND  COMMAND ${CMAKE_COMMAND} -E copy   ${CMAKE_CURRENT_BINARY_DIR}/gen/flatc/exm__prp_class1_SWCL_flatcfg.bin  ${CMAKE_SOURCE_DIR}/_bin/${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/bin/FS1/
    COMMAND  COMMAND ${CMAKE_COMMAND} -E copy  ${CMAKE_CURRENT_BINARY_DIR}/gen/flatc/exm__prp_class2_SWCL_flatcfg.bin   ${CMAKE_SOURCE_DIR}/_bin/${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/bin/FS1/
    VERBATIM
)