# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

include(vrteb_fs_cli)

set(ct_phmlib_gen_dir ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_SCT/PhmLib/flatcfg)
set(ct_phmlib_model_dsl ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/dsls/PHM.ecucfgdsl)

file(GLOB_RECURSE ct_phmlib_input_arxml "${CMAKE_SOURCE_DIR}/tests/VRTE_SCT/phmlib/model_${ARA_VERSION}/*.arxml")
vrteb_generate_ecucfg(
    OUTDIR ${ct_phmlib_gen_dir}
    ECUCFG_LIB ct_phmlib_gen_flatbuffer_vrteb
    ARXML ${ct_phmlib_input_arxml}
    DSL ${ct_phmlib_model_dsl}
    HEADER_SCHEMA ${ct_phmlib_gen_dir}/phm_flatcfg.fbs
    BINARY_SCHEMA ${ct_phmlib_gen_dir}/phm_flatcfg.fbs
    BINARY_JSON_DATA
    ${ct_phmlib_gen_dir}/phmlibsct/phm_phm_sct_test_app_proc__PhmLibSCT_flatcfg.json
    ECUCFG_COMMAND "flatbuffers"
    VERBOSE False
)

add_custom_target(
    ct_phmlib_gen_flatbuffer
    DEPENDS
    ct_phmlib_gen_flatbuffer_vrteb
    ${ct_phmlib_gen_dir}/flatc/phm_phm_sct_test_app_proc__PhmLibSCT_flatcfg.bin
)

phm_sct(NAME PhmLib_SCT
    SRC_FILES
    PhmLib_SCT.cpp
    LINKS
    phm-lib
    ifappl_common
    ipc
    logging
)

add_dependencies(PhmLib_SCT ct_phmlib_gen_flatbuffer)

install(
    DIRECTORY ${ct_phmlib_gen_dir}/flatc/
    DESTINATION tests/phm/component/etc/ecu-cfg/phmlib
    COMPONENT package_test_ct
    FILES_MATCHING PATTERN "phm_*.bin"
)
