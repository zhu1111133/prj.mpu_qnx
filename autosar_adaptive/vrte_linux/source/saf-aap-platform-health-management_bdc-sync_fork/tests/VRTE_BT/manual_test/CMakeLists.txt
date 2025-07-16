#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

include(vrteb_fs_cli)
find_package(log-cfg-adaptor CONFIG REQUIRED)

#Setup path for flatbuffer generation
set(bt_smoketest_arxml_input_dir ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/manual_test/model_${ARA_VERSION})
set(bt_smoketest_flacfg_model_dsl ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/dsls/PHM.ecucfgdsl)
set(bt_smoketest_gen_dir ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_BT/manual_test)
set(bt_smoketest_flatcfg_log_gen_dir ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_BT/manual_test/log)

set(phm_model_ftl_dir ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/ftls/)

add_custom_command(
    OUTPUT ${bt_smoketest_gen_dir}/bt_smoketest_gen_header.txt
    # Generated PHM header files from arxml
    COMMAND $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs
        -b ${bt_smoketest_arxml_input_dir}
        -fp **.arxml 
        phm 
        -o ${bt_smoketest_gen_dir}
        -ftl ${phm_model_ftl_dir}
    # Generate representive output file for make
    COMMAND echo
        "Generated PHM HEADER from ARMXL files."
        > ${bt_smoketest_gen_dir}/bt_smoketest_gen_header.txt
    VERBATIM
)
add_custom_target(
    bt_smoketest_gen_header
    DEPENDS ${bt_smoketest_gen_dir}/bt_smoketest_gen_header.txt
)

file(GLOB_RECURSE bt_smoketest_flatcfg_input_arxml "${bt_smoketest_arxml_input_dir}/*.arxml")
# Generate flatbuffer json from arxml files
vrteb_generate_ecucfg(
    OUTDIR ${bt_smoketest_gen_dir}
    ECUCFG_LIB bt_smoketest_gen_flatcfg_vrteb
    ARXML ${bt_smoketest_flatcfg_input_arxml}
    DSL ${bt_smoketest_flacfg_model_dsl}
    HEADER_SCHEMA ${bt_smoketest_gen_dir}/phm_flatcfg.fbs
    BINARY_SCHEMA ${bt_smoketest_gen_dir}/phm_flatcfg.fbs
    BINARY_JSON_DATA
        ${bt_smoketest_gen_dir}/binarytests_supervision_deadline/phm__BinaryTests_Supervision_Deadline_flatcfg.json
        ${bt_smoketest_gen_dir}/binarytests_supervision_deadline/phm_phm_se0normal__BinaryTests_Supervision_Deadline_flatcfg.json
        ${bt_smoketest_gen_dir}/binarytests_supervision_deadline/phm_phm_se2timeout__BinaryTests_Supervision_Deadline_flatcfg.json
        ${bt_smoketest_gen_dir}/binarytests_supervision_deadline/phm_phm_se3normal__BinaryTests_Supervision_Deadline_flatcfg.json
        ${bt_smoketest_gen_dir}/binarytests_supervision_deadline/phm_phm_se4timeout__BinaryTests_Supervision_Deadline_flatcfg.json
        ${bt_smoketest_gen_dir}/binarytests_supervision_deadline/phm_phm_se5consecutivesrcerror__BinaryTests_Supervision_Deadline_flatcfg.json
    ECUCFG_COMMAND "flatbuffers"
    VERBOSE False
)

set(DSL_SWCL "${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_SWCL.ecucfgdsl")

# Generate flatbuffer log configuration
if(${ARA_VERSION} STREQUAL "ar-21-11")
    file(GLOB_RECURSE bt_smoketest_flatcfg_arxml_files "${bt_smoketest_arxml_input_dir}/*.arxml")
    vrteb_generate_ecucfg(
        OUTDIR ${bt_smoketest_flatcfg_log_gen_dir}
        ECUCFG_LIB bt_smoketest_log_swcl_flatcfg_json_gen
        ARXML ${bt_smoketest_flatcfg_arxml_files}
        DSL ${DSL_SWCL}
        HEADER_SCHEMA ${bt_smoketest_flatcfg_log_gen_dir}/log_flatcfg.fbs
        BINARY_SCHEMA ${bt_smoketest_flatcfg_log_gen_dir}/log_flatcfg.fbs
        BINARY_JSON_DATA
            ${bt_smoketest_flatcfg_log_gen_dir}/phmtestframeworkbase/log_dltd__PhmTestFrameworkBase_flatcfg.json
            ${bt_smoketest_flatcfg_log_gen_dir}/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.json
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE False
    )

    add_custom_target(
        bt_smoketest_log_ecucfg_gen
        DEPENDS
            bt_smoketest_log_swcl_flatcfg_json_gen
            ${bt_smoketest_flatcfg_log_gen_dir}/flatc/log_dltd__PhmTestFrameworkBase_flatcfg.bin
            ${bt_smoketest_flatcfg_log_gen_dir}/flatc/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
    )
endif()

