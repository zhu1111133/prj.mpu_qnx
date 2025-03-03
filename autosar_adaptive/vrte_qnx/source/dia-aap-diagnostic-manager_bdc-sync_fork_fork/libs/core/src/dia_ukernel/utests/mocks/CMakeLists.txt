# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_ukernel_UT_mocks VERSION 0.1.0)

set (
   SOURCE_H
   dia_MockAdapter.h
   dia_MockAdapterManager.h
   dia_MockAPIPosix.h
   dia_MockApplicationStateManager.h
   dia_MockConfigurationItem.h
   dia_MockConfigurationManager.h
   dia_MockConfigurationManagerRealMock.h
   dia_MockFactory.h
   dia_MockFactory_2.h
   dia_MockHashCalculator.h
   dia_MockInitialize_ukernel.h
   dia_MockInterfaceManager.h
   dia_MockMessage.h
   dia_MockMicroCore.h
   dia_MockMicroCoreRealMock.h
   dia_MockPlugin.h
   dia_MockPluginManager.h
   dia_MockPredicate.h
   dia_MockRandomGenerator.h
   dia_MockStringComposer.h
   dia_MockThreadMonitor.h
   dia_MockTimer.h
   dia_MockTimerFactory.h
   dia_MockTimerListener.h
   dia_SingletonMock.h
   dia_UTHelpers.h
)

set (
   SOURCE_CPP
   dia_MockAdapterManager.cpp
   dia_MockApplicationStateManager.cpp
   dia_MockConfigurationManager.cpp
   dia_MockConfigurationManagerRealMock.cpp
   dia_MockContextManager.cpp
   dia_MockFactory.cpp
   dia_MockFactory_2.cpp
   dia_MockHashCalculator.cpp
   dia_MockInitialize_ukernel.cpp
   dia_MockInterfaceManager.cpp
   dia_MockMicroCore.cpp
   dia_MockMicroCoreRealMock.cpp
   dia_MockPluginManager.cpp
   dia_MockRandomGenerator.cpp
   dia_MockStringComposer.cpp
   dia_MockThreadMonitor.cpp
)

add_library (${PROJECT_NAME} EXCLUDE_FROM_ALL ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME}
   PUBLIC
      GTest::gmock
   PRIVATE
      dia_ukernel
      dia_coreplugin_engine
)
