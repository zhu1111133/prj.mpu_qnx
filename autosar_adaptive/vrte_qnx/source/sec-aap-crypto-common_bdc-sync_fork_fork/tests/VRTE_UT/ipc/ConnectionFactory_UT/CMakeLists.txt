# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  IpcConnectionFactory_UT

  SOURCES
  ConnectionFactory_UT.cpp
  mocks/MockConnectionClient.cpp
  mocks/StubConnectionImpl.cpp
  mocks/StubSyscallerImpl.cpp
  ${IPC_DIR}/src/ConnectionFactory.cpp
  #${IPC_DIR}/src/uds_shm/linux/ConnectionClient.cpp
  mocks/StubAclImpl.cpp
  ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/api/gtest_mocks/StubObjectAllocator.cpp

  INCLUDES
  mocks
  ${IPC_DIR}/src/uds_shm
  ${IPC_DIR}/src/uds_shm/linux/
  ${IPC_DIR}/src/uds_shm/qnx/
)
