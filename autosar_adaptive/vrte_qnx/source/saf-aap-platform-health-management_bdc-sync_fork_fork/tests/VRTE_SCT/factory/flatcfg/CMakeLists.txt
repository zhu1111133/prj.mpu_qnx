# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ================================================================================

include(vrteb_fs_cli)
set(ct_factory_flatcfg_gen_dir ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_SCT/Factory/flatcfg)
set(path_to_model ${CMAKE_CURRENT_SOURCE_DIR}/model_${ARA_VERSION})
set(ct_factory_flatcfg_model_dsl ${CMAKE_SOURCE_DIR}/studioartifacts/${ARA_VERSION}/dsls)

file(GLOB ct_factory_flatcfg_input_arxml "${path_to_model}/*.arxml")
file(GLOB static_arxmls "${path_to_model}/static_arxmls/*.arxml")
list(APPEND ct_factory_flatcfg_input_arxml ${static_arxmls})

# Macro to get names of subdirectories 
MACRO(SUBDIRLIST result curdir)
  FILE(GLOB children RELATIVE ${curdir} ${curdir}/*)
  SET(dirlist "")
  FOREACH(child ${children})
    IF(IS_DIRECTORY ${curdir}/${child})
      IF(NOT ${child} MATCHES "static_arxmls")
        LIST(APPEND dirlist ${child})
      ENDIF()
    ENDIF()
  ENDFOREACH()
  SET(${result} ${dirlist})
ENDMACRO()

function (factory_sct_generate_ecucfg sct_ecucfg_config_name)
    set(verbose ${ARGN})

    if(${verbose})
        message(STATUS ">>>> ------------------------------------------")
        message(STATUS ">>>> FACTORY_SCT_GENERATE_ECUCFG")
        message(STATUS ">>>> ------------------------------------------")
        message(STATUS ">>>> factory_sct_generate_ecucfg called with the following parameters:")
        message(STATUS ">>>> ------------------------------------------")
        message(STATUS ">>>> sct_ecucfg_config_name: ${sct_ecucfg_config_name}")
        message(STATUS ">>>> ct_factory_flatcfg_input_arxml: ${ct_factory_flatcfg_input_arxml}")
        message(STATUS ">>>> ct_factory_flatcfg_gen_dir: ${ct_factory_flatcfg_gen_dir}")
        message(STATUS ">>>> ------------------------------------------")
    endif()

    set(phm_model_out_dir "${ct_factory_flatcfg_gen_dir}/phm_model/${sct_ecucfg_config_name}")
    vrteb_generate_ecucfg(
        OUTDIR ${phm_model_out_dir}
        ECUCFG_LIB ct_factory_phm_flatcfg_gen_binary_vrteb_${sct_ecucfg_config_name}
        ARXML 
        ${ct_factory_flatcfg_input_arxml}
        ${path_to_model}/${sct_ecucfg_config_name}/phmtest_system_main.arxml
        DSL ${ct_factory_flatcfg_model_dsl}/PHM.ecucfgdsl
        HEADER_SCHEMA ${phm_model_out_dir}/phm_flatcfg.fbs
        BINARY_SCHEMA ${phm_model_out_dir}/phm_flatcfg.fbs
        BINARY_JSON_DATA
        ${phm_model_out_dir}/ct_multipleinterfacesupervisionrecovery/phm__CT_MultipleInterfaceSupervisionRecovery_flatcfg.json
        ${phm_model_out_dir}/ct_multipleinterfacesupervision/phm__CT_MultipleInterfaceSupervision_flatcfg.json
        ${phm_model_out_dir}/ct_singleinterfacesupervision/phm__CT_SingleInterfaceSupervision_flatcfg.json
        ${phm_model_out_dir}/ct_singleinterfacesupervisionrecovery/phm__CT_SingleInterfaceSupervisionRecovery_flatcfg.json
        ECUCFG_COMMAND "flatc"
        TOOL_CMD_OPTIONS -fbs -json
        VERBOSE ${verbose}
        GENERATE_CPP FALSE
    )

    set(phmcore_model_out_dir "${ct_factory_flatcfg_gen_dir}/phmcore_model/${sct_ecucfg_config_name}")
    vrteb_generate_ecucfg(
        OUTDIR ${phmcore_model_out_dir}
        ECUCFG_LIB ct_factory_phmcore_flatcfg_gen_binary_vrteb_${sct_ecucfg_config_name}
        ARXML 
        ${ct_factory_flatcfg_input_arxml}
        ${path_to_model}/${sct_ecucfg_config_name}/phmtest_system_main.arxml
        DSL ${ct_factory_flatcfg_model_dsl}/PHMCORE.ecucfgdsl
        HEADER_SCHEMA ${phmcore_model_out_dir}/phmcore_flatcfg.fbs
        BINARY_SCHEMA ${phmcore_model_out_dir}/phmcore_flatcfg.fbs
        BINARY_JSON_DATA
        ${phmcore_model_out_dir}/ct_coreswcl/phmcore__CT_CoreSwcl_flatcfg.json
        ECUCFG_COMMAND "flatc"
        TOOL_CMD_OPTIONS -fbs -json
        VERBOSE ${verbose}
        GENERATE_CPP FALSE
    )
endfunction (factory_sct_generate_ecucfg)

function (factory_sct_install_flatc sct_flatc_config_name)
    install(
        DIRECTORY 
            ${ct_factory_flatcfg_gen_dir}/phm_model/${sct_flatc_config_name}/flatc/ct_multipleinterfacesupervisionrecovery/
            ${ct_factory_flatcfg_gen_dir}/phm_model/${sct_flatc_config_name}/flatc/ct_multipleinterfacesupervision/
            ${ct_factory_flatcfg_gen_dir}/phm_model/${sct_flatc_config_name}/flatc/ct_singleinterfacesupervision/
            ${ct_factory_flatcfg_gen_dir}/phm_model/${sct_flatc_config_name}/flatc/ct_singleinterfacesupervisionrecovery/
            ${ct_factory_flatcfg_gen_dir}/phmcore_model/${sct_flatc_config_name}/flatc/ct_coreswcl/
        DESTINATION tests/phm/component/etc/ecu-cfg/factory/${sct_flatc_config_name}
        COMPONENT package_test_ct
        FILES_MATCHING
        PATTERN "phm__*.bin"
        PATTERN "phmcore__*.bin"
    )
endfunction(factory_sct_install_flatc)

SUBDIRLIST(SUBDIRS ${path_to_model})

set(phmcore_models "")
set(ct_factory_phm_flatcfg_gen_binary_vrteb_list "")
set(ct_factory_phmcore_flatcfg_gen_binary_vrteb_list "")

FOREACH(subdir ${SUBDIRS})
    factory_sct_generate_ecucfg(${subdir} TRUE)
    factory_sct_install_flatc(${subdir})
    list(APPEND ct_factory_phm_flatcfg_gen_binary_vrteb_list ct_factory_phm_flatcfg_gen_binary_vrteb_${subdir}_gen)
    list(APPEND ct_factory_phmcore_flatcfg_gen_binary_vrteb_list ct_factory_phmcore_flatcfg_gen_binary_vrteb_${subdir}_gen)
ENDFOREACH()

phm_sct(NAME Factory_SCT
    SRC_FILES
        Factory_SCT.cpp
    LINKS
        vrte::flatcfg-lib
        factory
        ifexm
        ifappl
        ipc
        logging
        recovery_action_api
        supervision
        timers
        exm-database-client-mock-lib-sct
    DEPENDS
        ${ct_factory_phm_flatcfg_gen_binary_vrteb_list}
        ${ct_factory_phmcore_flatcfg_gen_binary_vrteb_list}
)
