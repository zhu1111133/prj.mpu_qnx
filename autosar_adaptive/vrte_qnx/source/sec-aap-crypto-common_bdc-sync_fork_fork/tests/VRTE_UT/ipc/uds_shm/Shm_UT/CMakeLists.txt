# @copyright 2022 DENSO CORPORATION. All rights reserved.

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
  ${IPC_DIR}/src/uds_shm/common

  DEFINES
  ${CMAKE_SYSTEM_NAME}
)
