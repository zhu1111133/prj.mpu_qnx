#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

#==============================================================================
# Generation of the ara::com plugin for the UpdateAllowed ServiceInterface
# defined in SWS StateManagement 23-11.
#==============================================================================

vrteb_generate_comapi(
    SERVICE            ara.sm.updateallowedservice
    FLATTEN_NAMESPACE  ON
    OUTDIR             ${CMAKE_BINARY_DIR}/_gen
    SKELETON_LIB       updateallowedservice-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-provided-port-update_allowed.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-update_allowed.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

add_plugin(
    TARGET          rb-sm-plugin-if-update-allowed
    TYPE            SHARED
    SOURCES         updateallowedinterfaceimpl.cpp
                    updateallowedinterfaceplugin.cpp
    LIBRARIES       updateallowedservice-comapi-skeleton

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
