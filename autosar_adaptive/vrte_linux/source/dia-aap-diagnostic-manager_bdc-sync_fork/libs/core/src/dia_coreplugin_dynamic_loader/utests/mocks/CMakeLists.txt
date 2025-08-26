# \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_dynamic_loader_UT_mocks VERSION 0.1.0)

set (
   SOURCE_CPP
   dia_MockDynamicLoaderManager.cpp
)

set (
   SOURCE_H
   dia_MockCorePluginDynamicLoader.h
   dia_MockDynamicLoaderManager.h
   dia_MockDynamicLoaderModule.h
   dia_MockInitialize_DynamicLoader.h
)

add_library (${PROJECT_NAME} STATIC ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME}
   GTest::gmock
   dia_ukernel
   dia_coreplugin_dynamic_loader
)
