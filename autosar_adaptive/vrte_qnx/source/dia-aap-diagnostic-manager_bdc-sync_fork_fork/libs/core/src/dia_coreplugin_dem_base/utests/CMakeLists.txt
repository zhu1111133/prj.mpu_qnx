# \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_dem_base_UT VERSION 0.1.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_UTVersionInfo_dem_base.cpp
   dia_UTDemEngine.cpp
   dia_UTDemEngine2.cpp
   dia_UTDemEngineManager.cpp
   dia_UTCorePluginDemBase.cpp
   dia_UTDemEventMemory.cpp
   dia_UTDemEventMemoryConfiguration.cpp
   dia_UTDemEventMemoryFSM.cpp
   dia_UTDemEventMemoryManager.cpp
   dia_UTDemEventMemoryManager_Config.cpp
   dia_UTDemEventMemoryManager_ConfigCreator.cpp
   dia_UTDemEventRecord.cpp
   dia_UTDemEventRecordData.cpp
   dia_UTDemEventRecordConfiguration.cpp
   dia_UTDemEventRecordDebounceStrategy_CounterBased.cpp
   dia_UTDemEventRecordDebounceStrategy_CounterBased_Default.cpp
   dia_UTDemEventRecordDebounceStrategy_Default.cpp
   dia_UTDemEventRecordDebounceStrategy_TimerBased_Default.cpp
   dia_UTDemExtendedData.cpp
   dia_UTDemExtendedDataConfiguration.cpp
   dia_UTDemExtendedDataRecord.cpp
   dia_UTDemOperationCycle.cpp
   dia_UTIDemOperationCycleListener.cpp
   dia_UTDemOperationCycleManager.cpp
   dia_UTDemSnapshotData.cpp
   dia_UTDemSnapshotDataConfiguration.cpp
   dia_UTDemSnapshotDataRecord.cpp
   dia_UTDemTestReport.cpp
   dia_UTGeneralDemInformationHandler.cpp
   dia_UTIDemEventMemoryListener.cpp
   dia_UTIDemEventStatusListener.cpp
   dia_UTIDemListener.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "dem"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginDemBase"
   ENTRY_OBJECT_CLASS_NAME "CorePluginDemBase"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_ukernel_UT_mocks
      dia_plugin_persistence
      dia_plugin_persistence_UT_mocks
      dia_coreplugin_dem_base
      dia_coreplugin_engine
      dia_coreplugin_dem_base_UT_mocks
      dia_coreplugin_props_UT_mocks
)

target_compile_definitions (
   ${PROJECT_NAME} 
   PUBLIC 
      DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1=1
)
