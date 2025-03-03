# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_ukernel VERSION 0.1.0)

set (
   SOURCE_H
   # moved logger module to 1st position to avoid/resolve static initialization issues
   dia_Logger.h
   dia_LogContext.h
   dia_ActiveObject.h
   dia_Adapter.h
   dia_AdapterLogger.h
   dia_AdapterLoggerContextBased.h
   dia_AdapterLoggerDefault.h
   dia_AdapterManager.h
   dia_AnyType.h
   dia_APIPosix.h
   dia_ApplicationState.h
   dia_ApplicationStateManagementAdapter.h
   dia_ApplicationStateManagementAdapterDefault.h
   dia_ApplicationStateManager.h
   dia_ByteBuffer.h
   dia_CondVar.h
   dia_Configuration.h
   dia_ConfigurationItem.h
   dia_ConfigurationItemData.h
   dia_ConfigurationItemTree.h
   dia_ConfigurationManager.h
   dia_ConfigurationParser.h
   dia_ContextManager.h
   dia_ContextManagerTypes.h
   dia_core_macros.h
   dia_core_types.h
   dia_core.h
   dia_Demangle.h
   dia_Engineering.h
   dia_error.h
   dia_Event.h
   dia_EventHandler.h
   dia_EventId.h
   dia_Factory.h
   dia_File.h
   dia_FileDir.h
   dia_FitnessFunction.h
   dia_FitnessFunctionShutdown.h
   dia_FitnessFunctionStartup.h
   dia_FitnessFunctionUdsRequest.h
   dia_FitnessParameter.h
   dia_FitnessParameterListener.h
   dia_FitnessReport.h
   dia_Functor.h
   dia_HashCalculator.h
   dia_IActivatable.h
   dia_IApplicationStateListener.h
   dia_InterfaceManager.h
   dia_ISingletonSetupAndTearDown.h
   dia_ITimerFactory.h
   dia_ITimerListener.h
   dia_Listener.h
   dia_Lock.h
   dia_LockScope.h
   dia_LogLevel.h
   dia_Manager.h
   dia_Measurement.h
   dia_MeasurementCcr.h
   dia_MeasurementSysTime.h
   dia_MeasurementTimes.h
   dia_Message.h
   dia_MessageHandler.h
   dia_MetaInfo.h
   dia_MeteringPoint.h
   dia_MicroCore.h
   dia_Notifier.h
   dia_Object.h
   dia_ObjectWithUID.h
   dia_Plugin.h
   dia_PluginManager.h
   dia_PluginManifest.h
   dia_PluginState.h
   dia_Predicate.h
   dia_Profiler.h
   dia_ProfilerConfiguration.h
   dia_ProfilerTypes.h
   dia_Queue.h
   dia_RandomGenerator.h
   dia_RefCounter.h
   dia_Ringbuffer.h
   dia_SetCoreAffinity.h
   dia_ServiceDetail.h
   dia_SHA1.h
   dia_Singleton.h
   dia_StringComposer.h
   dia_Thread.h
   dia_ThreadInfo.h
   dia_ThreadMonitor.h
   dia_Timer.h
   dia_TimerFactory.h
   dia_Timestamp.h
   dia_trace.h
   dia_TraceConfigManagerParameters.h
   dia_traceMacro.h
   dia_traceMacroCtc.h
   dia_types.h
   dia_utilities.h
   dia_Version.h
   VersionInfo_Libdia_ukernel.h
)

