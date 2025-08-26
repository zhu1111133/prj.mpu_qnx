# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_dynamic_loader_UT VERSION 0.1.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_CorePluginDynamicLoader_UT.cpp
   dia_DynamicLoaderManager_UT.cpp
   dia_DynamicLoaderModule_UT.cpp
   dia_VersionInfo_coreplugin_dynamic_loader_UT.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "dynamic_loader"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginDynamicLoader"
   ENTRY_OBJECT_CLASS_NAME "CorePluginDynamicLoader"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_coreplugin_dynamic_loader
      dia_coreplugin_dynamic_loader_UT_mocks
      dia_coreplugin_engine
      dia_ukernel_UT_mocks
)
