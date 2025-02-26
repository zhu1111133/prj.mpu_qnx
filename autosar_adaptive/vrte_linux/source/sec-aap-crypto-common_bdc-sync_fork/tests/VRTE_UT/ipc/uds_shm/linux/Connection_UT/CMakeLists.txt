add_crypto_ut(
  TARGET
  IpcUdsShmConnection_UT

  SOURCES
  Connection_UT.cpp
  mocks/MockShm.cpp
  ${IPC_DIR}/src/uds_shm/linux/ConnectionImpl.cpp
  ${IPC_DIR}/src/uds_shm/linux/ConnectionClient.cpp
  ${IPC_DIR}/src/uds_shm/linux/ConnectionServer.cpp
  ${IPC_DIR}/src/uds_shm/ConnectionId.cpp

  INCLUDES
  mocks/
  ${MOCKS_DIR}
  ${IPC_DIR}/src/uds_shm
  ${IPC_DIR}/src/uds_shm/linux/

  DEFINES
  ${CMAKE_SYSTEM_NAME}

  LIBS
  ut_ipc_udsshm_mockpolleventlist
)
