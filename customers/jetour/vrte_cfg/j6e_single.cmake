# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************


# Here we include the two custom cmake scriptss for generating ecucfg and someipcfg
# They should be replaced by the cmake functions provided with the vrte delivery
# and vrteb_generate_someipconfig  is not yet implemented (r19-11) so own implmentation is used

include(vrteb_fs_cli)
add_custom_target(ecu_cfg_build ALL)

#workaround for VRTE_FS_0027 error
#set(VRTEB_CONTINUE_ON_ERROR "true")

set(EXECUTION_TARGET_PREFIX "${RB_CFG_PATH}/j6e_single_machine")

# This is a globbing expression, it adds all .arxml file in the project to the lis ${PA3_ARXML}
file(GLOB_RECURSE PLATFORM "${EXECUTION_TARGET_PREFIX}/ExecutionManifest/*.arxml")
#file(GLOB_RECURSE SAMPLEAPP "${EXECUTION_TARGET_PREFIX}/executable/sample_app/*.arxml")
file(GLOB_RECURSE EINC_SERVER "${EXECUTION_TARGET_PREFIX}/executable/einc_app/*.arxml")
#file(GLOB_RECURSE IT_UsrDocMethod "${EXECUTION_TARGET_PREFIX}/executable/IT_UsrDocMethod/*.arxml")
#file(GLOB_RECURSE SOMEIP_ETS "${EXECUTION_TARGET_PREFIX}/executable/someip_ets/*.arxml")
file(GLOB_RECURSE MDIAG "${EXECUTION_TARGET_PREFIX}/executable/MDiag/*.arxml")
file(GLOB_RECURSE ESM "${EXECUTION_TARGET_PREFIX}/executable/esm/*.arxml")
file(GLOB_RECURSE ESMTEST "${EXECUTION_TARGET_PREFIX}/executable/esmTest/*.arxml")
file(GLOB_RECURSE EVM "${EXECUTION_TARGET_PREFIX}/executable/EvM/*.arxml")
file(GLOB_RECURSE EVMTest "${EXECUTION_TARGET_PREFIX}/executable/EvMTest/*.arxml")
file(GLOB_RECURSE VARIANT "${EXECUTION_TARGET_PREFIX}/executable/variant_service/*.arxml")
file(GLOB_RECURSE Timesync "${EXECUTION_TARGET_PREFIX}/executable/Timesync/*.arxml")
#file(GLOB_RECURSE Thermal "${EXECUTION_TARGET_PREFIX}/executable/thermal/*.arxml")
file(GLOB_RECURSE LogServer "${EXECUTION_TARGET_PREFIX}/executable/LogServer/*.arxml")
file(GLOB_RECURSE LCM "${EXECUTION_TARGET_PREFIX}/executable/LCM/*.arxml")
file(GLOB_RECURSE LCM_ShutdownOS "${EXECUTION_TARGET_PREFIX}/executable/LCM_ShutdownOS/*.arxml")
file(GLOB_RECURSE OTA_CLIENT "${EXECUTION_TARGET_PREFIX}/executable/otaclient/*.arxml")
#file(GLOB_RECURSE VEHICLE_DRIVER "${EXECUTION_TARGET_PREFIX}/executable/vehicle_driver/*.arxml")
#file(GLOB_RECURSE VEHICLE_STATE_MANAGER "${EXECUTION_TARGET_PREFIX}/executable/vehicle_state_manager/*.arxml")
#file(GLOB_RECURSE DSSAD "${EXECUTION_TARGET_PREFIX}/executable/Dssad/*.arxml")
file(GLOB_RECURSE SECM "${EXECUTION_TARGET_PREFIX}/executable/sec_manager/*.arxml")
#include the machine manifest, machine states, prp software cluster
file(GLOB_RECURSE M_BASE  "${EXECUTION_TARGET_PREFIX}/machine_manifest/*.arxml")
file(GLOB_RECURSE COMMON "${RB_CFG_PATH}/instances/SWTestInjct_ServiceInstanceManifest.arxml")
file(GLOB_RECURSE INTERFACES_ALL "${ROOT_PROJECT_PATH}/com/vrte/interfaces/*.arxml")
file(GLOB_RECURSE SPECIFIC_INTERFACES "${RB_CFG_PATH}/j6e_single_machine/specific_interfaces/evm_types.arxml")
file(GLOB_RECURSE PKG_MANAGER "${EXECUTION_TARGET_PREFIX}/executable/pkg_manager/*.arxml")
file(GLOB_RECURSE VPKG_MANAGER "${EXECUTION_TARGET_PREFIX}/executable/vpkg_manager/*.arxml")
file(GLOB_RECURSE FLASH_ADAPTER "${EXECUTION_TARGET_PREFIX}/executable/flash_adapter/*.arxml")
file(GLOB_RECURSE FDBUS "${EXECUTION_TARGET_PREFIX}/executable/FdBus/*.arxml")
file(GLOB_RECURSE APP_MONITOR "${EXECUTION_TARGET_PREFIX}/executable/app_monitor/*.arxml")
file(GLOB_RECURSE PESME "${EXECUTION_TARGET_PREFIX}/executable/ESME/*.arxml")
file(GLOB_RECURSE HWMONITOR "${EXECUTION_TARGET_PREFIX}/executable/hwmonitor/*.arxml")
file(GLOB_RECURSE PESME_IF "${EXECUTION_TARGET_PREFIX}/executable/ESME_IF/*.arxml")
file(GLOB_RECURSE DV_DIAG "${EXECUTION_TARGET_PREFIX}/executable/dv_service/*.arxml")
file(GLOB_RECURSE ASW "${EXECUTION_TARGET_PREFIX}/executable/asw/*.arxml")
#remove all arxml files from stm-aap-state-manager-project

