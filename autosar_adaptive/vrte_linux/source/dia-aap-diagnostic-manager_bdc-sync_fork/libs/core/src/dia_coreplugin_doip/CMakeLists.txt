# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
project (dia_coreplugin_doip VERSION 0.2.0)

set (
   SOURCE_H
   dia_CorePluginDoIP.h
   dia_DoIPStack.h
   dia_DoIP.h
   dia_DoIPFeatureToggle.h
   dia_CommChannelDoIP.h
   VersionInfo_Libdia_coreplugin_doip.h
)

set (
   SOURCE_H_doipcommon
   doipcommon/dia_DoipConfiguration.h
   doipcommon/DoIP_RoutingActivation.h
   doipcommon/DoIP_Types.h
)

set (
   SOURCE_H_doipserver
   doipserver/DoIP_AliveCheckStatemachine.h
   doipserver/DoIP_Buffer.h
   doipserver/DoIP_Channel.h
   doipserver/DoIP_Connection.h
   doipserver/DoIP_DoIPServerBase.h
   doipserver/DoIP_Event.h
   doipserver/DoIP_Factory.h
   doipserver/DoIP_IThread.h
   doipserver/DoIP_Lock.h
   doipserver/DoIP_P2PeakMeasurementHandler.h
   doipserver/DoIP_Protocol.h
   doipserver/DoIP_RoutingActivationStatemachine.h
   doipserver/DoIP_RXConnectionStatemachine.h
   doipserver/DoIP_ServerCfg.h
   doipserver/DoIP_ServerUtils.h
   doipserver/DoIP_Timer.h
   doipserver/DoIP_TXConnection.h
   doipserver/DoIP_TXConnectionFSM.h
   doipserver/ethernetbus.h
)

set (
   SOURCE_CPP
   # plugin
   VersionInfo_Libdia_coreplugin_doip.cpp
   dia_CorePluginDoIP.cpp
   dia_DoIPStack.cpp
   dia_DoIP.cpp
   dia_DoIPFeatureToggle.cpp
   dia_CommChannelDoIP.cpp
   # doip server
   #doipserver/DoIP_AliveCheckStatemachine.cpp
   doipserver/DoIP_Buffer.cpp
   doipserver/DoIP_Channel.cpp
   doipserver/DoIP_Connection.cpp
   doipserver/DoIP_DoIPServerBase.cpp
   doipserver/DoIP_Event.cpp
   doipserver/DoIP_Factory.cpp
   doipserver/DoIP_Lock.cpp
   doipserver/DoIP_Protocol.cpp
   doipserver/DoIP_RoutingActivationStatemachine.cpp
   doipserver/DoIP_RXConnectionStatemachine.cpp
   doipserver/DoIP_ServerUtils.cpp
   doipserver/DoIP_Timer.cpp
   doipserver/DoIP_TXConnection.cpp
   doipserver/DoIP_TXConnectionFSM.cpp
   doipserver/ethernetbus.cpp
)

dia_declare_plugin_target (
   NAMESPACE "doip"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginDoIP"
   ENTRY_OBJECT_CLASS_NAME "CorePluginDoIP"
)

target_include_directories (
   ${PROJECT_NAME} PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/doipserver/>"
                          "$<INSTALL_INTERFACE:${PROJECT_INSTALL_INCLUDEDIR}/doipserver/>"
)
target_include_directories (
   ${PROJECT_NAME} PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/doipcommon/>"
                          "$<INSTALL_INTERFACE:${PROJECT_INSTALL_INCLUDEDIR}/doipcommon/>"
)

if (SDK_INSTALL)
   install (FILES ${SOURCE_H_doipserver} DESTINATION ${PROJECT_INSTALL_INCLUDEDIR}/doipserver/)
   install (FILES ${SOURCE_H_doipcommon} DESTINATION ${PROJECT_INSTALL_INCLUDEDIR}/doipcommon/)
endif ()

target_link_libraries (
   ${PROJECT_NAME} PUBLIC "$<$<PLATFORM_ID:QNX>:socket>" dia_coreplugin_props dia_coreplugin_udd
)

if (BUILD_TESTING)
   add_subdirectory (utests)
endif ()
