# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
project (dia_coreplugin_ecureset VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_ecureset.h
   dia_CorePluginEcuReset.h
   dia_EcuReset.h
   dia_EcuResetManager.h
   dia_EcuResetStrategy.h
   dia_EcuResetStrategyImmediate.h
   dia_IEcuResetManager.h
   dia_IEcuResetListener.h
   dia_EcuResetImmediateFSM.h
   dia_ServiceHandlerGenericECUReset.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_ecureset.cpp
   dia_CorePluginEcuReset.cpp
   dia_EcuResetManager.cpp
   dia_EcuResetStrategy.cpp
   dia_EcuResetStrategyImmediate.cpp
   dia_EcuResetImmediateFSM.cpp
   dia_ServiceHandlerGenericECUReset.cpp
)

#generate_fsm_code (
#   FSM_FILES
#   dia_EcuResetImmediateFSM.fsm
#   TOOL_ARGUMENTS
#   --protected_interface
#   --use_factory_method
#   --trace_callbacks
#)

dia_declare_plugin_target (
   NAMESPACE "ecureset"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginEcuReset"
   ENTRY_OBJECT_CLASS_NAME "CorePluginEcuReset"
   DEPENDENCIES "dia_coreplugin_props"
)

target_link_libraries (
   ${PROJECT_NAME} PRIVATE dia_coreplugin_props dia_coreplugin_udd dia_coreplugin_security
                           dia_coreplugin_engine
)

if (BUILD_TESTING)
   add_subdirectory (utests)
endif ()
