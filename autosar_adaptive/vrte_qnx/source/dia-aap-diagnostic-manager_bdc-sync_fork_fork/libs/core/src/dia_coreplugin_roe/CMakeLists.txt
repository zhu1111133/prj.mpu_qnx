# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
project (dia_coreplugin_roe VERSION 0.0.1)

set (
   SOURCE_H
   dia_CorePluginRoe.h
   dia_DefaultCollectionStrategyDID.h
   dia_ResponseOnEventConfiguration.h
   dia_ResponseOnEventDIDScheduler.h
   dia_ResponseOnEventManager.h
   dia_ResponseOnEventScheduler.h
   dia_ResponseOnEventTimer.h
   dia_ResponseOnEventTypes.h
   dia_ROEChangeOfDataIdentifierEvent.h
   dia_ROECollectionStrategyDID.h
   dia_ServiceHandlerResponseOnEvent.h
)

set (
   SOURCE_H_PRIVATE

)

set (
   SOURCE_CPP
   dia_CorePluginRoe.cpp
   dia_DefaultCollectionStrategyDID.cpp
   dia_ResponseOnEventDIDScheduler.cpp
   dia_ResponseOnEventManager.cpp
   dia_ResponseOnEventScheduler.cpp
   dia_ResponseOnEventTimer.cpp
   dia_ROEChangeOfDataIdentifierEvent.cpp
   dia_ROECollectionStrategyDID.cpp
   dia_ServiceHandlerResponseOnEvent.cpp
)

set (
  SOURCE_FSM
  dia_ResponseOnEventSchedulerFSM.fsm "--use-enum-classes --trace_callbacks --optimize-coverage"
)

dia_declare_plugin_target (
   NAMESPACE "roe"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginRoe"
   ENTRY_OBJECT_CLASS_NAME "CorePluginRoe"
   DEPENDENCIES "dia_coreplugin_props" "dia_coreplugin_engine" "dia_plugin_persistence"
)

target_link_libraries (${PROJECT_NAME} PRIVATE dia_coreplugin_doip dia_coreplugin_props dia_coreplugin_engine dia_plugin_persistence dia_coreplugin_security)

add_subdirectory (utests)
