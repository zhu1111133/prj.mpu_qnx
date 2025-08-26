# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
project (dia_coreplugin_udd VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_udd.h
   dia_CorePluginUdd.h
   dia_UddFeatureToggle.h
   udd_CommChannelConfig.h
   udd_CommChannel.h
   udd_CommChannelListener.h
   udd_CommData.h
   udd_types.h
   udd_DriverFacade.h
   udd.h
   udd_IDriver.h
)

set (
   SOURCE_H_PRIVATE
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_udd.cpp
   dia_CorePluginUdd.cpp
   dia_UddFeatureToggle.cpp
   udd_CommChannel.cpp
   udd_CommData.cpp
   udd_DriverFacade.cpp
)

dia_declare_plugin_target (
   NAMESPACE "udd"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginUdd"
   ENTRY_OBJECT_CLASS_NAME "CorePluginUdd"
   WARNING_AS_ERROR
)

add_subdirectory (utests)
