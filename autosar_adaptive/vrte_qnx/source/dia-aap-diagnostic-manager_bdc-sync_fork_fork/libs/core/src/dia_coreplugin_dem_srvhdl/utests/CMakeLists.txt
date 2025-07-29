# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_dem_srvhdl_UT VERSION 0.1.0)

set (
   SOURCE_CPP
   dia_CorePluginDemServiceHandler_UT.cpp
   dia_VersionInfo_dem_srvhdl_UT.cpp
   dia_ServiceHandlerGenericClearDiagnosticInformation_1_UT.cpp
   dia_ServiceHandlerGenericClearDiagnosticInformation_2_UT.cpp
   dia_ServiceHandlerGenericControlFaultMemory_UT.cpp
   dia_ServiceHandlerGenericReadFaultMemory_UT.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "dem_srvhdl"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginDemServiceHandler"
   ENTRY_OBJECT_CLASS_NAME "CorePluginDemServiceHandler"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_coreplugin_dem_srvhdl
      dia_ukernel_UT_mocks
      dia_coreplugin_dem_base
      dia_coreplugin_dem_base_UT_mocks
      dia_coreplugin_engine
      dia_coreplugin_security
      dia_coreplugin_props_UT_mocks
      dia_coreplugin_engine_UT_mocks
)
