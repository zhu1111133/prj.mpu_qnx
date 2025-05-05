### generate C++ src files from ARXML files
include(vrteb_fs_cli)

message(STATUS ">>>>>LCM_TESTER_TOOL_GEN_DIR =${LCM_TESTER_TOOL_GEN_DIR}")

set(ARXML_FILES 
    # ###################### #
    # Executable Specific    #
    # ###################### #
    # ###################### #
    # Component Specific     #
    # ###################### #
    ${LCM_TOOL_ARXML_DIR}/LcmTester.arxml
    # VM State
    ${LCM_TOOL_ARXML_DIR}/stm-aap-state-manager-triggerinout-required-port-vm-state.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout-vm-state.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout-vm-state_datatypes.arxml
    # HlAppFG and SysModeFG
    ${LCM_TOOL_ARXML_DIR}/stm-aap-state-manager-required-port-hlappfg_state.arxml
    ${STM_CORE_DIR}/arxml/stm-aap-state-manager-triggerinout-statesysmodefg.arxml
    ${STM_CORE_DIR}/arxml/stm-aap-state-manager-triggerinout-statehlappfg.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-datatypes.arxml
    # SysModeRequest
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-provided-port-triggerinout_sysmoderequest.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout_sysmoderequest.arxml
    # Customer Reset
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-porvide-port-triggerin_custom_reset_request.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerin_custom_reset_request.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerin_custom_reset_request_datatypes.arxml
    # ECU Mode
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-provided-port-triggerout_ecustatenotifier.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerout_ecustatenotifier.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerout_ecustatenotifier_datatypes.arxml
    #diag activety
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-porvide-port-triggerin_diag_active_request.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerin_diag_active_request.arxml
    #update request
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-required-port-update_request.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-provided-port-update_request.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-update_request.arxml

    ${LCM_TOOL_ARXML_DIR}/stm-aap-state-manager-triggerinout-required-port-power-state.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout-porvide-port-power-state.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerout-power-state.arxml

    ${LCM_TOOL_ARXML_DIR}/stm-aap-state-manager-required-port-triggerin_diag_reset_request.arxml
    ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerin_diag_reset_request.arxml

)

vrteb_generate_comapi(
    SERVICE
        ara.sm.triggerin_diag_reset_request
        ara.sm.triggerout_power_state
        ara.sm.sysmode_fg.triggerinout_statesysmodefg
        ara.sm.hlapp_fg.triggerinout_statehlappfg
        ara.sm.sysmode_request.triggerinout_sysmoderequest
        ara.sm.triggerin_custom_reset_request
        ara.sm.triggerin_diag_active_request
        ara.sm.triggerout_ecustatenotifier
        ara.sm.update_request.updaterequest
        ara.sm.triggerinout_vmstate
    MANUAL_DEP
        TRUE
    OUTDIR
        ${LCM_TESTER_TOOL_GEN_DIR}
    PROXY_LIB
        proxy_lib_name_lcm_tester
    SKELETON_LIB
        skeleton_lib_name_lcm_tester
    ARXML
        ${ARXML_FILES})
