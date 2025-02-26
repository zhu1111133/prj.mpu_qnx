#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Generate FSM
generate_state_machine(
    NAME            fsmmachinefg
    FSM             fsmmachinefg.fsm
)

# Build plugin
add_plugin(
    TARGET          rb-sm-plugin-fgm-machinefg
    TYPE            MODULE
    SOURCES         fsmmachinefgimpl.cpp
                    fsmmachinefgplugin.cpp
    LIBRARIES       fsmmachinefg

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
