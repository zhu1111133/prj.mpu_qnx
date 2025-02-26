#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================


message(STATUS "log-framework-if_LIBRARIES    : ${log-framework-if_LIBRARIES}")
message(STATUS "log-framework-if_INCLUDE_DIRS : ${log-framework-if_INCLUDE_DIRS}")


add_library ( log
              src/Log.cpp
            )

add_library (EXM::LOG ALIAS log)

target_link_libraries(log EXM::FGA)

# Make it position independent, because it is used in shared libraries.
set_target_properties(log PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(log PUBLIC  ./inc/)
target_include_directories(log PRIVATE ./src/)

if(TARGET exm_state_client)
  install(DIRECTORY inc/ DESTINATION include COMPONENT exm_state_client)
elseif(TARGET exm_execution_client)
  install(DIRECTORY inc/ DESTINATION include COMPONENT exm_execution_client)
endif()