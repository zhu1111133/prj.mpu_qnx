add_crypto_ut(
  TARGET
  IpcUdsShmShm_UT

  SOURCES
  Shm_UT.cpp
  ${IPC_DIR}/src/uds_shm/Shm.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${IPC_DIR}/src/uds_shm
  ${IPC_DIR}/src/uds_shm/linux

  DEFINES
  ${CMAKE_SYSTEM_NAME}
)