# This is VERY project specific!
set (APPS_ARXML ${PLATFORM} ${M_BASE} ${COMMON} ${INTERFACES_ALL} ${SPECIFIC_INTERFACES} ${SAMPLEAPP} ${IT_UsrDocMethod} ${MDIAG} ${ESM} ${ESMTEST} ${EVM} ${EVMTest} ${EINC_SERVER} ${LCM} ${APP_MONITOR} ${Timesync} ${Thermal} ${LogServer} ${VARIANT} ${OTA_CLIENT} ${VEHICLE_DRIVER} ${VEHICLE_STATE_MANAGER} ${DSSAD} ${SECM} ${SOMEIP_ETS} ${PKG_MANAGER} ${VPKG_MANAGER} ${FLASH_ADAPTER} ${FDBUS} ${PESME} ${HWMONITOR} ${PESME_IF} ${DV_DIAG} ${ASW} ${LCM_ShutdownOS})


list(REMOVE_ITEM APPS_ARXML "${ROOT_PROJECT_PATH}/com/vrte/interfaces/PHMContributions_W3_Master.arxml")
list(REMOVE_ITEM APPS_ARXML "${ROOT_PROJECT_PATH}/com/vrte/interfaces/PhmRecoveryNotificationMapping_W3_Master.arxml")

message("CMAKE_CXX_COMPILER_TARGET ${CMAKE_CXX_COMPILER_TARGET}")

message(STATUS ">>>> VRTE_SDK_ROOT:                     ${VRTE_SDK_ROOT}")

