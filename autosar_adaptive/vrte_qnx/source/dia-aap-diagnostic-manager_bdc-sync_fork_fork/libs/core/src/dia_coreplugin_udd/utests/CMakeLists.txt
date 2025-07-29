# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_udd_UT VERSION 0.1.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_UTVersionInfo_udd.cpp
   dia_UTCorePluginUdd.cpp
   dia_UTCommChannel.cpp
   dia_UTFacadeUDDDriver.cpp
   udd_UTCommChannelListener.cpp
   udd_UTIDriver.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "udd"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginUdd"
   ENTRY_OBJECT_CLASS_NAME "CorePluginUdd"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_coreplugin_udd
      dia_coreplugin_udd_UT_mocks
      dia_ukernel_UT_mocks
)
