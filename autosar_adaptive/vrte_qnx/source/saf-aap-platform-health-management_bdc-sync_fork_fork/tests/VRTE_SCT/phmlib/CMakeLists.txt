# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# Copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ================================================================================

include(vrteb_fs_cli)

set(ct_phmlib_gen_dir ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_SCT/PhmLib/flatcfg)
set(ct_phmlib_model_dsl ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/dsls/PHM.ecucfgdsl)

file(GLOB_RECURSE ct_phmlib_input_arxml "${CMAKE_SOURCE_DIR}/tests/VRTE_SCT/phmlib/model_${ARA_VERSION}/*.arxml")
vrteb_generate_ecucfg(
    OUTDIR ${ct_phmlib_gen_dir}/phm_model
    ECUCFG_LIB ct_phmlib_gen_flatbuffer_vrteb
    ARXML ${ct_phmlib_input_arxml}
    DSL ${ct_phmlib_model_dsl}
    HEADER_SCHEMA ${ct_phmlib_gen_dir}/phm_model/phm_flatcfg.fbs
    BINARY_SCHEMA ${ct_phmlib_gen_dir}/phm_model/phm_flatcfg.fbs
    BINARY_JSON_DATA
    ${ct_phmlib_gen_dir}/phm_model/phmlibsct/phm_phm_sct_test_app_proc__PhmLibSCT_flatcfg.json
    ECUCFG_COMMAND "flatc"
    TOOL_CMD_OPTIONS -fbs -json
    VERBOSE False
    GENERATE_CPP TRUE
)

phm_sct(NAME PhmLib_SCT
    SRC_FILES
        PhmLib_SCT.cpp
    LINKS
        phm-lib
        ipc
        logging
    INCLUDES
        ${log-framework-if_MOCK_INCLUDE_DIRS}
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log/ara/log
)

add_dependencies(PhmLib_SCT ct_phmlib_gen_flatbuffer_vrteb_gen)

install(
    FILES ${ct_phmlib_gen_dir}/phm_model/flatc/phmlibsct/phm_phm_sct_test_app_proc__PhmLibSCT_flatcfg.bin
    DESTINATION tests/phm/component/etc/ecu-cfg/phmlib/swcl_valid_version
    COMPONENT package_test_ct
)

install(
    FILES ${ct_phmlib_gen_dir}/phm_model/flatc/phmlibsct/phm_phm_sct_test_app_proc__PhmLibSCT_flatcfg.bin
    DESTINATION tests/phm/component/etc/ecu-cfg/phmlib/too_may_configs
    COMPONENT package_test_ct
)

install(
    FILES ${ct_phmlib_gen_dir}/phm_model/flatc/phmlibsct/phm_phm_sct_test_app_proc__PhmLibSCT_flatcfg.bin
    RENAME phm_phm_sct_test_app_proc__PhmLibSCT2_flatcfg.bin
    DESTINATION tests/phm/component/etc/ecu-cfg/phmlib/too_may_configs
    COMPONENT package_test_ct
)

# Reuse stress-test setup to generate swcl configuration with invalid version
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/tests/VRTE_BT/test_application")
include(test_generation)

# Generates SWCL configuration file with invalid major version
test_generation(
    CONFIG_NAME phmlib_swcl_invalid_major_version
    SUPERVISED_ENTITIES 1
    CHECKPOINTS 1
    PROCESSES 1
    ALIVE_MIN 1
    ALIVE_MAX 15
    ALIVE_REF_CYCLE 120
    ALIVE_FAILED_CYCLE_TOLERANCE 10
    VERSION_MAJOR 5
    VERSION_MINOR 0
)

install(
    DIRECTORY ${CMAKE_BINARY_DIR}/tests/VRTE_SCT/phmlib/phmlib_swcl_invalid_major_version/binary/
    DESTINATION tests/phm/component/etc/ecu-cfg/phmlib/swcl_invalid_major_version
    COMPONENT package_test_ct
    FILES_MATCHING PATTERN "phm__phmtestproc*.bin"
)

# Generates SWCL configuration file with invalid minor version
test_generation(
    ALIVE
    CONFIG_NAME phmlib_swcl_invalid_minor_version
    SUPERVISED_ENTITIES 1
    CHECKPOINTS 1
    PROCESSES 1
    ALIVE_MIN 1
    ALIVE_MAX 15
    ALIVE_REF_CYCLE 120
    ALIVE_FAILED_CYCLE_TOLERANCE 10
    VERSION_MAJOR 6
    VERSION_MINOR 20
)

install(
    DIRECTORY ${CMAKE_BINARY_DIR}/tests/VRTE_SCT/phmlib/phmlib_swcl_invalid_minor_version/binary/
    DESTINATION tests/phm/component/etc/ecu-cfg/phmlib/swcl_invalid_minor_version
    COMPONENT package_test_ct
    FILES_MATCHING PATTERN "phm__phmtestproc*.bin"
)