# Glob ARXML file of HK delivery. Remove files that we provide with our project
# Then call vrteb generate ecucfg and someip
IF(EXISTS "${VRTE_SDK_ROOT}/share")
    file(GLOB_RECURSE PRP_ARXML
        "${VRTE_SDK_ROOT}/share/arxml_integration/ExecutionManifest/dev-aap-dlt_ExecutionManifest.arxml"
        "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/*.arxml"
        "${VRTE_SDK_ROOT}/share/arxml/dia-diagnostic-manager-rb-dm_dcm.arxml"
        "${VRTE_SDK_ROOT}/share/arxml_integration/sec-aap-crypto/*.arxml"
        "${VRTE_SDK_ROOT}/share/arxml_integration/Persistency/*.arxml"
        "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/*.arxml"
        "${VRTE_SDK_ROOT}/share/arxml_integration/ucm-pkg-manager/ucm_aap_pkgmanager_ApplicationDesign.arxml"
        )

    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/Persistency/rb_stm_Persistency_AppDesign.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/Persistency/rb_stm_Persistency_Deployment.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/DEXT_dia-diagnostic-manager.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/DEXT_dia-diagnostic-manager_EcuReset_snippet.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb-dm_ecureset_description.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb-dm_dcm.arxml")

    set(arxml ${APPS_ARXML} ${PRP_ARXML} ${hk_arxml_stm})

    message("The tatol arxml:::: ${arxml}")

    # set(ecucfg_lib_name ecucfg)
    set(dsomeip_lib_name dsomeip)
    vrteb_generate_dsomeip(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/dsomeip
        DSOMEIP_LIB ${dsomeip_lib_name}
        ARXML ${arxml}
        VERBOSE
    )
    add_dependencies(ecu_cfg_build  dsomeip)
    # link_libraries(${ecucfg_lib_name})

    set(exm_fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/exm_flatcfg.fbs")
    set(exm_json_bin
	    ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/exm__prp_class1_SWCL_flatcfg.json
    )

    message(STATUS "exm_json_bin: ${exm_json_bin}")
    set(flatcfg_exm_lib flatcfg_exm_lib)
    vrteb_generate_ecucfg(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/
        ECUCFG_LIB ${flatcfg_exm_lib}
        ARXML ${arxml}
        #FC_NAME "exm"
        HEADER_SCHEMA ${exm_fbs_bin}
        BINARY_SCHEMA ${exm_fbs_bin}
        BINARY_JSON_DATA ${exm_json_bin}
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE
        DSL ${VRTE_SDK_ROOT}/studioartifacts/dsls/EXM.ecucfgdsl
    )

    set(log_fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/log_flatcfg.fbs")
    set (log_json_bin
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_dltd__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_rb_dm__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_rb_exmd__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_rb_phmd__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_rb_stm__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_someip_domain_gateway__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_arapipcd__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_eincserver__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_esm__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_logserver__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_mdiag__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_evm__prp_class1_SWCL_flatcfg.json
        #${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_thermal__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_otaclient__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_flashadapter__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_pkgmanager__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_vpkgmanager__prp_class1_SWCL_flatcfg.json
        #${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_secmanager__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_variantserver__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_secmanager__prp_class1_SWCL_flatcfg.json
        #${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_variantserver__prp_class1_SWCL_flatcfg.json
	    ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_dltd__prp_class1_SWCL_flatcfg.json
        #${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_timesync__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_timesync__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_updateguard__prp_class1_SWCL_flatcfg.json
	${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_hwmonitor__prp_class1_SWCL_flatcfg.json
	${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_dvdiagservice__prp_class1_SWCL_flatcfg.json
    ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/log_proc_exe_asw__prp_class1_SWCL_flatcfg.json
    )

    message(STATUS "log_json_bin: ${log_json_bin}")
    set(flatcfg_log_lib flatcfg_log_lib)
    vrteb_generate_ecucfg(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/
        ECUCFG_LIB ${flatcfg_log_lib}
        ARXML ${arxml}
        #FC_NAME "log"
        HEADER_SCHEMA ${log_fbs_bin}
        BINARY_SCHEMA ${log_fbs_bin}
        BINARY_JSON_DATA ${log_json_bin}
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE
        #DISABLEFLATC
        DSL ${VRTE_SDK_ROOT}/studioartifacts/dsls/LOG_SWCL.ecucfgdsl
    )

    set(log_fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/dltd_flatcfg.fbs")
    set (log_json_bin
 	    ${CMAKE_CURRENT_BINARY_DIR}/flexiblesafety/dltd__FlexibleSafety_flatcfg.json
    )

    message(STATUS "log_json_bin: ${log_json_bin}")
    set(flatcfg_dltd_lib flatcfg_dltd_lib)
    vrteb_generate_ecucfg(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/
        ECUCFG_LIB ${flatcfg_dltd_lib}
        ARXML ${arxml}
        #FC_NAME "log"
        HEADER_SCHEMA ${log_fbs_bin}
        BINARY_SCHEMA ${log_fbs_bin}
        BINARY_JSON_DATA ${log_json_bin}
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE
        #DISABLEFLATC
        DSL ${VRTE_SDK_ROOT}/studioartifacts/dsls/LOG_MACHINE.ecucfgdsl
    )

    set(com_fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/com_flatcfg.fbs")
    set (com_json_bin
	    ${CMAKE_CURRENT_BINARY_DIR}/com__SWCL_1_flatcfg.json
    )

    message(STATUS "com_json_bin: ${com_json_bin}")
    set(flatcfg_com_lib flatcfg_com_lib)
    vrteb_generate_ecucfg(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/
        ECUCFG_LIB ${flatcfg_com_lib}
        ARXML ${arxml}
        #FC_NAME "com"
        # HEADER_SCHEMA ${dia_fbs_bin}
        BINARY_SCHEMA ${com_fbs_bin}
        BINARY_JSON_DATA ${com_json_bin}
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE
        #DISABLEFLATC
        DSL ${VRTE_SDK_ROOT}/templates/dsls/COM.ecucfgdsl
    )

    set(dia_fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/aradiagd_flatcfg.fbs")
    set (dia_json_bin
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/aradiagd__prp_class1_SWCL_flatcfg.json
    )

    message(STATUS "dia_json_bin: ${dia_json_bin}")
    set(flatcfg_dia_lib flatcfg_dia_lib)
    vrteb_generate_ecucfg(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/
        ECUCFG_LIB ${flatcfg_dia_lib}
        ARXML ${arxml}
        #FC_NAME "dia_daemon"
        #HEADER_SCHEMA ${dia_fbs_bin}
        BINARY_SCHEMA ${dia_fbs_bin}
        BINARY_JSON_DATA ${dia_json_bin}
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE
        #DISABLEFLATC
        DISABLEDEFAULTFLATCFLAGS
        DSL ${VRTE_SDK_ROOT}/studioartifacts/dsls/ARADIAGD.ecucfgdsl
    )

    set(rbdia_fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/libaradiag_flatcfg.fbs")
    set (rbdia_json_bin
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/libaradiag_rb_stm__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/libaradiag_proc_exe_mdiag__prp_class1_SWCL_flatcfg.json
    )

    message(STATUS "rbdia_json_bin: ${rbdia_json_bin}")
    set(flatcfg_rbdia_lib flatcfg_rbdia_lib)
    vrteb_generate_ecucfg(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/
        ECUCFG_LIB ${flatcfg_rbdia_lib}
        ARXML ${arxml}
        #FC_NAME "dia_rbdiag"
        #HEADER_SCHEMA ${rbdia_fbs_bin}
        BINARY_SCHEMA ${rbdia_fbs_bin}
        BINARY_JSON_DATA ${rbdia_json_bin}
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE
        #DISABLEFLATC
        DISABLEDEFAULTFLATCFLAGS
        DSL ${VRTE_SDK_ROOT}/studioartifacts/dsls/LIBARADIAG.ecucfgdsl
    )

    set(phm_fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/phm_flatcfg.fbs")
    set(phm_json_bin
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/phm__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/phm_rb_stm__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/phm__prp_class1_SWCL_flatcfg.json
        # ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/phm_proc_exe_eincserver__prp_class1_SWCL_flatcfg.json
        #${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/phm_proc_exe_esme_if__prp_class1_SWCL_flatcfg.json
        #${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/phm_proc_exe_evm__prp_class1_SWCL_flatcfg.json
        #${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/phm_proc_exe_hwmonitor__prp_class1_SWCL_flatcfg.json
    )

    message(STATUS "phm_json_bin: ${phm_json_bin}")
    set(flatcfg_phm_lib flatcfg_phm_lib)
    vrteb_generate_ecucfg(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}
        ECUCFG_LIB ${flatcfg_phm_lib}
        ARXML ${arxml}
        #FC_NAME "phm"
        HEADER_SCHEMA ${phm_fbs_bin}
        BINARY_SCHEMA ${phm_fbs_bin}
        BINARY_JSON_DATA ${phm_json_bin}
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE
        #DISABLEFLATC
        DSL ${VRTE_SDK_ROOT}/studioartifacts/dsls/PHM.ecucfgdsl
    )

    set(phmcore_fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/phmcore_flatcfg.fbs")
    set (phmcore_json_bin
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/phmcore__prp_class1_SWCL_flatcfg.json
    )

    message(STATUS "phmcore_json_bin: ${phmcore_json_bin}")
    set(flatcfg_phmcore_lib flatcfg_phmcore_lib)
    vrteb_generate_ecucfg(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}
        ECUCFG_LIB ${flatcfg_phmcore_lib}
        ARXML ${arxml}
        HEADER_SCHEMA ${phmcore_fbs_bin}
        BINARY_SCHEMA ${phmcore_fbs_bin}
        BINARY_JSON_DATA ${phmcore_json_bin}
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE
        #DISABLEFLATC
        DSL ${VRTE_SDK_ROOT}/studioartifacts/dsls/PHMCORE.ecucfgdsl
    )

    set(stm_fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/stm_flatcfg.fbs")
    set (stm_json_bin
	    ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/stm__prp_class1_SWCL_flatcfg.json
 	    ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/stm__prp_class1_SWCL_flatcfg.json
    )
    message(STATUS "stm_json_bin: ${stm_json_bin}")
    set(flatcfg_stm_lib flatcfg_stm_lib)
    vrteb_generate_ecucfg(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/
        ECUCFG_LIB ${flatcfg_stm_lib}
        ARXML ${arxml}
        #FC_NAME "stm"
        HEADER_SCHEMA ${stm_fbs_bin}
        BINARY_SCHEMA ${stm_fbs_bin}
        BINARY_JSON_DATA ${stm_json_bin}
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE
        #DISABLEFLATC
        #ECUCFGALL
        DSL ${VRTE_SDK_ROOT}/src/stm-project/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl
    )

    set(str_fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/str_flatcfg.fbs")
    set(str_json_bin
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_rb_dm__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_rb_stm__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_variantserver__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_logserver__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_otaclient__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_flashadapter__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_pkgmanager__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_vpkgmanager__prp_class1_SWCL_flatcfg.json
        #${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_secmanager__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_mdiag__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_secmanager__prp_class1_SWCL_flatcfg.json
        #${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_mdiag__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_updateguard__prp_class1_SWCL_flatcfg.json
        #${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_hwmonitor__prp_class1_SWCL_flatcfg.json
        ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/str_proc_exe_eincserver__prp_class1_SWCL_flatcfg.json
    )

    message(STATUS "str_json_bin: ${str_json_bin}")
    set(flatcfg_str_lib flatcfg_str_lib)
    vrteb_generate_ecucfg(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/
        ECUCFG_LIB ${flatcfg_str_lib}
        ARXML ${arxml}
        #FC_NAME "str"
        #HEADER_SCHEMA ${str_fbs_bin}
        BINARY_SCHEMA ${str_fbs_bin}
        BINARY_JSON_DATA ${str_json_bin}
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE
        #DISABLEFLATC
        DSL ${VRTE_SDK_ROOT}/share/studioartifacts/per-lib/dsls/STR.ecucfgdsl
    )

    set(crypto_fbs_bin "${CMAKE_CURRENT_BINARY_DIR}/crypto_flatcfg.fbs")
    set(crypto_json_bin
	    ${CMAKE_CURRENT_BINARY_DIR}/prp_class1_swcl/crypto__prp_class1_SWCL_flatcfg.json
    )
    message(STATUS "crypto_json_bin: ${crypto_json_bin}")
    set(flatcfg_crypto_lib flatcfg_crypto_lib)
    vrteb_generate_ecucfg(
        OUTDIR ${CMAKE_CURRENT_BINARY_DIR}/
        ECUCFG_LIB ${flatcfg_crypto_lib}
        ARXML ${arxml}
        #FC_NAME "crypto"
        HEADER_SCHEMA ${crypto_fbs_bin}
        BINARY_SCHEMA ${crypto_fbs_bin}
        BINARY_JSON_DATA ${crypto_json_bin}
        ECUCFG_COMMAND "flatbuffers"
        VERBOSE
        #DISABLEFLATC
        #ECUCFGALL
        DSL ${VRTE_SDK_ROOT}/studioartifacts/dsls/CRYPTO.ecucfgdsl
    )

else()
    message(SEND_ERROR "Missing VRTE SDK: ${VRTE_SDK_ROOT}/share/arxml_integration not available")
endif()

set(INSTALL_PATH ".")

message(STATUS ">>>> INSTALL_PATH:                     ${INSTALL_PATH}")

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
        DESTINATION ${INSTALL_PATH}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/
        FILES_MATCHING
        PATTERN "exm__prp_class1_SWCL_flatcfg.bin"
        PATTERN "exm__W33*.bin"
        PATTERN "log_rb_exmd__prp_class1_SWCL_flatcfg.bin")

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
        DESTINATION ${INSTALL_PATH}/opt/vrte/stm-project/etc/ecu-cfg/
        FILES_MATCHING
        PATTERN "libaradiag_rb_stm__prp_class1_SWCL_flatcfg.bin"
        PATTERN "log_rb_stm__prp_class1_SWCL_flatcfg.bin"
        PATTERN "phm_rb_stm__prp_class1_SWCL_flatcfg.bin"
        PATTERN "stm__prp_class1_SWCL_flatcfg.bin"
        PATTERN "str_rb_stm__prp_class1_SWCL_flatcfg.bin")

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
         DESTINATION ${INSTALL_PATH}/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/
         FILES_MATCHING
	 PATTERN "phmcore__prp_class1_SWCL_flatcfg.bin"
         PATTERN "phm__prp_class1_SWCL_flatcfg.bin")

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
        DESTINATION ${INSTALL_PATH}/opt/vrte/rb-com/etc/ecu-cfg/
        FILES_MATCHING
        PATTERN "com__SWCL_1_flatcfg.bin"
        PATTERN "log_someip_domain_gateway__prp_class1_SWCL_flatcfg.bin")

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
        DESTINATION ${INSTALL_PATH}/opt/vrte/rb-com/etc/ecu-cfg_arap/
        FILES_MATCHING
        PATTERN "log_arapipcd__prp_class1_SWCL_flatcfg.bin")

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/dsomeip/
        DESTINATION ${INSTALL_PATH}/opt/vrte/rb-com/etc/
        FILES_MATCHING PATTERN "FlexibleSafety*.json")

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION ${INSTALL_PATH}/opt/vrte/dev-aap-dlt/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_dltd__prp_class1_SWCL_flatcfg.bin"
       PATTERN "dltd__FlexibleSafety_flatcfg.bin"
       )

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION ${INSTALL_PATH}/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "aradiagd__prp_class1_SWCL_flatcfg.bin"
       PATTERN "str_rb_dm__prp_class1_SWCL_flatcfg.bin")

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION ${INSTALL_PATH}/opt/vrte/stm-project/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "stm__*.bin")

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION ${INSTALL_PATH}/opt/vrte/crypto_daemon/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "crypto__*.bin")

