# \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_doip_UT VERSION 0.2.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_UTCorePluginDoIP.cpp
   dia_UTVersionInfo_doip.cpp
   dia_UTCommChannelDoIP.cpp
   DoIPStack_UT.cpp
   DoIP_UT.cpp
   dia_DoIP_Factory_UT.cpp
   CentralLock_UT.cpp
   IDoIPChannelListener_UT.cpp
   DoIPServer_UT.cpp
   DoIPChannelFactory_UT.cpp
   DoIPChannel_UT.cpp
   dia_DoIPThread_UT.cpp
   ../doipserver/ut/ut_basicSetup.cpp
   ../doipserver/ut/ut_utils.cpp
   ../doipserver/ut/ut_ethernetbus.cpp
   ../doipserver/ut/ut_DoIP_Connection.cpp
   ../doipserver/ut/DoIP_Buffer_UT.cpp
   ../doipserver/ut/DoIP_Event_UT.cpp
   ../doipserver/ut/DoIP_Factory_UT.cpp
   ../doipserver/ut/DoIP_Server_UT.cpp
   ../doipserver/ut/DoIP_ServerCfg_UT.cpp
   ../doipserver/ut/DoIP_Socket_UT.cpp
   ../doipserver/ut/DoIP_TXConnectionFSM_UT.cpp
   ../doipserver/ut/DoIP_OsTimer_UT.cpp
   ../doipserver/ut/ut_DoIP_Protocol.cpp
   ../doipserver/ut/ut_DoIP_ServerUtils.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE               "doip"
   ENTRY_CLASS_FILE_NAME   "dia_CorePluginDoIP"
   ENTRY_OBJECT_CLASS_NAME "CorePluginDoIP"
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
   dia_coreplugin_doip
   dia_ukernel_UT_mocks
   dia_coreplugin_doip_UT_mocks
   dia_coreplugin_udd_UT_mocks
)
