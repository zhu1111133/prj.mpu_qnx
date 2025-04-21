vrteb_generate_comapi(
    SERVICE            ara.sm.triggerin_diag_reset_request
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerin_diag_reset_request-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${COM_INTERFACE_PATH}/stm-aap-state-manager-porvide-port-triggerin_diag_reset_request.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-triggerin_diag_reset_request.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

add_plugin(
    TARGET          rb-sm-plugin-if-diag-reset-request
    TYPE            MODULE
    SOURCES        diag_reset_request_impl.cpp
                   diag_reset_request_plugin.cpp
    LIBRARIES      triggerin_diag_reset_request-comapi-skeleton
    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${PLUGINS_STATIC_LINK_PROXY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