# Install variantServer generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/variantServer/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_variantserver__prp_class1_SWCL_flatcfg.bin"
       PATTERN "str_proc_exe_variantserver__prp_class1_SWCL_flatcfg.bin")

# Install logServer generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/logServer/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_logserver__prp_class1_SWCL_flatcfg.bin"
       PATTERN "str_proc_exe_logserver__prp_class1_SWCL_flatcfg.bin")

# Install timesync generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/timesync/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_timesync__prp_class1_SWCL_flatcfg.bin")

# Install app_monitor generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/app_monitor/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "str_proc_exe_updateguard__prp_class1_SWCL_flatcfg.bin"
       PATTERN "log_proc_exe_updateguard__prp_class1_SWCL_flatcfg.bin")

# Install hwmonitor generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/hwmonitor/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_hwmonitor__prp_class1_SWCL_flatcfg.bin"
       PATTERN "str_proc_exe_hwmonitor__prp_class1_SWCL_flatcfg.bin"
       # PATTERN "phm_proc_exe_hwmonitor__prp_class1_SWCL_flatcfg.bin")
       )

# Install dvServer generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/dvServer/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_dvdiagservice__prp_class1_SWCL_flatcfg.bin"
       PATTERN "str_proc_exe_dvdiagservice__prp_class1_SWCL_flatcfg.bin")

