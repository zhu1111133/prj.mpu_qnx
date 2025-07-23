# @copyright 2023 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  IpcUdsShmAcceptHandler_UT

  SOURCES
  AcceptHandler_UT.cpp
  mocks/MockConnectionServer.cpp
  mocks/StubConnectionImpl.cpp
  ${IPC_DIR}/src/uds_shm/qnx/AcceptHandler.cpp
  ${IPC_DIR}/src/uds_shm/ConnectionId.cpp

  INCLUDES
  ${MOCKS_DIR}
  mocks
  ${IPC_DIR}/src/uds_shm/
  ${IPC_DIR}/src/uds_shm/qnx/

  DEFINES
  ${CMAKE_SYSTEM_NAME}
)
