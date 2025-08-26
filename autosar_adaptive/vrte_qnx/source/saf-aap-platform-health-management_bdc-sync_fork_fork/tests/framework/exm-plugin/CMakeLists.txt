#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# Copyright (c) 2022-2023, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

# Create exm plugin library for tester daemon
add_library(rb_exm_plugin SHARED
    source/bosch/vrte/saf/rb_exm_plugin.cpp
    source/bosch/vrte/saf/rb_exm_plugin_process_state_server.cpp
    source/bosch/vrte/saf/rb_exm_plugin_process_database_server.cpp
)

target_include_directories(rb_exm_plugin
    PRIVATE ${PROJECT_SOURCE_DIR}/source
    PRIVATE ${PROJECT_SOURCE_DIR}/include/ar_21_11
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/source
    PRIVATE ${SAF_TESTER_DAEMON_INCLUDE_DIRS}
    PRIVATE ${EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIRS})

target_link_libraries(rb_exm_plugin 
    ipc
    timers
    logging
    ted-utils
    ${OS_SPECIFIC_LIBS}
)

install(
    TARGETS rb_exm_plugin 
    DESTINATION lib
    COMPONENT package_test_bt
)