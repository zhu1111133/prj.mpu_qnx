# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
project (dia_coreplugin_props VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_props.h
   dia_CorePluginProperties.h
   dia_defsProps.h
   dia_PropertyBagFile.h
   dia_PropertyBagFileSwitches.h
   dia_PropertyBag.h
   dia_PropertyBagRAM.h
   dia_Property.h
   dia_PropertyManager.h
   dia_PropertyNotifier.h
   dia_PropertyFileWrapper.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_props.cpp
   dia_CorePluginProperties.cpp
   dia_defsProps.cpp
   dia_PropertyBag.cpp
   dia_PropertyBagFile.cpp
   dia_PropertyBagFileSwitches.cpp
   dia_PropertyBagRAM.cpp
   dia_Property.cpp
   dia_PropertyManager.cpp
   dia_PropertyNotifier.cpp
   dia_PropertyFileWrapper.cpp
)

dia_declare_plugin_target (
   NAMESPACE "props"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginProperties"
   ENTRY_OBJECT_CLASS_NAME "CorePluginProperties"
   WARNING_AS_ERROR
)

add_subdirectory (utests)
