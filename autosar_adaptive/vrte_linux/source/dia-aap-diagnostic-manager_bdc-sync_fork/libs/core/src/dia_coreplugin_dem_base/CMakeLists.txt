# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
project (dia_coreplugin_dem_base VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_dem_base.h
   dia_CorePluginDemBase.h
   dia_DemAgingStrategy.h
   dia_DemConfiguration.h
   dia_DemEngine.h
   dia_DemEngineManager.h
   dia_DemEventMemoryConfiguration.h
   dia_DemEventMemory.h
   dia_DemEventMemoryManager.h
   dia_DemEventRecordConfiguration.h
   dia_DemEventRecordData.h
   dia_DemEventRecord.h
   dia_DemEventRecordDebounceStrategy.h
   dia_DemEventRecordDebounceStrategy_CounterBased.h
   dia_DemEventRecordDebounceStrategy_CounterBased_Default.h
   dia_DemEventRecordDebounceStrategy_Default.h
   dia_DemEventRecordDebounceStrategy_TimerBased.h
   dia_DemEventRecordDebounceStrategy_TimerBased_Default.h
   dia_DemExtendedDataCollectionStrategy.h
   dia_DemExtendedDataConfiguration.h
   dia_DemExtendedData.h
   dia_DemExtendedDataCollectionStrategy.h
   dia_DemExtendedDataConfiguration.h
   dia_DemExtendedDataRecord.h
   dia_DemStatus.h
   dia_DemTestReport.h
   dia_DemFeatureToggle.h
   dia_dem_types.h
   dia_DemOperationCycle.h
   dia_DemOperationCycleManager.h
   dia_GeneralDemInformationHandler.h
   dia_IDem.h
   dia_IDemActions.h
   dia_IDemEventStatusListener.h
   dia_IDemEventMemoryListener.h
   dia_IDemListener.h
   dia_IDemOperationCycle.h
   dia_IDemOperationCycleManager.h
   dia_IDemOperationCycleListener.h
   dia_IDemPersistentObject.h
   dia_IDemEventMemoryPersistenceModule.h
   vd_diaglog_typedefs_basic.h
   vd_diaglog_typedefs.h
   dia_DemPersistenceManager.h
   dia_DemEventMemoryPersistenceModuleFile.h
   dia_DemSnapshotData.h
   dia_DemSnapshotDataCollectionStrategy.h
   dia_DemSnapshotDataConfiguraton.h
   dia_DemSnapshotDataRecord.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_dem_base.cpp
   dia_CorePluginDemBase.cpp
   dia_DemOperationCycle.cpp
   dia_DemOperationCycleManager.cpp
   dia_DemEngine.cpp
   dia_DemEngineManager.cpp
   dia_DemEventMemoryConfiguration.cpp
   dia_DemEventMemory.cpp
   dia_DemEventMemoryManager.cpp
   dia_DemEventRecordConfiguration.cpp
   dia_DemEventRecord.cpp
   dia_DemEventRecordDebounceStrategy_CounterBased_Default.cpp
   dia_DemEventRecordDebounceStrategy_Default.cpp
   dia_DemEventRecordDebounceStrategy_TimerBased_Default.cpp
   dia_DemExtendedData.cpp
   dia_DemExtendedDataRecord.cpp
   dia_DemPersistenceManager.cpp
   dia_DemEventMemoryPersistenceModuleFile.cpp
   dia_DemSnapshotData.cpp
   dia_DemStatus.cpp
   dia_DemTestReport.cpp
   dia_DemSnapshotDataRecord.cpp
   dia_GeneralDemInformationHandler.cpp
)

dia_declare_plugin_target (
   NAMESPACE "dem"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginDemBase"
   ENTRY_OBJECT_CLASS_NAME "CorePluginDemBase"
   DEPENDENCIES "dia_coreplugin_props" "dia_coreplugin_engine"
)

target_link_libraries (${PROJECT_NAME} PRIVATE dia_coreplugin_props dia_coreplugin_engine)

if (BUILD_TESTING)
   add_subdirectory (utests)
endif ()