add_custom_target(
    bt_smoketest_gen_flatcfg
    DEPENDS
        bt_smoketest_gen_flatcfg_vrteb
        bt_smoketest_log_ecucfg_gen
        ${bt_smoketest_gen_dir}/flatc/phm__BinaryTests_Supervision_Deadline_flatcfg.bin
        ${bt_smoketest_gen_dir}/flatc/phm_phm_se0normal__BinaryTests_Supervision_Deadline_flatcfg.bin
        ${bt_smoketest_gen_dir}/flatc/phm_phm_se2timeout__BinaryTests_Supervision_Deadline_flatcfg.bin
        ${bt_smoketest_gen_dir}/flatc/phm_phm_se3normal__BinaryTests_Supervision_Deadline_flatcfg.bin
        ${bt_smoketest_gen_dir}/flatc/phm_phm_se4timeout__BinaryTests_Supervision_Deadline_flatcfg.bin
        ${bt_smoketest_gen_dir}/flatc/phm_phm_se5consecutivesrcerror__BinaryTests_Supervision_Deadline_flatcfg.bin
)

add_library(
    bt_smoketest_utilities
    phmdemo_utilities.cpp
)
target_include_directories(bt_smoketest_utilities
    PUBLIC ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_BT/manual_test/
)

phm_bt(NAME phm_se0Normal              SRC_FILES phm_se0Normal.cpp              LINKS bt_smoketest_utilities
       DEPENDS bt_smoketest_gen_flatcfg bt_smoketest_gen_header)
phm_bt(NAME phm_se2Timeout             SRC_FILES phm_se2Timeout.cpp             LINKS bt_smoketest_utilities
       DEPENDS bt_smoketest_gen_flatcfg bt_smoketest_gen_header)
phm_bt(NAME phm_se3Normal              SRC_FILES phm_se3Normal.cpp              LINKS bt_smoketest_utilities
       DEPENDS bt_smoketest_gen_flatcfg bt_smoketest_gen_header)
phm_bt(NAME phm_se4Timeout             SRC_FILES phm_se4Timeout.cpp             LINKS bt_smoketest_utilities
       DEPENDS bt_smoketest_gen_flatcfg bt_smoketest_gen_header)
phm_bt(NAME phm_se5ConsecutiveSrcError SRC_FILES phm_se5ConsecutiveSrcError.cpp LINKS bt_smoketest_utilities
       DEPENDS bt_smoketest_gen_flatcfg bt_smoketest_gen_header)

install(
    FILES ${bt_smoketest_gen_dir}/flatc/phm_phm_se0normal__BinaryTests_Supervision_Deadline_flatcfg.bin
    DESTINATION dynamic/apps/swtests/PHM_SmokeTest/etc/ecu-cfg/${ARA_VERSION}/process_se0
    COMPONENT package_test_bt
)
install(
    FILES ${bt_smoketest_gen_dir}/flatc/phm_phm_se2timeout__BinaryTests_Supervision_Deadline_flatcfg.bin
    DESTINATION dynamic/apps/swtests/PHM_SmokeTest/etc/ecu-cfg/${ARA_VERSION}/process_se2
    COMPONENT package_test_bt
)
install(
    FILES ${bt_smoketest_gen_dir}/flatc/phm_phm_se3normal__BinaryTests_Supervision_Deadline_flatcfg.bin
    DESTINATION dynamic/apps/swtests/PHM_SmokeTest/etc/ecu-cfg/${ARA_VERSION}/process_se3
    COMPONENT package_test_bt
)
install( 
    FILES ${bt_smoketest_gen_dir}/flatc/phm_phm_se4timeout__BinaryTests_Supervision_Deadline_flatcfg.bin
    DESTINATION dynamic/apps/swtests/PHM_SmokeTest/etc/ecu-cfg/${ARA_VERSION}/process_se4
    COMPONENT package_test_bt
)
install(
    FILES ${bt_smoketest_gen_dir}/flatc/phm_phm_se5consecutivesrcerror__BinaryTests_Supervision_Deadline_flatcfg.bin
    DESTINATION dynamic/apps/swtests/PHM_SmokeTest/etc/ecu-cfg/${ARA_VERSION}/process_se5
    COMPONENT package_test_bt
)

install(
    FILES 
        ${bt_smoketest_gen_dir}/flatc/phm__BinaryTests_Supervision_Deadline_flatcfg.bin
    DESTINATION saf-aap-platform-health-management/etc/ecu-cfg/${ARA_VERSION}/PHM_SmokeTest
    COMPONENT package_test_bt
)
# since test-bt also installs the following file, below command is needed only for phm-lib variant
if(BUILD_PACKAGE_LIB)
    install(
        FILES ${bt_smoketest_flatcfg_log_gen_dir}/flatc/log_dltd__PhmTestFrameworkBase_flatcfg.bin 
        DESTINATION dev-aap-dlt/etc/ecu-cfg
        COMPONENT package_test_bt
    )
endif()

install(
    FILES ${bt_smoketest_flatcfg_log_gen_dir}/flatc/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin 
    DESTINATION saf-aap-platform-health-management/etc/ecu-cfg/${ARA_VERSION}/PHM_SmokeTest
    COMPONENT package_test_bt
)
