# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_doip_UT_mocks VERSION 0.2.0)

set (
   SOURCE_H
   # plugin
   dia_MockCommChannelDoIP.h
   dia_MockCommChannelDoIPRealMock.h
   dia_MockDoIP.h
   dia_MockDoIPStack.h
   dia_MockIDoIPChannelCreator.h
   dia_MockInitialize_DoIP.h
   dia_MockSetCoreAffinity.h
   # doipserver
   ../doipserver/utests/mocks/mock_DoIP_Channel.h
   ../doipserver/utests/mocks/mock_DoIP_Connection.h
   ../doipserver/utests/mocks/mock_DoIP_EthernetBus.h
   ../doipserver/utests/mocks/mock_DoIP_Event.h
   ../doipserver/utests/mocks/mock_DoIP_EVT_USR.h
   ../doipserver/utests/mocks/mock_DoIP_Factory.h
   ../doipserver/utests/mocks/mock_DoIP_Lock.h
   ../doipserver/utests/mocks/mock_DoIP_Protocol.h
   ../doipserver/utests/mocks/mock_DoIP_RoutingActivationStatemachine.h
   ../doipserver/utests/mocks/mock_DoIP_Server.h
   ../doipserver/utests/mocks/mock_DoIP_Socket.h
   ../doipserver/utests/mocks/mock_DoIP_Thread.h
   ../doipserver/utests/mocks/mock_types.h
)

set (
   SOURCE_CPP
   # plugin
   dia_MockCommChannelDoIP.cpp
   dia_MockCommChannelDoIPRealMock.cpp
   dia_MockInitialize_DoIP.cpp
   dia_MockSetCoreAffinity.cpp
)

add_library (${PROJECT_NAME} EXCLUDE_FROM_ALL ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME}
   PUBLIC
      GTest::gmock
   PRIVATE
      dia_ukernel
      dia_coreplugin_doip
      dia_coreplugin_udd_UT_mocks
)