# Install eincserver generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/einc/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_eincserver__prp_class1_SWCL_flatcfg.bin"
       PATTERN "str_proc_exe_eincserver__prp_class1_SWCL_flatcfg.bin"
    #    PATTERN "phm_proc_exe_eincserver__prp_class1_SWCL_flatcfg.bin"
       )

# Install diag generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
DESTINATION ${INSTALL_PATH}/opt/app/diag/etc/ecu-cfg_mdiag/
FILES_MATCHING
PATTERN "log_proc_exe_mdiag__prp_class1_SWCL_flatcfg.bin"
PATTERN "str_proc_exe_mdiag__prp_class1_SWCL_flatcfg.bin"
PATTERN "libaradiag_proc_exe_mdiag__prp_class1_SWCL_flatcfg.bin")

# Install esm generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/ 
       DESTINATION ${INSTALL_PATH}/opt/app/esm/etc/ecu-cfg/
       FILES_MATCHING 
       PATTERN "log_proc_exe_esm__prp_class1_SWCL_flatcfg.bin")

# Install evm generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
DESTINATION ${INSTALL_PATH}/opt/app/diag/etc/ecu-cfg_evm/
FILES_MATCHING
PATTERN "log_proc_exe_evm__prp_class1_SWCL_flatcfg.bin")
#install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
#DESTINATION ${INSTALL_PATH}/opt/app/diag/etc/ecu-cfg_evm/
#FILES_MATCHING
#PATTERN "log_proc_exe_evm__prp_class1_SWCL_flatcfg.bin"
#PATTERN "phm_proc_exe_evm__prp_class1_SWCL_flatcfg.bin")

