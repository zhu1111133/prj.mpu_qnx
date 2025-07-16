# @copyright 2022 ROBERT BOSCH GMBH and DENSO CORPORATION. All rights reserved.

add_crypto_ut(
TARGET
IOInterface_UT

SOURCES
IOInterface_UT.cpp
${API_DIR}/src/IOInterfaceImpl.cpp
${API_DIR}/src/IOInterfaceHandler.cpp
${CMAKE_SOURCE_DIR}/tests/VRTE_UT/api/gtest_mocks/StubObjectAllocator.cpp
LIBS
api_ipc_connection_mock
)