set (
   SOURCE_CPP
   # moved logger module to 1st position to avoid/resolve static initialization issues
   dia_Logger.cpp
   dia_ActiveObject.cpp
   dia_Adapter.cpp
   dia_AdapterLogger.cpp
   dia_AdapterLoggerDefault.cpp
   dia_AdapterManager.cpp
   dia_APIPosix.cpp
   dia_ApplicationState.cpp
   dia_ApplicationStateManagementAdapterDefault.cpp
   dia_ApplicationStateManager.cpp
   dia_ByteBuffer.cpp
   dia_CondVar.cpp
   dia_Configuration.cpp
   dia_ConfigurationItem.cpp
   dia_ConfigurationItemData.cpp
   dia_ConfigurationManager.cpp
   dia_ContextManager.cpp
   dia_ContextManagerTypes.cpp
   dia_Demangle.cpp
   dia_Engineering.cpp
   dia_Event.cpp
   dia_EventHandler.cpp
   dia_EventId.cpp
   dia_Factory.cpp
   dia_File.cpp
   dia_FileDir.cpp
   dia_FitnessFunction.cpp
   dia_FitnessFunctionShutdown.cpp
   dia_FitnessFunctionStartup.cpp
   dia_FitnessFunctionUdsRequest.cpp
   dia_FitnessParameter.cpp
   dia_FitnessParameterListener.cpp
   dia_FitnessReport.cpp
   dia_HashCalculator.cpp
   dia_InterfaceManager.cpp
   dia_Lock.cpp
   dia_LockScope.cpp
   dia_LogLevel.cpp
   dia_Measurement.cpp
   dia_MeasurementCcr.cpp
   dia_MeasurementTimes.cpp
   dia_Message.cpp
   dia_MessageHandler.cpp
   dia_MetaInfo.cpp
   dia_MeteringPoint.cpp
   dia_MicroCore.cpp
   dia_Notifier.cpp
   dia_ObjectWithUID.cpp
   dia_Plugin.cpp
   dia_PluginManager.cpp
   dia_PluginManifest.cpp
   dia_Predicate.cpp
   dia_Profiler.cpp
   dia_ProfilerConfiguration.cpp
   dia_ProfilerTypes.cpp
   dia_RandomGenerator.cpp
   dia_RefCounter.cpp
   dia_SetCoreAffinity.cpp
   dia_ServiceDetail.cpp
   dia_SetCoreAffinity.cpp
   dia_SHA1.cpp
   dia_StringComposer.cpp
   dia_ThreadInfo.cpp
   dia_ThreadMonitor.cpp
   dia_Timer.cpp
   dia_Timestamp.cpp
   dia_trace.cpp
   dia_TraceConfigManagerParameters.cpp
   dia_utilities.cpp
   dia_Version.cpp
   VersionInfo_Libdia_ukernel.cpp
)

set (SOURCE_H_PRIVATE dia_FeatureToggle.h)

set (
   SOURCE_FSM
   dia_ContextManagerFSM.fsm "--use-enum-classes --use-std-containers --use-unique-ptr --trace_callbacks --optimize-coverage"
   dia_uCoreFSM.fsm "--trace_callbacks --optimize-coverage"
)

set_project_install_vars ()

# only needed within uCore since it is not a plugin/adapter (no cmake wrapper used)
fsm_generator (
   INPUT  ${SOURCE_FSM}
)

add_library (${PROJECT_NAME} ${SOURCE_CPP} ${SOURCE_H} ${SOURCE_H_PRIVATE})

# only needed within uCore since it is not a plugin/adapter (no cmake wrapper used)
if (TARGET ${PROJECT_NAME}_FSMFiles)
   add_dependencies (${PROJECT_NAME} ${PROJECT_NAME}_FSMFiles)
endif ()

# Treat warnings as errors
target_compile_options (
   ${PROJECT_NAME} PRIVATE "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
)
target_include_directories (
   ${PROJECT_NAME} PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
                          "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}>"
                          "$<INSTALL_INTERFACE:${PROJECT_INSTALL_INCLUDEDIR}>"
)

set (THREADS_PREFER_PTHREAD_FLAG ON)
find_package (Threads REQUIRED)

if (NOT CMAKE_SYSTEM_NAME STREQUAL "QNX")
   find_library (LIBRT NAMES rt REQUIRED)
endif ()

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      Threads::Threads
      "$<$<PLATFORM_ID:QNX>:socket>"
      "$<$<PLATFORM_ID:Linux>:${LIBRT}>"
      "$<$<PLATFORM_ID:Linux>:${CMAKE_DL_LIBS}>"
)

coverage_ctc_instrument_target(${PROJECT_NAME})

target_link_options (${PROJECT_NAME} INTERFACE "-Wl,--no-as-needed")

if (SDK_INSTALL)
   set_target_properties (
      ${PROJECT_NAME} PROPERTIES PUBLIC_HEADER "${SOURCE_H}" OUTPUT_NAME ${PROJECT_NAME}
   )
endif ()

if (SDK_INSTALL)
   install (
      TARGETS ${PROJECT_NAME}
      EXPORT ${PROJECT_NAME}Targets
      LIBRARY DESTINATION ${PROJECT_INSTALL_LIBDIR}
      PUBLIC_HEADER DESTINATION ${PROJECT_INSTALL_INCLUDEDIR}
   )
   install (
      EXPORT ${PROJECT_NAME}Targets
      FILE ${PROJECT_NAME}Targets.cmake
      DESTINATION ${PROJECT_INSTALL_CMAKEDIR}/cmake/
   )
else ()
   install (
      TARGETS ${PROJECT_NAME}
      LIBRARY DESTINATION ${PROJECT_INSTALL_LIBDIR}
   )
endif ()

make_git_metadata_available_in_cxx ()

add_subdirectory (utests)
