# @copyright 2023 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  IpcUdsShmPollEventList_UT

  SOURCES
  PollEventList_UT.cpp
  ${IPC_DIR}/src/uds_shm/linux/PollEventList.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${IPC_DIR}/src/uds_shm
  ${IPC_DIR}/src/uds_shm/linux
)
