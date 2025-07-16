# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_ukernel_UT VERSION 0.1.0)

if(NOT TARGET dia_ucore_uts)
   add_custom_target(dia_ucore_uts)
endif()

add_subdirectory(mocks)

set (
   SOURCE_CPP
   dia_Test_main.cpp
   dia_UTActiveObject.cpp
   dia_UTAdapter.cpp
   dia_UTAdapterLogger.cpp
   dia_UTAdapterLoggerContextBased.cpp
   dia_UTAdapterLoggerDefault.cpp
   dia_UTAdapterManager.cpp
   dia_UTAnyType.cpp
   dia_UTAPIPosix.cpp
   dia_UTAPIPosixNoInstance.cpp
   dia_UTApplicationState.cpp
   dia_UTApplicationStateManagementAdapterDefault.cpp
   dia_UTApplicationStateManager.cpp
   dia_UTByteBuffer.cpp
   dia_UTCondVar.cpp
   dia_UTConfiguration.cpp
   dia_UTConfigurationItem.cpp
   dia_UTConfigurationItemData.cpp
   dia_UTConfigurationManager.cpp
   dia_UTContextManager.cpp
   dia_UTContextManagerFSM.cpp
   dia_UTCore.cpp
   dia_UTDemangle.cpp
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
   dia_UTIApplicationStateListener.cpp
   dia_UTInterfaceManager.cpp
   dia_UTITimerListener.cpp
   dia_UTListener.cpp
   dia_UTLock.cpp
   dia_UTLockScope.cpp
   dia_UTLogContext.cpp
   dia_UTLogger.cpp
   dia_UTLogLevel.cpp
   dia_UTManager.cpp
   dia_UTMeasurement.cpp
   dia_UTMeasurementCcr.cpp
   dia_UTMeasurementSysTime.cpp
   dia_UTMeasurementTimes.cpp
   dia_UTMessage.cpp
   dia_UTMessageHandler.cpp
   dia_UTMeteringPoint.cpp
   dia_UTMicroCore.cpp
   dia_UTMockMicroCore.cpp
   dia_UTNotifier.cpp
   dia_UTObjectWithUID.cpp
   dia_UTPlugin.cpp
   dia_UTPluginManager.cpp
   dia_UTPluginManifest.cpp
   dia_UTPredicate.cpp
   dia_UTProfiler.cpp
   dia_UTQueue.cpp
   dia_UTRandomGenerator.cpp
   dia_UTRefCounter.cpp
   dia_UTRingbuffer.cpp
   dia_UTServiceDetail.cpp
   dia_UTSetCoreAffinity.cpp
   dia_UTSHA1.cpp
   dia_UTSingleton.cpp
   dia_UTStringComposer.cpp
   dia_UTThread.cpp
   dia_UTThreadInfo.cpp
   dia_UTThreadMonitor.cpp
   dia_UTThreadMonitorNoMock.cpp
   dia_UTTimer.cpp
   dia_UTUCoreFSM.cpp
   dia_UTUtilities.cpp
   dia_UTVersion.cpp
   dia_UTVersionInfo_ukernel.cpp
)

add_executable (${PROJECT_NAME} EXCLUDE_FROM_ALL ${SOURCE_CPP})
add_dependencies (dia_ucore_uts ${PROJECT_NAME})
add_test (NAME ${PROJECT_NAME} COMMAND ${PROJECT_NAME})

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      GTest::gtest_main
      dia_ukernel
      dia_ukernel_UT_mocks
      dia_coreplugin_engine
)

# Treat warnings as errors
# target_compile_options(${PROJECT_NAME} PRIVATE
#    "$<${COMPILER_SUPPORTS_WERROR}:-Werror>"
# )

coverage_ctc_instrument_target(${PROJECT_NAME})
