# \copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
project (dia_plugin_persistence VERSION 0.1.0)

set (
   SOURCE_H
   dia_IPersistenceModule.h
   dia_IPersistentObject.h
   dia_PersistenceManager.h
   dia_PersistenceModuleFile.h
   dia_PluginPersistence.h
)

set (
   SOURCE_H_PRIVATE
)

set (
   SOURCE_CPP
   dia_PersistenceManager.cpp
   dia_PluginPersistence.cpp
   dia_PersistenceModuleFile.cpp
)

dia_declare_plugin_target (
   NAMESPACE "persistence"
   ENTRY_CLASS_FILE_NAME "dia_PluginPersistence"
   ENTRY_OBJECT_CLASS_NAME "PluginPersistence"
   WARNING_AS_ERROR
)

add_subdirectory (utests)
