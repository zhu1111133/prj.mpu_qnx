# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
project (dia_coreplugin_srvhdl_internal VERSION 0.2.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_srvhdl_internal.h
   dia_CorePluginServiceHandlersInternal.h
   dia_ServiceHandlerInternalLogAndTrace.h
   dia_ServiceHandlerInternalSetTraceContext.h
   dia_ServiceHandlerInternalUtilities.h
   dia_ServiceHandlerInternalContextUpdateTrigger.h
   dia_ServiceHandlerInternalProfiling.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_srvhdl_internal.cpp
   dia_CorePluginServiceHandlersInternal.cpp
   dia_ServiceHandlerInternalLogAndTrace.cpp
   dia_ServiceHandlerInternalUtilities.cpp
   dia_ServiceHandlerInternalContextUpdateTrigger.cpp
   dia_ServiceHandlerInternalProfiling.cpp
)

dia_declare_plugin_target (
   NAMESPACE "srvhdl_internal"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginServiceHandlersInternal"
   ENTRY_OBJECT_CLASS_NAME "CorePluginServiceHandlersInternal"
   DEPENDENCIES "dia_coreplugin_engine" "dia_coreplugin_dem_base"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME} 
   PRIVATE 
      dia_coreplugin_engine
      dia_coreplugin_dem_base
)

add_subdirectory (utests)
