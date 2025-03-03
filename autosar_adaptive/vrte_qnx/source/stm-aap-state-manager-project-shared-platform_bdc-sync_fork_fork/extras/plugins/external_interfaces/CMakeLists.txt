#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

include(vrteb_fs_cli)   # ara::com interface generator

if(CM_ACTIVATED)
    add_subdirectory(component_state_request)
    add_subdirectory(component_state_status)
    add_subdirectory(trigger_internal_states)
endif()

add_subdirectory(diagnostic_monitor)
add_subdirectory(ecureset_request)
add_subdirectory(state_machine_service)
add_subdirectory(trigger_out_state_machine)
add_subdirectory(update_allowed)
add_subdirectory(update_request)
add_subdirectory(network_state)
