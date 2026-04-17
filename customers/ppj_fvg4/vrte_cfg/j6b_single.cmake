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

message(STATUS "THIS IS FOR MPC4 PF VARIANT")
message(STATUS "-----------------------------------------------------------")
message(STATUS "-- find vrte_fs_processor_cli")
message(STATUS "-----------------------------------------------------------")

set(EXECUTION_TARGET_PREFIX "${RB_CFG_PATH}/j6b_single_machine")

message(STATUS "#########################################################################")
message(STATUS  "#    generate phm com cfg ")
message(STATUS "#########################################################################")
file(GLOB_RECURSE PHM_COM_ARXML
       "${VRTE_SDK_ROOT}/share/arxml/phm-recoverylib-recoveryaction-service-interface.arxml"
       "${VRTE_SDK_ROOT}/share/arxml/phm-recoverylib-recoveryaction-service-interface-deployment.arxml"
       )

# ---------------------------------------------------------------------------------------
# Project include/exclude arxmls from standard VRTE delivery
# ---------------------------------------------------------------------------------------

IF(EXISTS "${VRTE_SDK_ROOT}/share")
    file(GLOB_RECURSE PRP_ARXML
        "${VRTE_SDK_ROOT}/share/arxml_integration/com-communication-manager/*.arxml"
        "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/*.arxml"
        # "${VRTE_SDK_ROOT}/share/arxml_integration/ExecutionManifest/*.arxml"
        # "${VRTE_SDK_ROOT}/share/arxml_integration/MachineManifest/*.arxml"        
        "${VRTE_SDK_ROOT}/share/arxml_integration/Persistency/*.arxml"
        "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/*.arxml"
        # "${VRTE_SDK_ROOT}/share/arxml_integration/sec-aap-crypto/*.arxml"
        "${VRTE_SDK_ROOT}/share/arxml_integration/ServiceInstanceManifest/*.arxml"
        # "${VRTE_SDK_ROOT}/share/arxml_integration/someip/*.arxml"
        "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/*.arxml"        
        )

    # com-communication-manager
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/com-communication-manager/com-communication-manager-secoc_deployment.arxml")
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/com-communication-manager/com-communication-manager-secoc_someip_domain_gateway_instance_mappings.arxml")
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/com-communication-manager/com-communication-manager-verification_status_interfaces.arxml")

    # dia-aap-diagnostic-manager
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/DEXT_dia-diagnostic-manager_EcuReset_snippet.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/DEXT_DiagnosticDescription.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-dia_vrteplugin_dcm.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-dia_vrteplugin_dem.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-dia_vrteplugin_rbdiag_eventmanagement.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-dia_vrteplugin_rbdiag_udsservices.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb_diag.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb_diag-composition.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb_diag-interfaces.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb_diag-interfaces-deployment.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb_diag-LogAndTraceExtract.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb_dm-executable.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb-dm_dcm.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb-dm-LogAndTraceExtract.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/stm_diag_DEXT.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/stm_diag_monitor_port_config.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/dia-aap-diagnostic-manager/stm-aap-state-manager-component-ecuresetrequest.arxml")

    # ExecutionManifest
    # Not included from VRTE delivery

    # MachineManifest
    # Not included from VRTE delivery

    # Persistency
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/Persistency/rb_stm_Persistency_AppDesign.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/Persistency/rb_stm_Persistency_Deployment.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/Persistency/rb-dm_PersistencyDeployment.arxml")

    # saf-aap-platform-health-management
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/static_arxmls/phm-phmlib-log-context.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/static_arxmls/phm-rb_phmd-executable.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/static_arxmls/phm-rb_phmd-log-context.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/static_arxmls/phm-recoverylib-log-context.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/static_arxmls/phm-recoverylib-recoveryaction-service-interface.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/static_arxmls/phm-recoverylib-recoveryaction-service-interface-deployment.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/exm_superviced_entity.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/PhmContributionToMachineMapping.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/PhmRecoveryNotificationMapping.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/PlatformHealthManagementContribution_demoApps.arxml")
    #list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/saf-aap-platform-health-management/stm_aap_state_manager_supervised_entity_main.arxml")

    # sec-aap-crypto
    # Not included from VRTE delivery

    # ServiceInstanceManifest
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/ServiceInstanceManifest/TransformationProps_SecCrypto.arxml")

    # someip
    # Not included from VRTE delivery

    # stm-app-state-manager
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/explicit_ipc/Agent_01_Skel_IPC_Instance.arxml")
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/explicit_ipc/com_grants.arxml") => override
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/explicit_ipc/Controller_Skel_IPC_Instance.arxml") => override
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/explicit_ipc/project_IPC_Deployment.arxml") => override
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/explicit_ipc/TriggerOutAgent_01_Skel_IPC_Instance.arxml")
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/explicit_ipc/TriggerOutController_Skel_IPC_Instance.arxml") => Reuse
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/explicit_ipc/UpdateAllowed_IPC_Instance.arxml") => override
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/explicit_ipc/UpdateRequest_Client_IPC_Instance.arxml") => override
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/explicit_ipc/UpdateRequest_Skel_IPC_Instance.arxml") => override
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-datatypes.arxml") => Reuse
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-provided-port-triggerout_statemachine.arxml") => override
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-provided-port-update_allowed.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-provided-port-update_request.arxml")
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-required-port-sms.arxml") => override
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-sms.arxml") => Reuse
    # list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-triggerout-statemachine.arxml") => Reuse
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-update_allowed.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-update_request.arxml")
    list(REMOVE_ITEM PRP_ARXML "${VRTE_SDK_ROOT}/share/arxml_integration/stm-app-state-manager/stm-aap-state-manager-update_request_datatypes.arxml")

    # ---------------------------------------------------------------------------------------
    # Project override arxmls from standard VRTE delivery
    # ---------------------------------------------------------------------------------------

    # com-communication-manager

    # dia-aap-diagnostic-manager
    file(GLOB_RECURSE DIAG_BASE
        "${EXECUTION_TARGET_PREFIX}/dia-aap-diagnostic-manager/DEXT_dia-diagnostic-manager_EcuReset_snippet.arxml"
        "${EXECUTION_TARGET_PREFIX}/dia-aap-diagnostic-manager/DEXT_DiagnosticDescription.arxml"
        "${EXECUTION_TARGET_PREFIX}/dia-aap-diagnostic-manager/dia-diagnostic-manager-rb_diag-interfaces.arxml"
        "${EXECUTION_TARGET_PREFIX}/dia-aap-diagnostic-manager/stm_diag_DEXT.arxml"
        "${EXECUTION_TARGET_PREFIX}/dia-aap-diagnostic-manager/stm_diag_monitor_port_config.arxml"
        "${EXECUTION_TARGET_PREFIX}/dia-aap-diagnostic-manager/stm-aap-state-manager-component-ecuresetrequest.arxml"
    )

    # ExecutionManifest
    file(GLOB_RECURSE EXM_BASE "${EXECUTION_TARGET_PREFIX}/ExecutionManifest/*.arxml")

    # MachineManifest
    file(GLOB_RECURSE M_BASE  
        "${EXECUTION_TARGET_PREFIX}/MachineManifest/*.arxml"
        "${EXECUTION_TARGET_PREFIX}/MachineStates.arxml"
        "${EXECUTION_TARGET_PREFIX}/prpClass1_SWCluster.arxml"
    )

    # Persistency

    # saf-aap-platform-health-management

    # sec-aap-crypto

    # ServiceInstanceManifest

    # stm-app-state-manager
    file(GLOB_RECURSE STM_BASE
        "${EXECUTION_TARGET_PREFIX}/stm-app-state-manager/explicit_ipc/com_grants.arxml"
        "${EXECUTION_TARGET_PREFIX}/stm-app-state-manager/explicit_ipc/Controller_Skel_IPC_Instance.arxml"
        "${EXECUTION_TARGET_PREFIX}/stm-app-state-manager/explicit_ipc/project_IPC_Deployment.arxml"
        "${EXECUTION_TARGET_PREFIX}/stm-app-state-manager/explicit_ipc/UpdateAllowed_IPC_Instance.arxml"
        "${EXECUTION_TARGET_PREFIX}/stm-app-state-manager/explicit_ipc/UpdateRequest_Client_IPC_Instance.arxml"
        "${EXECUTION_TARGET_PREFIX}/stm-app-state-manager/explicit_ipc/UpdateRequest_Skel_IPC_Instance.arxml"
        "${EXECUTION_TARGET_PREFIX}/stm-app-state-manager/stm-aap-state-manager-provided-port-triggerout_statemachine.arxml"
        "${EXECUTION_TARGET_PREFIX}/stm-app-state-manager/stm-aap-state-manager-required-port-sms.arxml"
    )

    # ---------------------------------------------------------------------------------------
    # Project specific APPs arxmls
    # ---------------------------------------------------------------------------------------
    file(GLOB_RECURSE DIAG_APP "${EXECUTION_TARGET_PREFIX}/executable/diag_app/*.arxml")
    file(GLOB_RECURSE ARACOM_GW "${EXECUTION_TARGET_PREFIX}/executable/aracom_gw/Components/*.arxml")
    file(GLOB_RECURSE OTA_CLIENT "${EXECUTION_TARGET_PREFIX}/executable/ota_app/ota_client/*.arxml")
    file(GLOB_RECURSE PKG_MANAGER "${EXECUTION_TARGET_PREFIX}/executable/ota_app/pkg_manager/*.arxml")
    file(GLOB_RECURSE VPKG_MANAGER "${EXECUTION_TARGET_PREFIX}/executable/ota_app/vpkg_manager/*.arxml")
    file(GLOB_RECURSE STM_APP "${EXECUTION_TARGET_PREFIX}/executable/stm_app/*.arxml")
    file(GLOB_RECURSE PERSISTENCY_MANAGER "${EXECUTION_TARGET_PREFIX}/executable/persistency_manager/arxml/*.arxml")

    # ---------------------------------------------------------------------------------------
    # Final ARXML set
    # ---------------------------------------------------------------------------------------
    set (APPS_ARXML 
        ${DIAG_BASE} ${M_BASE} ${EXM_BASE} ${STM_BASE}
        ${DIAG_APP} ${ARACOM_GW} ${OTA_CLIENT} ${PKG_MANAGER} ${VPKG_MANAGER} ${PERSISTENCY_MANAGER} ${STM_APP}
    )


    message("CMAKE_CXX_COMPILER_TARGET ${CMAKE_CXX_COMPILER_TARGET}")
    message(STATUS ">>>> VRTE_SDK_ROOT: ${VRTE_SDK_ROOT}")
    

    set(arxml ${APPS_ARXML} ${PRP_ARXML})

    message("The total arxml:::: ${arxml}")
    file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/arxml_m2m)
    file(COPY ${arxml} DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/arxml_m2m)

    message( "Execution Model2Model transformation" )

    message( "******************VRTE_FS file path ${VRTE_FS_PROCESSOR_CLI_EXE} ")

    execute_process(COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} -v -b ${CMAKE_CURRENT_BINARY_DIR}/arxml_m2m -fp "**.arxml" -ic "TPS_MANI_CONSTR_10062" modelupdate -j ${VRTE_SDK_ROOT}/share/arxml/src/generator/dia/CommunicationDeployment.java -o ${CMAKE_CURRENT_BINARY_DIR}/generator/dia)
    execute_process(COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} -v -b ${VRTE_SDK_ROOT}/share/arxml_integration -fp "**.arxml" -ic "TPS_MANI_CONSTR_10062" modelupdate -j ${VRTE_SDK_ROOT}/share/arxml/src/generator/phm/CommunicationDeployment.java -o ${CMAKE_CURRENT_BINARY_DIR}/generator/phm)

    file(GLOB_RECURSE M2M_ARXML
        "${CMAKE_CURRENT_BINARY_DIR}/generator/dia/*.arxml"
        "${CMAKE_CURRENT_BINARY_DIR}/generator/phm/*.arxml"
    )

    message("The m2m arxmls:::: ${M2M_ARXML} ")

    set(complete_arxml ${arxml} ${M2M_ARXML} )


    file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/arxml)
    file(COPY ${complete_arxml} DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/arxml)
    
    # To generate flatcfg bin for prp
    execute_process(COMMAND ${VRTE_FS_PROCESSOR_CLI_EXE} -v -b ${CMAKE_CURRENT_BINARY_DIR}/arxml -fp "**.arxml" -ic "TPS_MANI_CONSTR_10062" flatc -bin -dsls ${VRTE_SDK_ROOT}/studioartifacts/dsls -o ${CMAKE_CURRENT_BINARY_DIR}/flatcfg COMMAND_ERROR_IS_FATAL ANY)

  
    set(ARXML_PATH_FOR_PRP "${CMAKE_CURRENT_BINARY_DIR}")
    message(STATUS ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> Project Root is ${PROJ_ROOT}")


    set(SWCL2_NAME "prp_class1_SWCL")
    string(TOLOWER ${SWCL2_NAME} SWCL2_LOWER)
    set(FLATCFG_DIR "${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${SWCL2_LOWER}")

    set(flatcfg_lib_name flatcfg_lib)
    set(VRTEB_FLATC_BIN_COMPATIBILITY_MODE FALSE)


    ################################################################ PRP ##################################################
    # EXM
    set(EXM_CFG_FILE_PRP "${FLATCFG_DIR}/exm__${SWCL2_NAME}_flatcfg.bin")
    set(LOG_EXMD_CFG_FILE_PRP "${FLATCFG_DIR}/log_rb_exmd__${SWCL2_NAME}_flatcfg.bin")
    set(PHM_EXMD_CFG_FILE_PRP "${FLATCFG_DIR}/phm_rb_exmd__${SWCL2_NAME}_flatcfg.bin")
    set(UCMSIPC_CFG_FILE_PRP "${FLATCFG_DIR}/ucmsipc__${SWCL2_NAME}_flatcfg.bin")

    # DIA
    set(ARADIAGD_CFG_FILE_PRP "${FLATCFG_DIR}/aradiagd__${SWCL2_NAME}_flatcfg.bin")
    set(LOG_DM_CFG_FILE_PRP "${FLATCFG_DIR}/log_rb_dm__${SWCL2_NAME}_flatcfg.bin")
    set(STR_DM_CFG_FILE_PRP "${FLATCFG_DIR}/str_rb_dm__${SWCL2_NAME}_flatcfg.bin")
    set(COMCLIENT_DM_CFG_FILE_PRP "${FLATCFG_DIR}/comclient_rb_dm__${SWCL2_NAME}_flatcfg.bin")

    # STM
    set(STM_CFG_FILE_PRP "${FLATCFG_DIR}/stm__${SWCL2_NAME}_flatcfg.bin")
    set(LOG_STM_CFG_FILE_PRP "${FLATCFG_DIR}/log_rb_stm__${SWCL2_NAME}_flatcfg.bin")
    set(PHM_STM_CFG_FILE_PRP "${FLATCFG_DIR}/phm_rb_stm__${SWCL2_NAME}_flatcfg.bin")
    set(STR_STM_CFG_FILE_PRP "${FLATCFG_DIR}/str_rb_stm__${SWCL2_NAME}_flatcfg.bin")
    set(LIBARADIAG_STM_CFG_FILE_PRP "${FLATCFG_DIR}/libaradiag_rb_stm__${SWCL2_NAME}_flatcfg.bin")
    set(COMCLIENT_STM_CFG_FILE_PRP "${FLATCFG_DIR}/comclient_rb_stm__${SWCL2_NAME}_flatcfg.bin")

    # LOG
    set(DLT_CFG_FILE_PRP "${FLATCFG_DIR}/log_dltd__${SWCL2_NAME}_flatcfg.bin")
    set(DLTD_FLEXSAFETY_CFG_FILE "${ARXML_PATH_FOR_PRP}/flatcfg/flexiblesafety/dltd__FlexibleSafety_flatcfg.bin")

    # IDSM
    set(IDSM_CFG_FILE_PRP "${FLATCFG_DIR}/idsm__${SWCL2_NAME}_flatcfg.bin")
    set(STR_IDSM_CFG_FILE_PRP "${FLATCFG_DIR}/str_idsm_daemon__${SWCL2_NAME}_flatcfg.bin")

    # COM
    set(COM_CFG_FILE_PRP "${ARXML_PATH_FOR_PRP}/flatcfg/com__SWCL_1_flatcfg.bin")
    set(LOG_SOMEIP_CFG_FILE_PRP "${FLATCFG_DIR}/log_someip_domain_gateway__${SWCL2_NAME}_flatcfg.bin")
    set(COMCLIENT_SOMEIP_CFG_FILE_PRP "${FLATCFG_DIR}/comclient_someip_domain_gateway__${SWCL2_NAME}_flatcfg.bin")
    set(SOMEIP_SOMEIP_CFG_FILE_PRP "${FLATCFG_DIR}/someip__prp_class1_SWCL_flatcfg.bin")

    # SAF
    set(PHM_CFG_FILE_PRP "${FLATCFG_DIR}/phm__${SWCL2_NAME}_flatcfg.bin")
    set(LOG_PHMD_CFG_FILE_PRP "${FLATCFG_DIR}/log_rb_phmd__${SWCL2_NAME}_flatcfg.bin")
    set(PHMCORE_CFG_FILE_PRP "${FLATCFG_DIR}/phmcore__${SWCL2_NAME}_flatcfg.bin")

    # CRYPTO
    set(CRYPTO_CFG_FILE_PRP "${FLATCFG_DIR}/crypto__${SWCL2_NAME}_flatcfg.bin")

    # UCMS
    set(UCMS_CFG_FILE_PRP "${FLATCFG_DIR}/ucms__${SWCL2_NAME}_flatcfg.bin")
    set(LOG_UCM_PKG_CFG_FILE_PRP "${FLATCFG_DIR}/log_ucm_pkgmanager__${SWCL2_NAME}_flatcfg.bin")
    set(COMCLIENT_UCM_PKG_CFG_FILE_PRP "${FLATCFG_DIR}/comclient_ucm_pkgmanager__${SWCL2_NAME}_flatcfg.bin")

    # UCMM
    set(LOG_UCM_VPKG_CFG_FILE_PRP "${FLATCFG_DIR}/log_ucm_vpkgmanager__${SWCL2_NAME}_flatcfg.bin")
    set(COMCLIENT_UCM_VPKG_CFG_FILE_PRP "${FLATCFG_DIR}/comclient_ucm_vpkgmanager__${SWCL2_NAME}_flatcfg.bin")
    set(STR_UCM_VPKG_CFG_FILE_PRP "${FLATCFG_DIR}/str_ucm_vpkgmanager__${SWCL2_NAME}_flatcfg.bin")

    # NM
    set(NM_CFG_FILE "${ARXML_PATH_FOR_PRP}/flatcfg/flexiblesafety/nm__FlexibleSafety_flatcfg.bin")
    set(COMCLIENT_NM_CFG_FILE_PRP "${FLATCFG_DIR}/comclient_rb_nm__${SWCL2_NAME}_flatcfg.bin")
    set(LOG_NM_CFG_FILE_PRP "${FLATCFG_DIR}/log_rb_nm__${SWCL2_NAME}_flatcfg.bin")

    ################################################################ PRP ##################################################


    # ================================
    # EXM
    # ================================
    install(FILES
        ${EXM_CFG_FILE_PRP}
        ${LOG_EXMD_CFG_FILE_PRP}
        ${PHM_EXMD_CFG_FILE_PRP}
        ${UCMSIPC_CFG_FILE_PRP}
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # DIA
    # ================================
    install(FILES
        ${ARADIAGD_CFG_FILE_PRP}
        ${LOG_DM_CFG_FILE_PRP}
        ${STR_DM_CFG_FILE_PRP}
        ${COMCLIENT_DM_CFG_FILE_PRP}
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # STM
    # ================================
    install(FILES
        ${STM_CFG_FILE_PRP}
        ${LOG_STM_CFG_FILE_PRP}
        ${PHM_STM_CFG_FILE_PRP}
        ${STR_STM_CFG_FILE_PRP}
        ${LIBARADIAG_STM_CFG_FILE_PRP}
        ${COMCLIENT_STM_CFG_FILE_PRP}
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/vrte/stm-project/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # LOG (DLT)
    # ================================
    install(FILES
        ${DLTD_FLEXSAFETY_CFG_FILE}
        ${DLT_CFG_FILE_PRP}
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/vrte/dev-aap-dlt/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # IDSM
    # ================================
    install(FILES
        ${IDSM_CFG_FILE_PRP}
        ${STR_IDSM_CFG_FILE_PRP}
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/vrte/idsm/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # COM (including SOMEIP)
    # ================================
    install(FILES
        ${COM_CFG_FILE_PRP}
        ${LOG_SOMEIP_CFG_FILE_PRP}
        ${COMCLIENT_SOMEIP_CFG_FILE_PRP}
        ${SOMEIP_SOMEIP_CFG_FILE_PRP} # need to set project related when someip is configured 
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/vrte/rb-com/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # SAF
    # ================================
    install(FILES
        ${PHM_CFG_FILE_PRP}
        ${LOG_PHMD_CFG_FILE_PRP}
        ${PHMCORE_CFG_FILE_PRP}
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # CRYPTO
    # ================================
    install(FILES
        ${CRYPTO_CFG_FILE_PRP}
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/vrte/crypto_daemon/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # UCMS
    # ================================
    install(FILES
        ${UCMS_CFG_FILE_PRP}
        ${LOG_UCM_PKG_CFG_FILE_PRP}
        ${COMCLIENT_UCM_PKG_CFG_FILE_PRP}
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/vrte/ucm-pkgmanager/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # UCMM
    # ================================
    install(FILES
        ${LOG_UCM_VPKG_CFG_FILE_PRP}
        ${COMCLIENT_UCM_VPKG_CFG_FILE_PRP}
        ${STR_UCM_VPKG_CFG_FILE_PRP}
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/vrte/ucm-vpkgmanager/etc/ecu-cfg"
        OPTIONAL
    )
    # ================================
    # persistency_manager
    # ================================
    install(FILES
       ${FLATCFG_DIR}/str_proc_exe_persistency_manager__prp_class1_SWCL_flatcfg.bin
       DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/persistency_manager/etc/ecu-cfg"
       OPTIONAL
    )
    # ================================
    # NM
    # ================================
    install(FILES
        ${NM_CFG_FILE}
        ${COMCLIENT_NM_CFG_FILE_PRP}
        ${LOG_NM_CFG_FILE_PRP}
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/vrte/nm-network-manager/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # aracom-gateway
    # ================================
    install(FILES
        ${FLATCFG_DIR}/comclient_proc_exe_aracom_gateway__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/aracom_gateway/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # diag_app
    # ================================
    install(FILES
        ${FLATCFG_DIR}/libaradiag_proc_exe_diag_app__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/diag_app/etc/ecu-cfg"
        OPTIONAL
    )

    install(FILES
        ${FLATCFG_DIR}/comclient_proc_exe_diag_app__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/diag_app/etc/ecu-cfg"
        OPTIONAL
    )

    install(FILES
        ${FLATCFG_DIR}/log_proc_exe_diag_app__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/diag_app/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # otaclient
    # ================================
    install(FILES
        ${FLATCFG_DIR}/libaradiag_proc_exe_otaclient__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/ota_app/ota_client/etc/ecu-cfg"
        OPTIONAL
    )

    install(FILES
        ${FLATCFG_DIR}/comclient_proc_exe_otaclient__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/ota_app/ota_client/etc/ecu-cfg"
        OPTIONAL
    )

    install(FILES
        ${FLATCFG_DIR}/log_proc_exe_otaclient__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/ota_app/ota_client/etc/ecu-cfg"
        OPTIONAL
    )

    install(FILES
        ${FLATCFG_DIR}/str_proc_exe_otaclient__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/ota_app/ota_client/etc/ecu-cfg"
        OPTIONAL
    )
	
    # ================================
    # pkgmanager
    # ================================
    install(FILES
        ${FLATCFG_DIR}/log_proc_exe_pkgmanager__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/ota_app/pkg_manager/etc/ecu-cfg"
        OPTIONAL
    )

    install(FILES
        ${FLATCFG_DIR}/str_proc_exe_pkgmanager__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/ota_app/pkg_manager/etc/ecu-cfg"
        OPTIONAL
    )

    # ================================
    # vpkgmanager
    # ================================
    install(FILES
        ${FLATCFG_DIR}/log_proc_exe_vpkgmanager__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/ota_app/vpkg_manager/etc/ecu-cfg"
        OPTIONAL
    )

    install(FILES
        ${FLATCFG_DIR}/str_proc_exe_vpkgmanager__prp_class1_SWCL_flatcfg.bin
        DESTINATION "${CMAKE_INSTALL_PREFIX}/opt/app/ota_app/vpkg_manager/etc/ecu-cfg"
        OPTIONAL
    )

else()
    message(SEND_ERROR "Missing VRTE SDK: ${VRTE_SDK_ROOT}/share/arxml_integration not available")
endif()
