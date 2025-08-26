# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
project (dia_coreplugin_security VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_security.h
   dia_CorePluginSecurity.h
   dia_ISecurityLevelListener.h
   dia_ISecurityManagerListener.h
   dia_security.h
   dia_SecurityLevelConfiguration.h
   dia_SecurityLevelFSM.h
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
   dia_SecurityLevelFSM.cpp
   dia_SecurityManager.cpp
   dia_SecurityModule.cpp
   dia_SecurityTimer.cpp
   dia_ServiceHandlerGenericSecurityAccess.cpp
)

#generate_fsm_code (
#   FSM_FILES
#   dia_SecurityLevelFSM.fsm
#   TOOL_ARGUMENTS
#   --protected_interface
#   --use_factory_method
#   --trace_callbacks
#)

dia_declare_plugin_target (
   NAMESPACE "security" 
   ENTRY_CLASS_FILE_NAME "dia_CorePluginSecurity" 
   ENTRY_OBJECT_CLASS_NAME "CorePluginSecurity"
   DEPENDENCIES "dia_coreplugin_props"
)

target_link_libraries (${PROJECT_NAME} PRIVATE dia_coreplugin_props dia_coreplugin_engine)

if (BUILD_TESTING)
   add_subdirectory (utests)
endif ()
