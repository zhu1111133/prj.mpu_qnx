# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_routines_UT_mocks VERSION 0.1.0)

set (
   SOURCE_CPP
   dia_MockRoutineCtrlManager.cpp
   dia_MockRoutine.cpp
   dia_MockRoutineCtrlTimer.cpp
   dia_MockInitialize_routines.cpp
)

set (
   SOURCE_H
   dia_MockRoutineCtrlManager.h
   dia_MockRoutine.h
   dia_MockRoutineCtrlTimer.h
   interfaces/dia_IMockRoutineControlListener.h
   dia_MockInitialize_routines.h
)

add_library (${PROJECT_NAME} EXCLUDE_FROM_ALL ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME}
   PUBLIC
      GTest::gmock
   PRIVATE
      dia_ukernel
      dia_coreplugin_routines
      dia_coreplugin_engine
)
