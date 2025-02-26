#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

#==============================================================================
# Generation of the ara::com plugin for the UpdateRequest ServiceInterface
# defined in SWS StateManagement 20-11.
#==============================================================================
vrteb_generate_comapi(
    SERVICE            ara.sm.update_request.updaterequest
    FLATTEN_NAMESPACE  ON
    OUTDIR             ${CMAKE_BINARY_DIR}/_gen
    SKELETON_LIB       updaterequest-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-provided-port-update_request.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-update_request_datatypes.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-update_request.arxml
    FTL_PATH           ${COM_FTL_DIR}
    TOOL_OPTIONS       -d
)

add_plugin(
    TARGET          rb-sm-plugin-if-update-request
    TYPE            SHARED
    SOURCES         updaterequestinterfaceimpl.cpp
                    updaterequestinterfaceplugin.cpp
                    updatepersistency.cpp
    LIBRARIES       updaterequest-comapi-skeleton

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
