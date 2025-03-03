#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Create exm plugin library for tester daemon
add_library(rb_exm_plugin SHARED
    source/bosch/vrte/saf/rb_exm_plugin.cpp
    source/bosch/vrte/saf/rb_exm_plugin_process_state_server.cpp
)

target_include_directories(rb_exm_plugin
    PRIVATE ${PROJECT_SOURCE_DIR}/source
    PRIVATE ${PROJECT_SOURCE_DIR}/include/ar_21_11
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/source
    PRIVATE ${SAF_TESTER_DAEMON_INCLUDE_DIRS})

target_link_libraries(rb_exm_plugin 
    ipc
    ifappl_common
    timers
    logging
    ted-utils
)

install(
    TARGETS rb_exm_plugin 
    DESTINATION lib
    COMPONENT package_test_bt
)