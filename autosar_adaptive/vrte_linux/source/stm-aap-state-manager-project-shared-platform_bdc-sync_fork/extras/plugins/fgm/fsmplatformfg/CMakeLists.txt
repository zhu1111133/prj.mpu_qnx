#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Generate FSM
generate_state_machine(
    NAME            fsmplatformfg
    FSM             fsmplatformfg.fsm
)

# Build plugin
add_plugin(
    TARGET          rb-sm-plugin-fgm-platformfg
    TYPE            MODULE
    SOURCES         fsmplatformfgimpl.cpp
                    fsmplatformfgplugin.cpp
    LIBRARIES       fsmplatformfg

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
