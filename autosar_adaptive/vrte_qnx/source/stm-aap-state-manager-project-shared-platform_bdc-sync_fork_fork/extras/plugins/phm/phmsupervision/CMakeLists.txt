#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# generate the phm headers
vrteb_generate_phm(
    OUTDIR             ${CMAKE_CURRENT_BINARY_DIR}/_gen
    PHM_LIB            phm_headers_lib
    ARXML              ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-supervised-entity-fgm.arxml
    VERBOSE            ON
    OTHER_TOOL_OPTIONS --ftlpath ${ARA_PHM_FTL_INSTALL_DIR}
    TOOL_OPTIONS       -d
)

# Build plugin
add_plugin(
    TARGET          rb-sm-plugin-phmreporter
    TYPE            MODULE
    SOURCES         phmreporter.cpp
                    phmreporterplugin.cpp
    LIBRARIES       phm_headers_lib #phm

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
