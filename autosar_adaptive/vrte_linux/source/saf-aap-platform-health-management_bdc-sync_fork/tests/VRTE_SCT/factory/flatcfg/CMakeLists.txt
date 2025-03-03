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

set(ct_factory_flatcfg_gen_dir ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_SCT/Factory/flatcfg)
set(ct_factory_flatcfg_arxml_dir ${CMAKE_SOURCE_DIR}/tests/VRTE_SCT/factory/flatcfg/model_${ARA_VERSION})
set(ct_factory_flatcfg_model_dsl ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/dsls)

# Generate Flatbuffer Files
file(GLOB_RECURSE ct_factory_flatcfg_input_arxml "${PROJECT_SOURCE_DIR}/tests/VRTE_SCT/factory/flatcfg/model_${ARA_VERSION}/*.arxml")
vrteb_generate_ecucfg(
    OUTDIR ${ct_factory_flatcfg_gen_dir}
    ECUCFG_LIB ct_factory_flatcfg_gen_binary_vrteb
    ARXML ${ct_factory_flatcfg_input_arxml}
    DSL ${ct_factory_flatcfg_model_dsl}/PHM.ecucfgdsl
    HEADER_SCHEMA ${ct_factory_flatcfg_gen_dir}/phm_flatcfg.fbs
    BINARY_SCHEMA ${ct_factory_flatcfg_gen_dir}/phm_flatcfg.fbs
    BINARY_JSON_DATA
    ${ct_factory_flatcfg_gen_dir}/ct_interfacesupervisionrecovery/phm__CT_InterfaceSupervisionRecovery_flatcfg.json
    ${ct_factory_flatcfg_gen_dir}/ct_interfacesupervision/phm__CT_InterfaceSupervision_flatcfg.json
    ${ct_factory_flatcfg_gen_dir}/ct_interface/phm__CT_Interface_flatcfg.json
    ECUCFG_COMMAND "flatbuffers"
    VERBOSE False
)

vrteb_generate_ecucfg(
    OUTDIR ${ct_factory_flatcfg_gen_dir}
    ECUCFG_LIB ct_factory_phmcore_flatcfg_gen_binary_vrteb
    ARXML ${ct_factory_flatcfg_input_arxml}
    DSL ${ct_factory_flatcfg_model_dsl}/PHMCORE.ecucfgdsl
    HEADER_SCHEMA ${ct_factory_flatcfg_gen_dir}/phmcore_flatcfg.fbs
    BINARY_SCHEMA ${ct_factory_flatcfg_gen_dir}/phmcore_flatcfg.fbs
    BINARY_JSON_DATA
    ${ct_factory_flatcfg_gen_dir}/ct_coreswcl/phmcore__CT_CoreSwcl_flatcfg.json
    ECUCFG_COMMAND "flatbuffers"
    VERBOSE False
)


add_custom_target(
    ct_factory_flatcfg_gen_binary
    DEPENDS
    ct_factory_flatcfg_gen_binary_vrteb
    ct_factory_phmcore_flatcfg_gen_binary_vrteb
    ${ct_factory_flatcfg_gen_dir}/flatc/phm__CT_InterfaceSupervisionRecovery_flatcfg.bin
    ${ct_factory_flatcfg_gen_dir}/flatc/phm__CT_InterfaceSupervision_flatcfg.bin
    ${ct_factory_flatcfg_gen_dir}/flatc/phm__CT_Interface_flatcfg.bin
    ${ct_factory_flatcfg_gen_dir}/flatc/phmcore__CT_CoreSwcl_flatcfg.bin
)

phm_sct(NAME Factory_FlatCfg_SCT
    SRC_FILES
        Factory_FlatCfg_SCT.cpp
    LINKS
        vrte::flatcfg-lib
        factory
        ifexm
        ifappl_common
        ifappl_daemon
        ipc
        logging-dlt
        recovery_action_api
        supervision
        timers
        exm-database-client-stub
        exm-state-client-stub
    DEPENDS
        ct_factory_flatcfg_gen_binary
)

install(
    DIRECTORY ${ct_factory_flatcfg_gen_dir}/flatc/
    DESTINATION tests/phm/component/etc/ecu-cfg/factory
    COMPONENT package_test_ct
    FILES_MATCHING
    PATTERN "phm__*.bin"
    PATTERN "phmcore__*.bin"
)

# A copy of CT_InterfaceSupervisionRecovery is used by Daemon_SCT
install(
    FILES ${ct_factory_flatcfg_gen_dir}/flatc/phm__CT_InterfaceSupervisionRecovery_flatcfg.bin
    DESTINATION tests/phm/component/etc/ecu-cfg/daemon
    COMPONENT package_test_ct
)
