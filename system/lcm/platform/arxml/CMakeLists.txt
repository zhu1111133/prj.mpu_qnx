vrteb_generate_comapi(
    SERVICE
        com.bosch.wave3.einc.eincinterface
    MANUAL_DEP
        TRUE
    OUTDIR
        ${STM_GEN_DIR}
    PROXY_LIB
        svi_einc_handler_proxy_lib
    ARXML
        ${STM_ARXML_DIR}/stm-aap-state-manager-einc-handler.arxml
        ${COM_INTERFACE_PATH}/einc_interface.arxml)

vrteb_generate_comapi(
    SERVICE            ara.sm.triggerin_diag_active_request
    MANUAL_DEP         TRUE
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerinout_diag_avtive_request-comapi-skeleton
    ARXML              ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerin_diag_active_request.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-porvide-port-triggerin_diag_active_request.arxml
)

vrteb_generate_comapi(
    SERVICE            ara.sm.triggerin_parameter_update_result
    FLATTEN_NAMESPACE  ON
    MANUAL_DEP         TRUE
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerin_parameter_update_result-comapi-skeleton
    ARXML              ${STM_ARXML_DIR}/stm-aap-state-manager-triggerin_parameter_update_result.arxml
                       ${STM_ARXML_DIR}/stm-aap-state-manager-provided-port-parameter_update_result.arxml
)

vrteb_generate_comapi(
    SERVICE            ara.sm.triggerinout_vmstate
    MANUAL_DEP         TRUE
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerinoutvmstate-comapi-skeleton
    ARXML              ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout-porvide-port-vm-state.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout-vm-state.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout-vm-state_datatypes.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

vrteb_generate_comapi(
    SERVICE            ara.sm.triggerout_appmstate
    MANUAL_DEP         TRUE
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggeroutappmstate-comapi-skeleton
    ARXML              ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout-porvide-port-appm-state.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerout-appm-state.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerout-appm-state_datatypes.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

vrteb_generate_comapi(
    SERVICE            ara.sm.triggerout_ecustatenotifier
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerout_ecustatenotifier-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML             ${COM_INTERFACE_PATH}/stm-aap-state-manager-provided-port-triggerout_ecustatenotifier.arxml
                      ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerout_ecustatenotifier.arxml
                      ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerout_ecustatenotifier_datatypes.arxml
                      ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout_sysmoderequest.arxml
                      ${COM_INTERFACE_PATH}/stm-aap-state-manager-datatypes.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

vrteb_generate_comapi(
    SERVICE            ara.sm.sysmode_request.triggerinout_sysmoderequest
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerinout_sysmoderequest-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${COM_INTERFACE_PATH}/stm-aap-state-manager-provided-port-triggerinout_sysmoderequest.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout_sysmoderequest.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

# vrteb_generate_comapi(
#     SERVICE            rb.diag.svi_soceventdata
#     OUTDIR             ${STM_GEN_DIR}
#     PROXY_LIB          triggerinout_diag_event-proxy
#     MANUAL_DEP         TRUE
#     ARXML              ${COM_INTERFACE_PATH}/Svi_EvM_Event.arxml
#                        ${RB_CFG_PATH}/j6b_single_machine/specific_interfaces/evm_types.arxml
#                        ${COM_INTERFACE_PATH}/stm-aap-state-manager-required-port-triggerinout_svi_soceventdata.arxml

#     FTL_PATH           ${COM_FTL_DIR}
# )

vrteb_generate_comapi(
    SERVICE            ara.sm.fastsleep_request.triggerinout_fastsleeprequest
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerinout_fastsleeprequest-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${COM_INTERFACE_PATH}/stm-aap-state-manager-provided-port-triggerinout_fastsleeprequest.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout_fastsleeprequest.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

vrteb_generate_comapi(
    SERVICE            ara.sm.triggerin_custom_reset_request
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerinout_customresetrequest-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${COM_INTERFACE_PATH}/stm-aap-state-manager-porvide-port-triggerin_custom_reset_request.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerin_custom_reset_request.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerin_custom_reset_request_datatypes.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

vrteb_generate_comapi(
    SERVICE            ara.sm.triggerout_power_state
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerout_powerstate-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout-porvide-port-power-state.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerout-power-state.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

add_library(com_api STATIC
    $<TARGET_OBJECTS:triggerinout_diag_avtive_request-comapi-skeleton>
    $<TARGET_OBJECTS:triggerinout_customresetrequest-comapi-skeleton>
    $<TARGET_OBJECTS:triggerout_ecustatenotifier-comapi-skeleton>
    $<TARGET_OBJECTS:triggerinoutvmstate-comapi-skeleton>
    $<TARGET_OBJECTS:triggerinout_sysmoderequest-comapi-skeleton>
    #$<TARGET_OBJECTS:triggerinout_diag_event-proxy>
    $<TARGET_OBJECTS:triggerinout_fastsleeprequest-comapi-skeleton>
    $<TARGET_OBJECTS:triggeroutappmstate-comapi-skeleton>
    $<TARGET_OBJECTS:triggerin_parameter_update_result-comapi-skeleton>
    $<TARGET_OBJECTS:triggerout_powerstate-comapi-skeleton>)

add_library(STM::COM_API ALIAS com_api)
