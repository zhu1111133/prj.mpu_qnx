# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_plugin_persistence_UT VERSION 0.1.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_Test_main.cpp
   dia_UTPluginPersistence.cpp
   dia_UTIPersistentObject.cpp
   dia_UTPersistenceManager.cpp
   dia_UTPersistenceModuleFile.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "persistence" 
   ENTRY_CLASS_FILE_NAME "dia_PluginPersistence" 
   ENTRY_OBJECT_CLASS_NAME "PluginPersistence"
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_plugin_persistence
      dia_plugin_persistence_UT_mocks
      dia_ukernel_UT_mocks
)
