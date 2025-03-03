# \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_ecureset_UT_mocks VERSION 0.1.0)

set (
   SOURCE_CPP
   dia_MockInitialize_ecureset.cpp
   dia_MockEcuResetManager.cpp
   dia_MockEcuResetStrategy.cpp
)

set (
   SOURCE_H
   dia_MockInitialize_ecureset.h
   dia_MockEcuResetManager.h
   dia_MockEcuResetStrategy.h
   interfaces/dia_IMockEcuResetListener.h
)

add_library (${PROJECT_NAME} STATIC ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME}
   GTest::gmock
   dia_ukernel
   dia_coreplugin_ecureset
   dia_coreplugin_engine
)
