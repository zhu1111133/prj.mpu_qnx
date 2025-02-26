# \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_plugin_crypto_UT_mocks VERSION 0.1.0)

set (
   SOURCE_H
   dia_MockCryptoAdapter.h
   dia_MockCryptoContext.h
)

set (
   SOURCE_CPP
   dia_MockCryptoAdapter.cpp
)

add_library (${PROJECT_NAME} EXCLUDE_FROM_ALL ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME}
   PUBLIC
      GTest::gmock
   PRIVATE
      dia_plugin_crypto
      dia_ukernel
)
