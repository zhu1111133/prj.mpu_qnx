# @copyright 2023 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  IpcUdsShmListener_UT

  SOURCES
  Listener_UT.cpp
  stubs/StubAcceptHandler.cpp
  ${IPC_DIR}/src/uds_shm/linux/ListenerImpl.cpp

  INCLUDES
  ${IPC_DIR}/src/uds_shm/linux/

  DEFINES
  ${CMAKE_SYSTEM_NAME}

  LIBS
  ut_ipc_udsshm_mockpolleventlist
)
