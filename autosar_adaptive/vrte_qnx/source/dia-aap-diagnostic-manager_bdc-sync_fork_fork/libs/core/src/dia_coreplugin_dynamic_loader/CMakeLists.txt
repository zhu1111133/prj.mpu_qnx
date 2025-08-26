# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
project (dia_coreplugin_dynamic_loader VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_dynamic_loader.h
   dia_CorePluginDynamicLoader.h
   dia_IDynamicLoaderManager.h
   dia_DynamicLoaderManager.h
   dia_DynamicLoaderModule.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_dynamic_loader.cpp
   dia_CorePluginDynamicLoader.cpp
   dia_DynamicLoaderManager.cpp
   dia_DynamicLoaderModule.cpp
)

dia_declare_plugin_target (
   NAMESPACE "dynamic_loader"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginDynamicLoader"
   ENTRY_OBJECT_CLASS_NAME "CorePluginDynamicLoader"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      ${CMAKE_DL_LIBS}
)

add_subdirectory (utests)
