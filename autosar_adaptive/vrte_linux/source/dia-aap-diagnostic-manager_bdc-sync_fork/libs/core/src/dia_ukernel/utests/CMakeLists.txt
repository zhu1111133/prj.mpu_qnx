# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_ukernel_UT VERSION 0.1.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_Test_main.cpp
   dia_UTActiveObject.cpp
   dia_UTAdapter.cpp
   dia_UTAdapterLogger.cpp
   dia_UTAdapterLoggerDefault.cpp
   dia_UTAdapterManager.cpp
   dia_UTApplicationStateManager.cpp
   dia_UTApplicationState.cpp
   dia_UTApplicationStateManagementAdapterDefault.cpp
   dia_UTByteBuffer.cpp
   dia_UTCondVar.cpp
   dia_UTConfiguration.cpp
   dia_UTConfigurationItem.cpp
   dia_UTConfigurationItemData.cpp
   dia_UTConfigurationManager.cpp
   dia_UTContextManager.cpp
   dia_UTContextManagerFSM.cpp
   dia_UTEngineering.cpp
   dia_UTEvent.cpp
   dia_UTEventHandler.cpp
   dia_UTFactory.cpp
   dia_UTFile.cpp
   dia_UTFileDir.cpp
   dia_UTFitnessFunction.cpp
   dia_UTFitnessFunctionShutdown.cpp
   dia_UTFitnessFunctionStartup.cpp
   dia_UTFitnessFunctionUdsRequest.cpp
   dia_UTFitnessReport.cpp
   dia_UTFunctor.cpp
   dia_UTHashCalculator.cpp
   dia_UTInterfaceManager.cpp
   dia_UTListener.cpp
   dia_UTLogger.cpp
   dia_UTLock.cpp
   dia_UTLockScope.cpp
   dia_UTMessage.cpp
   dia_UTMeasurement.cpp
   dia_UTMeasurementCCR.cpp
   dia_UTMeasurementSysTime.cpp
   dia_UTMessageHandler.cpp
   dia_UTMeteringPoint.cpp
   dia_UTManager.cpp
   dia_UTMicroCore.cpp
   dia_UTMockMicroCore.cpp
   dia_UTNotifier.cpp
   dia_UTObjectWithUID.cpp
   dia_UTPlugin.cpp
   dia_UTPluginManager.cpp
   dia_UTPluginManifest.cpp
   dia_UTProfiler.cpp
   dia_UTRandomGenerator.cpp
   dia_UTRingbuffer.cpp
   dia_UTPredicate.cpp
   dia_UTQueue.cpp
   dia_UTRefCounter.cpp
   dia_UTServiceDetail.cpp
   dia_UTSetCoreAffinity.cpp
   dia_UTThread.cpp
   dia_UTThreadMonitor.cpp
   dia_UTTimer.cpp
   dia_UTUtilities.cpp
   dia_UTSHA1.cpp
   dia_UTVersion.cpp
   dia_UTVersionInfo_ukernel.cpp
   dia_UTAPIPosix.cpp
   dia_UTStringComposer.cpp
   dia_UTUCoreFSM.cpp
   dia_UTCore.cpp
   dia_UTIApplicationStateListener.cpp
   dia_UTITimerListener.cpp
)

add_executable (${PROJECT_NAME} ${SOURCE_CPP})
add_test (NAME ${PROJECT_NAME} COMMAND ${PROJECT_NAME})

target_link_libraries (
   ${PROJECT_NAME}
   PUBLIC
   GTest::gtest_main
   dia_ukernel
   dia_ukernel_UT_mocks
)

if (BUILD_COVERAGE STREQUAL "ctc")
   include(vrteb_instrument_ctc)
   vrteb_instrument_ctc(
      TARGETS ${PROJECT_NAME}
      SYM "_allInOne"
      VERBOSE False
   )
   target_link_libraries (${PROJECT_NAME} PRIVATE ctchota)
endif ()