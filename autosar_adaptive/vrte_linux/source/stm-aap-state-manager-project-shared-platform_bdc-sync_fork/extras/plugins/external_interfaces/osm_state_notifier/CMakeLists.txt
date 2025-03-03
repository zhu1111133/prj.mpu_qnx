#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Generate COM API skeleton
vrteb_generate_comapi(
    SERVICE            ara.sm.triggerout_osmstate
    FLATTEN_NAMESPACE  ON
    OUTDIR             ${CMAKE_BINARY_DIR}/_gen
    SKELETON_LIB       triggerout-osmstate-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerout_osmstate.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-provided-port-triggerout_osmstate.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

add_plugin(
    TARGET          rb-sm-plugin-if-osmstatenotifier
    TYPE            MODULE
    SOURCES         triggeroutosmstateskeletonimpl.cpp
                    triggeroutosmstateskeletonplugin.cpp
    LIBRARIES       triggerout-osmstate-comapi-skeleton

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
