# @copyright 2023 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  IpcUdsShmConnectionId_UT

  SOURCES
  ConnectionId_UT.cpp
  ${IPC_DIR}/src/uds_shm/ConnectionId.cpp
  ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/api/gtest_mocks/StubObjectAllocator.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${IPC_DIR}/src/uds_shm

  DEFINES
  ${CMAKE_SYSTEM_NAME}
)
