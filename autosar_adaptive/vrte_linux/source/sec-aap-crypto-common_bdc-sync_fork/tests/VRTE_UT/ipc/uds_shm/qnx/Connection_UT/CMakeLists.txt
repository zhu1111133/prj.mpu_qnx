add_crypto_ut(
  TARGET
  IpcUdsShmConnection_UT

  SOURCES
  ConnectionServer_UT.cpp
  ConnectionClient_UT.cpp
  mocks/MockShm.cpp
  ${IPC_DIR}/src/uds_shm/qnx/ConnectionImpl.cpp
  ${IPC_DIR}/src/uds_shm/qnx/ConnectionClient.cpp
  ${IPC_DIR}/src/uds_shm/qnx/ConnectionServer.cpp
  ${IPC_DIR}/src/uds_shm/ConnectionId.cpp

  INCLUDES
  mocks/
  ${MOCKS_DIR}
  ${IPC_DIR}/src/uds_shm
  ${IPC_DIR}/src/uds_shm/qnx/

  DEFINES
  ${CMAKE_SYSTEM_NAME}
)
