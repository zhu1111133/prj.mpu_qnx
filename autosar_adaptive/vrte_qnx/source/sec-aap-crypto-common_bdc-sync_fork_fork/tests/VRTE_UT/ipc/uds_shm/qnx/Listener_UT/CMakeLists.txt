# @copyright 2023 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  IpcUdsShmListener_UT

  SOURCES
  Listener_UT.cpp
  stubs/StubAcceptHandler.cpp
  ${IPC_DIR}/src/uds_shm/qnx/ListenerImpl.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${IPC_DIR}/src/uds_shm/
  ${IPC_DIR}/src/uds_shm/qnx/

  DEFINES
  ${CMAKE_SYSTEM_NAME}
)
