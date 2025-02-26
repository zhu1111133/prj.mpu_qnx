#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if(CM_ACTIVATED)
add_subdirectory(cm_CT)
add_subdirectory(componentmanager_CT)
endif()
add_subdirectory(pluginmanager_CT)
add_subdirectory(configmanager_CT)
#add_subdirectory(ecuresetrequest_CT)
add_subdirectory(fgm_CT)
add_subdirectory(fgm_fmea_CT)
add_subdirectory(network_state_CT)
#add_subdirectory(persistency_CT) // only checking persisted FGs during SOTA <= not needed anymore
add_subdirectory(sota_CT)
add_subdirectory(supervisionhandler_CT)
add_subdirectory(statemachineservice_CT)
add_subdirectory(statemachinemanager_CT)

add_subdirectory(timeout_CT)
add_subdirectory(semaphore_CT)
