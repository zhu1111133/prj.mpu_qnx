#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# call the vrteb_fs_cli generator
vrteb_generate_comapi(
    SERVICE            bosch.vrte.sm.triggerin_generic
    FLATTEN_NAMESPACE  ON
    MANUAL_DEP         TRUE
    OUTDIR             ${CMAKE_BINARY_DIR}/_gen
    SKELETON_LIB       triggerin_generic_skeleton
    ARXML              ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerin_generic.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-provided-port-triggerin_generic.arxml
    FTL_PATH           ${COM_FTL_DIR}
    TOOL_OPTIONS       -d
)

add_plugin(
    TARGET          rb-sm-plugin-if-triggerin-generic
    TYPE            MODULE
    SOURCES         triggerinternalstatesimpl.cpp
                    triggerinternalstatesplugin.cpp
    LIBRARIES       triggerin_generic_skeleton

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
