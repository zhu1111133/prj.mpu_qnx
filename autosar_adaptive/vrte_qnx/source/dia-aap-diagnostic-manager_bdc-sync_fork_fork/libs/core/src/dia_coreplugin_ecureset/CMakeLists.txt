# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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
   dia_ServiceHandlerGenericECUReset.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_ecureset.cpp
   dia_CorePluginEcuReset.cpp
   dia_EcuResetManager.cpp
   dia_EcuResetStrategy.cpp
   dia_EcuResetStrategyImmediate.cpp
   dia_ServiceHandlerGenericECUReset.cpp
)

set (
   SOURCE_FSM
   dia_EcuResetImmediateFSM.fsm "--trace_callbacks --optimize-coverage"
)

dia_declare_plugin_target (
   NAMESPACE "ecureset"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginEcuReset"
   ENTRY_OBJECT_CLASS_NAME "CorePluginEcuReset"
   DEPENDENCIES "dia_coreplugin_props"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_coreplugin_props
      dia_coreplugin_udd
      dia_coreplugin_security
      dia_coreplugin_engine
)

add_subdirectory (utests)
