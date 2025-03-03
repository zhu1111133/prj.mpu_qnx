# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
project (dia_coreadapter_app_state_management VERSION 0.1.0)

set (
   SOURCE_H
   dia_CoreAdapter_AppStateManagement.h
   dia_ApplicationStateManagementAdapterImpl.h
)
set (
   SOURCE_CPP
   dia_CoreAdapter_AppStateManagement.cpp
   dia_ApplicationStateManagementAdapterImpl.cpp
)

dia_declare_plugin_target (
   NAMESPACE "adapter_app_state_management"
   ENTRY_CLASS_FILE_NAME "dia_CoreAdapter_AppStateManagement"
   ENTRY_OBJECT_CLASS_NAME "CoreAdapter_AppStateManagement"
   WARNING_AS_ERROR
)
