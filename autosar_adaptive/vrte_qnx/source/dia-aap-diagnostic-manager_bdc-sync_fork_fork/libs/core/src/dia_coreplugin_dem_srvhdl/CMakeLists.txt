# \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
project (dia_coreplugin_dem_srvhdl VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_dem_srvhdl.h
   dia_CorePluginDemServiceHandler.h
   dia_ServiceHandlerGenericClearDiagnosticInformation.h
   dia_ServiceHandlerGenericControlFaultMemory.h
   dia_ServiceHandlerGenericReadFaultMemory.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_dem_srvhdl.cpp
   dia_CorePluginDemServiceHandler.cpp
   dia_ServiceHandlerGenericClearDiagnosticInformation.cpp
   dia_ServiceHandlerGenericControlFaultMemory.cpp
   dia_ServiceHandlerGenericReadFaultMemory.cpp
)

dia_declare_plugin_target (
   NAMESPACE "dem_srvhdl"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginDemServiceHandler"
   ENTRY_OBJECT_CLASS_NAME "CorePluginDemServiceHandler"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME} 
   PRIVATE 
      dia_coreplugin_engine 
      dia_coreplugin_dem_base 
      dia_coreplugin_security
)

add_subdirectory (utests)
