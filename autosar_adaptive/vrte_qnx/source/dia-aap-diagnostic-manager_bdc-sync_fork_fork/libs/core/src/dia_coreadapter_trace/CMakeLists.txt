# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
project (dia_coreadapter_trace VERSION 0.1.0)

set (
   SOURCE_H
   dia_CoreAdapter_Trace.h
   dia_AdapterLoggerCustom.h
)

set (
   SOURCE_CPP
   dia_CoreAdapter_Trace.cpp
   dia_AdapterLoggerCustom.cpp
)

dia_declare_plugin_target (
   NAMESPACE "coreadapter_trace"
   ENTRY_CLASS_FILE_NAME "dia_CoreAdapter_Trace"
   ENTRY_OBJECT_CLASS_NAME "CoreAdapter_Trace"
   WARNING_AS_ERROR
)
