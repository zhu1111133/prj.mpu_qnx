# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_ecureset_UT VERSION 0.1.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_UTEcuResetManager.cpp
   dia_UTCorePluginEcuReset.cpp
   dia_UTEcuResetImmediateFSM.cpp
   dia_UTEcuResetStrategyImmediate.cpp
   dia_UTIEcuResetListener.cpp
   dia_UTVersionInfo_ecureset.cpp
   dia_UTServiceHandlerGenericECUReset.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "ecureset"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginEcuReset"
   ENTRY_OBJECT_CLASS_NAME "CorePluginEcuReset"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_coreplugin_ecureset
      dia_ukernel_UT_mocks
      dia_coreplugin_ecureset_UT_mocks
      dia_coreplugin_props_UT_mocks
      dia_coreplugin_doip
      dia_coreplugin_doip_UT_mocks
      dia_coreplugin_security
      dia_coreplugin_engine
      dia_coreplugin_engine_UT_mocks
      dia_coreplugin_udd_UT_mocks
)
