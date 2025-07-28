#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set( SRC_UTILS
         ${EM_APPL}/deliverables/src/utils/src/Channel.cpp
         ${EM_APPL}/deliverables/src/utils/src/Mutex.cpp
         ${EM_APPL}/deliverables/src/utils/src/Time.cpp
         ${EM_APPL}/deliverables/src/utils/src/IpcClient.cpp
         ${EM_APPL}/deliverables/src/utils/src/IpcServer.cpp
         ${EM_APPL}/deliverables/src/utils/src/IpcChannel.cpp
         ${EM_APPL}/deliverables/src/utils/src/Expectations.cpp
         ${EM_APPL}/deliverables/src/utils/src/ProcessLimits.cpp
         ${EM_APPL}/deliverables/src/utils/src/ResourceGroup.cpp
         ${EM_APPL}/deliverables/src/utils/src/Thread.cpp
         ${EM_APPL}/deliverables/src/utils/src/Timeout.cpp
         ${EM_APPL}/deliverables/src/utils/src/SchedulingParameters.cpp
         CACHE STRING "Sources for utils"
         )

add_library (utils ${SRC_UTILS})
add_library (EXM::UTILS ALIAS utils)

target_link_libraries (utils EXM::LOG)

if ("${TARGET}" STREQUAL "QNX")
else ()
  target_link_libraries (utils rt pthread)
endif ()

#Make it position independent, because it is used in shared libraries.
set_target_properties(utils PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(utils PUBLIC ./inc/)

if(TARGET exm_state_client)
  install(DIRECTORY inc/ DESTINATION include COMPONENT exm_state_client)
elseif(TARGET exm_execution_client)
  install(DIRECTORY inc/ DESTINATION include COMPONENT exm_execution_client)
endif()