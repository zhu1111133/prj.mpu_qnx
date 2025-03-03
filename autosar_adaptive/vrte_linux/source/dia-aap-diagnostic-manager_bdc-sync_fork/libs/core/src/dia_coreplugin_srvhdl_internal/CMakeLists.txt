# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
project (dia_coreplugin_srvhdl_internal VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_srvhdl_internal.h
   dia_CorePluginServiceHandlersInternal.h
   dia_ServiceHandlerInternalSetTraceContext.h
   dia_ServiceHandlerInternalUtilities.h
   dia_ServiceHandlerInternalContextUpdateTrigger.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_srvhdl_internal.cpp
   dia_CorePluginServiceHandlersInternal.cpp
   dia_ServiceHandlerInternalSetTraceContext.cpp
   dia_ServiceHandlerInternalUtilities.cpp
   dia_ServiceHandlerInternalContextUpdateTrigger.cpp
)

dia_declare_plugin_target (
   NAMESPACE "srvhdl_internal" 
   ENTRY_CLASS_FILE_NAME "dia_CorePluginServiceHandlersInternal"
   ENTRY_OBJECT_CLASS_NAME "CorePluginServiceHandlersInternal"
   DEPENDENCIES "dia_coreplugin_engine" "dia_coreplugin_dem_base"
)

target_link_libraries (
   ${PROJECT_NAME} PRIVATE dia_coreplugin_engine dia_coreplugin_dem_base 
)

if (BUILD_TESTING)
   add_subdirectory (utests)
endif ()
