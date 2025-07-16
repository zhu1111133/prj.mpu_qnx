#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

#Set install folder for unit test
set(INSTALL_FOLDER_BASE "tests/CT")

# Add a custom target for all QTs
set(CURRENT_TEST_TYPE VRTE_CT)
add_custom_target(${CURRENT_TEST_TYPE})


#add_subdirectory("config_loader")
#add_subdirectory("em_full")
add_subdirectory("exclt")
add_subdirectory("exm_config_empty")
add_subdirectory("fgclt_fgctrl_fgm")
#add_subdirectory("main")
if(${TARGET} STREQUAL "QNX")
add_subdirectory("prd_getAppId")
add_subdirectory("prd_mfe_fds")
# add_subdirectory("prd_reporter")
# add_subdirectory("prd_spawn_terminate_race")
# add_subdirectory("prd_terminate") # is hanging up... Pipeline 
endif()
add_subdirectory("state_client_process")
#add_subdirectory("state_client_r2011")

if(${AR_VERSION} STREQUAL "R2111")
#add_subdirectory("state_client_r2111")
endif()

if ("${TARGET}" STREQUAL "Linux")
    add_subdirectory("prd_limits")
endif()
