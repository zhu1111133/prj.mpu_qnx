add_crypto_ut(
  TARGET
  IpcUdsShmConnectionId_UT

  SOURCES
  ConnectionId_UT.cpp
  ${IPC_DIR}/src/uds_shm/ConnectionId.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${IPC_DIR}/src/uds_shm

  DEFINES
  ${CMAKE_SYSTEM_NAME}
)
