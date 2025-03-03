#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Generate FSM
generate_state_machine(
    NAME            fsmupdatefg
    FSM             fsmupdatefg.fsm
)

# Build plugin
add_plugin(
    TARGET          rb-sm-plugin-fgm-updatefg
    TYPE            MODULE
    SOURCES         fsmupdatefgimpl.cpp
                    fsmupdatefgplugin.cpp
    LIBRARIES       fsmupdatefg

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
