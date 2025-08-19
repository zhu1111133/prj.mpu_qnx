

#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

set(SRC_UTILS
  ${EM_APPL}/deliverables/src/utils/src/Channel.cpp
  ${EM_APPL}/deliverables/src/utils/src/Mutex.cpp
  ${EM_APPL}/deliverables/src/utils/src/Time.cpp
  ${EM_APPL}/deliverables/src/utils/src/IpcClient.cpp
  ${EM_APPL}/deliverables/src/utils/src/IpcServer.cpp
  ${EM_APPL}/deliverables/src/utils/src/IpcChannel.cpp
  ${EM_APPL}/deliverables/src/utils/src/PipcChannel.cpp
  ${EM_APPL}/deliverables/src/utils/src/PipcChannelSTM.cpp
  ${EM_APPL}/deliverables/src/utils/src/Expectations.cpp
  ${EM_APPL}/deliverables/src/utils/src/ProcessLimits.cpp
  ${EM_APPL}/deliverables/src/utils/src/ResourceGroup.cpp
  ${EM_APPL}/deliverables/src/utils/src/Thread.cpp
  ${EM_APPL}/deliverables/src/utils/src/Timeout.cpp
  ${EM_APPL}/deliverables/src/utils/src/DaemonMemoryPool.cpp
  ${EM_APPL}/deliverables/src/utils/src/NoisyResource.cpp
)

add_library(utils ${SRC_UTILS})
add_library(EXM::UTILS ALIAS utils)

target_link_libraries(utils EXM::LOG vrte::pipc_sa)

if("${TARGET}" STREQUAL "QNX")
else()
  target_link_libraries(utils rt pthread)
endif()

# Make it position independent, because it is used in shared libraries.
set_target_properties(utils PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(utils BEFORE PRIVATE
${EM_APPL}/deliverables/src/utils/inc/
  ${EM_APPL}/deliverables/src/log/inc
  ${EM_APPL}/deliverables/inc/
  ${EM_APPL}/deliverables/inc/${AR_VERSION}
  ${EM_APPL}/deliverables/src/process_state_notifier/inc
  ${EM_APPL}/deliverables/src/ses_reporter/inc/
)

if(TARGET exm_state_client)
  install(DIRECTORY inc/ DESTINATION include COMPONENT exm_state_client)
elseif(TARGET exm_execution_client)
  install(DIRECTORY inc/ DESTINATION include COMPONENT exm_execution_client)
endif()
