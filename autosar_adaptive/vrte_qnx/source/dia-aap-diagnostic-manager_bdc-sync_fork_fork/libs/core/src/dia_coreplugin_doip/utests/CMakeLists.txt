# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_doip_UT VERSION 0.2.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_UTCentralLock.cpp
   dia_UTCommChannelDoIP.cpp
   dia_UTCorePluginDoIP.cpp
   dia_UTDoIPChannel.cpp
   dia_UTDoIPChannelFactory.cpp
   dia_UTDoIPChannelFactory2.cpp
   dia_UTDoIP.cpp
   dia_UTDoIP_Factory.cpp
   dia_UTDoIPServer.cpp
   dia_UTDoIPStack.cpp
   dia_UTDoIPThread.cpp
   dia_UTEthernetDoIPBus.cpp
   dia_UTIDoIPChannelListener.cpp
   dia_UTVersionInfo_doip.cpp
   ../doipserver/utests/dia_UTbasicSetup.cpp
   ../doipserver/utests/dia_UTDoIP_Buffer.cpp
   ../doipserver/utests/dia_UTDoIP_Connection.cpp
   ../doipserver/utests/dia_UTDoIP_ConnectionReal.cpp
   ../doipserver/utests/dia_UTDoIP_EthernetBus.cpp
   ../doipserver/utests/dia_UTDoIP_Event.cpp
   ../doipserver/utests/dia_UTDoIP_Factory.cpp
   ../doipserver/utests/dia_UTDoIP_OsTimer.cpp
   ../doipserver/utests/dia_UTDoIP_Protocol.cpp
   ../doipserver/utests/dia_UTDoIP_RXConnectionStatemachine.cpp
   ../doipserver/utests/dia_UTDoIP_Server.cpp
   ../doipserver/utests/dia_UTDoIP_ServerBase.cpp
   ../doipserver/utests/dia_UTDoIP_ServerCfg.cpp
   ../doipserver/utests/dia_UTDoIP_ServerUtils.cpp
   ../doipserver/utests/dia_UTDoIP_Socket.cpp
   ../doipserver/utests/dia_UTDoIP_TXConnection.cpp
   ../doipserver/utests/dia_UTDoIP_TXConnectionFSM.cpp
   ../doipserver/utests/dia_UTP2PeakMeasurementHandler.cpp
   ../doipserver/utests/dia_UTRoutingActivationStatemachine.cpp
   ../doipserver/utests/dia_utUtils.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE               "doip"
   ENTRY_CLASS_FILE_NAME   "dia_CorePluginDoIP"
   ENTRY_OBJECT_CLASS_NAME "CorePluginDoIP"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      "$<$<PLATFORM_ID:QNX>:socket>"
      dia_coreplugin_doip
      dia_coreplugin_doip_UT_mocks
      dia_coreplugin_engine
      dia_coreplugin_udd_UT_mocks
      dia_coreplugin_props_UT_mocks
      dia_ukernel_UT_mocks
)
