# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_dem_base_UT_mocks VERSION 0.1.0)

set (
   SOURCE_CPP
   dia_DemSnapshotDataCollectionStrategyFake.cpp
   dia_MockDemEngine.cpp
   dia_MockDemEngineManager.cpp
   dia_MockDemEventMemory.cpp
   dia_MockDemEventMemoryManager.cpp
   dia_MockDemOperationCycleManager.cpp
   dia_MockInitialize_dem.cpp
)

set (
   SOURCE_H
   dia_DemSnapshotDataCollectionStrategyFake.h
   dia_MockCorePluginDemBase.h
   dia_MockDemEngine.h
   dia_MockDemEngineManager.h
   dia_MockDemEventMemoryConfiguration.h
   dia_MockDemEventMemory.h
   dia_MockDemEventMemoryManager.h
   dia_MockDemEventRecordConfiguration.h
   dia_MockDemEventRecordDebounceStrategy.h
   dia_MockDemEventRecord.h
   dia_MockDemExtendedDataCollectionStrategy.h
   dia_MockDemMessage.h
   dia_MockDemOperationCycle.h
   dia_MockDemOperationCycleManager.h
   dia_MockDemSnapshotDataCollectionStrategy.h
   dia_MockDemTestReport.h
   dia_MockInitialize_dem.h

   interfaces/dia_MockIDem.h
   interfaces/dia_IMockDemEventStatusListener.h
   interfaces/dia_IMockDemEventMemoryListener.h
   interfaces/dia_IMockDemListener.h
   interfaces/dia_IMockDemOperationCycleListener.h
   matchers/dia_MatcherSnapshotDataTriggersEq.h
)

add_library (${PROJECT_NAME} EXCLUDE_FROM_ALL ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME}
   PUBLIC
      GTest::gmock
   PRIVATE
      dia_ukernel
      dia_plugin_persistence
      dia_coreplugin_dem_base
      dia_coreplugin_engine
)
