vrteb_generate_comapi(
    SERVICE            ara.sm.triggerout_power_state
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerout-powerstate-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerinout-porvide-port-power-state.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerout-power-state.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

add_plugin(
    TARGET          rb-sm-plugin-if-powerstatenotifier
    TYPE            MODULE
    SOURCES         triggeroutpowerstateskeletonimpl.cpp
                    triggeroutpowerstateskeletonplugin.cpp
    LIBRARIES       triggerout-powerstate-comapi-skeleton

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${PLUGINS_STATIC_LINK_PROXY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
