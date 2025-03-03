# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
project (dia_coreplugin_doip VERSION 0.2.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_doip.h
   dia_CentralLock.h
   dia_CorePluginDoIP.h
   dia_CommChannelDoIP.h
   dia_DoIP.h
   dia_DoIPChannelCreationParams.h
   dia_DoIPChannelFactory.h
   dia_DoIPFeatureToggle.h
   dia_DoIPStack.h
   dia_EthernetDoIPBus.h
   dia_IDoIPChannelCreator.h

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
   doipserver/DoIP_EthernetBus.h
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
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_doip.cpp
   # plugin
   dia_CorePluginDoIP.cpp
   dia_DoIPStack.cpp
   dia_EthernetDoIPBus.cpp
   dia_DoIP.cpp
   dia_DoIPChannelFactory.cpp
   dia_DoIPFeatureToggle.cpp
   dia_CommChannelDoIP.cpp
   # doip server
   doipserver/DoIP_Buffer.cpp
   doipserver/DoIP_Channel.cpp
   doipserver/DoIP_Connection.cpp
   doipserver/DoIP_DoIPServerBase.cpp
   doipserver/DoIP_EthernetBus.cpp
   doipserver/DoIP_Event.cpp
   doipserver/DoIP_Factory.cpp
   doipserver/DoIP_Lock.cpp
   doipserver/DoIP_Protocol.cpp
   doipserver/DoIP_RoutingActivationStatemachine.cpp
   doipserver/DoIP_RXConnectionStatemachine.cpp
   doipserver/DoIP_ServerCfg.cpp
   doipserver/DoIP_ServerUtils.cpp
   doipserver/DoIP_Timer.cpp
   doipserver/DoIP_TXConnection.cpp

)

set (
   SOURCE_FSM
   doipserver/DoIP_TXConnectionFSM.fsm "--use-enum-classes --trace_callbacks --optimize-coverage"
   #doipserver/DoIP_RXConnectionFSM.fsm "--use-enum-classes --trace_callbacks --optimize-coverage"
)

dia_declare_plugin_target (
   NAMESPACE "doip"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginDoIP"
   ENTRY_OBJECT_CLASS_NAME "CorePluginDoIP"
   WARNING_AS_ERROR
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
   ${PROJECT_NAME} 
   PRIVATE
      "$<$<PLATFORM_ID:QNX>:socket>"
      dia_coreplugin_props
      dia_coreplugin_udd
)

add_subdirectory (utests)
