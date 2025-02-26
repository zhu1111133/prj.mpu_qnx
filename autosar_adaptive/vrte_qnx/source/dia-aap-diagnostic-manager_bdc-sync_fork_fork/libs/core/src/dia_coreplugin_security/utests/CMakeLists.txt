# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_security_UT VERSION 0.1.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_UTCorePluginSecurity.cpp
   dia_UTVersionInfo_security.cpp
   dia_UTSecurityLevel.cpp
   dia_UTSecurityLevelALD.cpp
   dia_UTSecurityLevelBosch.cpp
   dia_UTSecurityLevelFSM.cpp
   dia_UTSecurityManager.cpp
   dia_UTSecurityModule.cpp
   dia_UTSecurityModuleTTFIS.cpp
   dia_UTSecurityTimer.cpp
   dia_UTServiceHandlerGenericSecurityAccess.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "security"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginSecurity"
   ENTRY_OBJECT_CLASS_NAME "CorePluginSecurity"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_coreplugin_security
      dia_coreplugin_security_UT_mocks
      dia_coreplugin_engine
      dia_coreplugin_engine_UT_mocks
      dia_coreplugin_props_UT_mocks
      dia_plugin_persistence
      dia_plugin_persistence_UT_mocks
      dia_ukernel_UT_mocks
)
