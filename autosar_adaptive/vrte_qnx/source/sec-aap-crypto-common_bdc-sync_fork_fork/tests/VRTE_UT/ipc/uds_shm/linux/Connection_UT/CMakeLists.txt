# @copyright 2023 DENSO CORPORATION. All rights reserved.

if (ENABLE_API_UT)
  add_crypto_ut(
    TARGET
    IpcUdsShmConnectionClient_UT

    SOURCES
    ConnectionClient_UT.cpp
    ${MOCKS_DIR}/MockShm.cpp
    ${IPC_DIR}/src/uds_shm/linux/ConnectionImpl.cpp
    ${IPC_DIR}/src/uds_shm/linux/ConnectionClient.cpp
    ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/api/gtest_mocks/StubObjectAllocator.cpp

    INCLUDES
    mocks/
    ${MOCKS_DIR}
    ${IPC_DIR}/src/uds_shm
    ${IPC_DIR}/src/uds_shm/linux/

    DEFINES
    ${CMAKE_SYSTEM_NAME}
  )
endif()

if (ENABLE_DAEMON_UT)
  add_crypto_ut(
    TARGET
    IpcUdsShmConnectionServer_UT

    SOURCES
    ConnectionServer_UT.cpp
    ${MOCKS_DIR}/MockShm.cpp
    ${IPC_DIR}/src/uds_shm/linux/ConnectionImpl.cpp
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
endif()
