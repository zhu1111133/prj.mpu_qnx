# @copyright 2023 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  IpcUdsShmAcceptHandler_UT

  SOURCES
  AcceptHandler_UT.cpp
  mocks/MockConnectionServer.cpp
  mocks/StubConnectionImpl.cpp
  ${IPC_DIR}/src/uds_shm/linux/AcceptHandler.cpp
  ${IPC_DIR}/src/uds_shm/ConnectionId.cpp

  INCLUDES
  mocks
  ${IPC_DIR}/src/uds_shm/linux/

  DEFINES
  ${CMAKE_SYSTEM_NAME}

  LIBS
  ut_ipc_udsshm_mockpolleventlist
)
