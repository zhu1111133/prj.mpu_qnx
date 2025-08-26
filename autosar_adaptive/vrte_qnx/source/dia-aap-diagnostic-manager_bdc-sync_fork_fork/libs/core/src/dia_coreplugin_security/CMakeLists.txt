# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
project (dia_coreplugin_security VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_security.h
   dia_CorePluginSecurity.h
   dia_ISecurityLevelListener.h
   dia_ISecurityManagerListener.h
   dia_security.h
   dia_SecurityLevelConfiguration.h
   dia_SecurityLevel.h
   dia_SecurityManager.h
   dia_ISecurityManager.h
   dia_SecurityModule.h
   dia_SecurityTimerClient.h
   dia_SecurityTimer.h
   dia_ServiceHandlerGenericSecurityAccess.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_security.cpp
   dia_CorePluginSecurity.cpp
   dia_SecurityLevelConfiguration.cpp
   dia_SecurityLevel.cpp
   dia_SecurityManager.cpp
   dia_SecurityModule.cpp
   dia_SecurityTimer.cpp
   dia_ServiceHandlerGenericSecurityAccess.cpp
)

set (
   SOURCE_FSM
   dia_SecurityLevelFSM.fsm "--trace_callbacks --optimize-coverage"
)

dia_declare_plugin_target (
   NAMESPACE "security" 
   ENTRY_CLASS_FILE_NAME "dia_CorePluginSecurity" 
   ENTRY_OBJECT_CLASS_NAME "CorePluginSecurity"
   DEPENDENCIES "dia_plugin_persistence"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME} 
   PRIVATE
      dia_coreplugin_engine
      dia_plugin_persistence
)

add_subdirectory (utests)
