vrteb_generate_comapi(
    SERVICE            ara.sm.triggerout_osmstate
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerout-osmstate-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerout_osmstate.arxml
                       ${STM_ARXML_DIR}/stm-aap-state-manager-provided-port-triggerout_osmstate.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

add_plugin(
    TARGET          rb-sm-plugin-if-osmstatenotifier
    TYPE            MODULE
    SOURCES         triggeroutosmstateskeletonimpl.cpp
                    triggeroutosmstateskeletonplugin.cpp
    LIBRARIES       triggerout-osmstate-comapi-skeleton

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${PLUGINS_STATIC_LINK_PROXY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
