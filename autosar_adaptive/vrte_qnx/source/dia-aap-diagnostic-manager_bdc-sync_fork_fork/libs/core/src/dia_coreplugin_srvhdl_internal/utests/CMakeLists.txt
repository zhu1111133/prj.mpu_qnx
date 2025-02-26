# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_srvhdl_internal_UT VERSION 0.2.0)

set (
   SOURCE_CPP
   dia_UTCorePluginServiceHandlersInternal.cpp
   dia_UTVersionInfo_srvhdl_internal.cpp
   dia_UTServiceHandlerInternalLogAndTrace.cpp
   dia_UTServiceHandlerInternalUtilities.cpp
   dia_UTServiceHandlerInternalContextUpdateTrigger.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "srvhdl_internal"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginServiceHandlersInternal"
   ENTRY_OBJECT_CLASS_NAME "CorePluginServiceHandlersInternal"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_coreplugin_srvhdl_internal
      dia_coreplugin_dem_base_UT_mocks
      dia_coreplugin_engine
      dia_coreplugin_engine_UT_mocks
      dia_coreplugin_props_UT_mocks
      dia_ukernel_UT_mocks
)
