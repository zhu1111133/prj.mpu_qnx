#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
# Include the CMakeModule for ara::com interface generator
# call the vrteb_fs_cli generator
vrteb_generate_comapi(
    SERVICE            ara.sm.hlapp_fg.triggerinout_statehlappfg
    MANUAL_DEP         TRUE
    OUTDIR             ${STM_GEN_DIR}
    SKELETON_LIB       triggerinout_statehlappfg-comapi-skeleton
    ARXML              ${STM_ARXML_DIR}/stm-aap-state-manager-provided-port-triggerinout_hlappfg.arxml
                       ${STM_ARXML_DIR}/stm-aap-state-manager-triggerinout-statehlappfg.arxml
                       ${COM_INTERFACE_PATH}/stm-aap-state-manager-datatypes.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

add_plugin(
    TARGET          rb-sm-plugin-if-fg-hlappfg
    TYPE            MODULE
    SOURCES         triggerinout_hlappfgplugin.cpp
    INCLUDE_DIRS    ${STM_GENERIC_DIR}/extras/plugins/ara_com/function_groups/triggerinout_hlappfg
                    ${STM_GENERIC_DIR}/extras/plugins/external_interfaces/function_groups/triggerinoutgeneric
    LIBRARIES       triggerinout_statehlappfg-comapi-skeleton

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${PLUGINS_STATIC_LINK_PROXY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)