# Install security manager generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/secm/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_secmanager__prp_class1_SWCL_flatcfg.bin"
       PATTERN "str_proc_exe_secmanager__prp_class1_SWCL_flatcfg.bin")

# Install otaclient generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/otaclient/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_otaclient__prp_class1_SWCL_flatcfg.bin"
       PATTERN "str_proc_exe_otaclient__prp_class1_SWCL_flatcfg.bin")

# Install flashadapter generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/flashadapter/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_flashadapter__prp_class1_SWCL_flatcfg.bin"
       PATTERN "str_proc_exe_flashadapter__prp_class1_SWCL_flatcfg.bin")

# Install pkgmanager generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/pkgmanager/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_pkgmanager__prp_class1_SWCL_flatcfg.bin"
       PATTERN "str_proc_exe_pkgmanager__prp_class1_SWCL_flatcfg.bin")



# Install vpkgmanager generated files to the correct location
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/vpkgmanager/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_vpkgmanager__prp_class1_SWCL_flatcfg.bin"
       PATTERN "str_proc_exe_vpkgmanager__prp_class1_SWCL_flatcfg.bin")

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/flatc/
       DESTINATION /${INSTALL_PATH}/opt/app/asw/etc/ecu-cfg/
       FILES_MATCHING
       PATTERN "log_proc_exe_asw__prp_class1_SWCL_flatcfg.bin")
