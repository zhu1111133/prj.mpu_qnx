# \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_ukernel_UT_mocks VERSION 0.1.0)

set (
   SOURCE_H
   dia_MockApplicationStateManager.h
   dia_MockAdapter.h
   dia_MockAPIPosix.h
   dia_MockFactory.h
   dia_MockHashCalculator.h
   dia_MockInitialize_ukernel.h
   dia_MockRandomGenerator.h
   dia_MockStringComposer.h
   dia_MockThreadMonitor.h
   dia_MockTimer.h
   dia_MockTimerListener.h
   dia_MockPluginManager.h
   dia_MockPlugin.h
   dia_MockPredicate.h
   dia_MockInterfaceManager.h
   dia_UTHelpers.h
   dia_MockMicroCore.h
)

set (
   SOURCE_CPP
   dia_MockAdapterManager.cpp
   dia_MockApplicationStateManager.cpp
   dia_MockConfigurationManager.cpp
   dia_MockContextManager.cpp
   dia_MockFactory.cpp
   dia_MockHashCalculator.cpp
   dia_MockInitialize_ukernel.cpp
   dia_MockRandomGenerator.cpp
   dia_MockStringComposer.cpp
   dia_MockThreadMonitor.cpp
   dia_MockPluginManager.cpp
   dia_MockInterfaceManager.cpp
   dia_MockMicroCore.cpp
)

add_library (${PROJECT_NAME} STATIC ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME} 
   GTest::gmock 
   dia_ukernel 
   dia_coreplugin_engine
)