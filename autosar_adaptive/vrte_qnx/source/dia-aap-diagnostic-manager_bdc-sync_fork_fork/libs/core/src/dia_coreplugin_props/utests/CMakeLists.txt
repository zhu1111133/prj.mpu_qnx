# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_props_UT)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   # dia_UTCorePluginProperties.cpp
   dia_UTVersionInfo_props.cpp
   dia_UTProperty.cpp
   dia_UTPropertyBag.cpp
   dia_UTPropertyBagFile.cpp
   dia_UTPropertyBagFileSwitches.cpp
   dia_UTPropertyBagRAM.cpp
   dia_UTPropertyFileWrapper.cpp
   dia_UTPropertyManager.cpp
   dia_UTPropertyNotifier.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "props"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginProperties"
   ENTRY_OBJECT_CLASS_NAME "CorePluginProperties"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_coreplugin_props
      dia_coreplugin_props_UT_mocks
      dia_coreplugin_engine
      dia_ukernel_UT_mocks
)
