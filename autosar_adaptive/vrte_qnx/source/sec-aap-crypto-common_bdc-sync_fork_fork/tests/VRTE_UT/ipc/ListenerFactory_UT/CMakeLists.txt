# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  IpcListenerFactory_UT

  SOURCES
  ListenerFactory_UT.cpp
  mocks/StubSyscallerImpl.cpp
  mocks/StubAcceptHandler.cpp
  mocks/StubPollEventList.cpp
  mocks/MockListenerImpl.cpp
  ${IPC_DIR}/src/ListenerFactory.cpp
  mocks/StubAclImpl.cpp

  INCLUDES
  mocks
  ${IPC_DIR}/src/uds_shm
  ${IPC_DIR}/src/uds_shm/linux/
  ${IPC_DIR}/src/uds_shm/qnx/
)
