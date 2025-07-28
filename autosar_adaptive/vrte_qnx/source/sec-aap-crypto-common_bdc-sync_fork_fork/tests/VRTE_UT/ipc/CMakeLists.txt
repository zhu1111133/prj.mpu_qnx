# @copyright 2022 DENSO CORPORATION. All rights reserved.

set(IPC_DIR ${CMAKE_SOURCE_DIR}/source/crypto_ipc)

if (ENABLE_API_UT)
  add_subdirectory(ConnectionFactory_UT)
endif()

if (ENABLE_DAEMON_UT)
  add_subdirectory(ListenerFactory_UT)
endif()

add_subdirectory(CryptoProvidersIds_UT)
add_subdirectory(IpcCommonTypes_UT)
add_subdirectory(uds_shm)
