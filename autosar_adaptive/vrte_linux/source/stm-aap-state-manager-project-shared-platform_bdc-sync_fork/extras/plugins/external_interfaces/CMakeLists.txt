#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

include(vrteb_fs_cli)   # ara::com interface generator

add_subdirectory(component_state_request)
add_subdirectory(component_state_status)
if( DEFINED PINTEAM_LINUX )
    ## DIAG module still not working on DENSO Linux infrastructure. TEMPORARY not using it.
else()
    add_subdirectory(diagnostic_conversation)
    add_subdirectory(diagnostic_monitor)
endif()
add_subdirectory(ecureset_request)
add_subdirectory(osm_state_notifier)
add_subdirectory(trigger_internal_states)
add_subdirectory(update_request)
add_subdirectory(network_state)
add_subdirectory(function_groups)
