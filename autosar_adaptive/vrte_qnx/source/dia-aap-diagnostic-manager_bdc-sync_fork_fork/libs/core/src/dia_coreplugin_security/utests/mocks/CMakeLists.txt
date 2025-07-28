# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_security_UT_mocks VERSION 0.1.0)

set (
   SOURCE_H
   dia_MockSecurityTimer.h
   dia_MockSecurityLevel.h
   dia_MockSecurityManager.h
   interfaces/dia_IMockSecurity.h
   interfaces/dia_IMockSecurityListener.h
   interfaces/dia_IMockSecurityListener.h
   dia_MockInitialize_security.h
)

set (
   SOURCE_CPP
   dia_MockSecurityTimer.cpp
   dia_MockSecurityLevel.cpp
   dia_MockSecurityManager.cpp
   dia_MockInitialize_security.cpp
)

add_library (${PROJECT_NAME} EXCLUDE_FROM_ALL ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME}
   PUBLIC
      GTest::gmock
   PRIVATE
      dia_coreplugin_security
      dia_coreplugin_engine
      dia_plugin_persistence
      dia_ukernel
)
