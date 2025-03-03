#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Generate COM API proxy
vrteb_generate_comapi(
    SERVICE            ara.nm.networkstate
    FLATTEN_NAMESPACE  ON
    OUTDIR             ${CMAKE_BINARY_DIR}/_gen
    PROXY_LIB          comapi_networkstate_proxy
    MANUAL_DEP         TRUE
    ARXML              ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-required-port-network_state.arxml
                       ${NM_NETWORK_MANAGER_ARXML_DIR}/nm-aap-network-manager-network_state.arxml
    FTL_PATH           ${COM_FTL_DIR}
    TOOL_OPTIONS       -d
)

add_plugin(
    TARGET          rb-sm-plugin-if-network-state
    TYPE            MODULE
    SOURCES         network_state_impl.cpp
                    network_state_plugin.cpp
    LIBRARIES       comapi_networkstate_proxy

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
