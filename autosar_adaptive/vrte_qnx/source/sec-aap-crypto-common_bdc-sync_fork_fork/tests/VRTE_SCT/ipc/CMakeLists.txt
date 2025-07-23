# @copyright 2023 DENSO CORPORATION. All rights reserved.

add_crypto_sct(
  TARGET
  sct_Ipc

  SOURCES
  Ipc_SCT.cpp
  ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/api/gtest_mocks/StubObjectAllocator.cpp

  INCLUDES
  ${CMAKE_SOURCE_DIR}/source/crypto_ipc/inc/

  LIBS
  crypto_client_ipc
  crypto_server_ipc

  NO_PARALLEL
)

if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
  add_crypto_sct(
    TARGET
    sct_IpcTimeout

    SOURCES
    linux/IpcTimeout_SCT.cpp
    ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/api/gtest_mocks/StubObjectAllocator.cpp

    INCLUDES
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/inc/

    LIBS
    crypto_client_ipc
    crypto_server_ipc

    NO_PARALLEL
  )

  add_crypto_sct(
    TARGET
    sct_IpcFailure

    SOURCES
    linux/IpcFailure_SCT.cpp
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/ConnectionId.cpp
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/linux/ListenerImpl.cpp
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/linux/AcceptHandler.cpp
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/linux/ConnectionServer.cpp
    ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/api/gtest_mocks/StubObjectAllocator.cpp

    INCLUDES
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/inc/
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/linux/
    ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/ipc/uds_shm/mocks/

    LIBS
    crypto_client_ipc

    NO_PARALLEL
  )
else()
  add_crypto_sct(
    TARGET
    sct_IpcTimeout

    SOURCES
    qnx/IpcTimeout_SCT.cpp
    ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/api/gtest_mocks/StubObjectAllocator.cpp

    INCLUDES
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/inc/

    LIBS
    crypto_client_ipc
    crypto_server_ipc

    NO_PARALLEL
  )

  add_crypto_sct(
    TARGET
    sct_IpcFailure

    SOURCES
    qnx/IpcFailure_SCT.cpp
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/ConnectionId.cpp
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/qnx/ListenerImpl.cpp
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/qnx/AcceptHandler.cpp
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/qnx/ConnectionServer.cpp
    ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/api/gtest_mocks/StubObjectAllocator.cpp

    INCLUDES
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/inc/
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/
    ${CMAKE_SOURCE_DIR}/source/crypto_ipc/src/uds_shm/qnx/
    ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/ipc/uds_shm/mocks/

    LIBS
    crypto_client_ipc

    DEFINES
    QNX

    NO_PARALLEL
  )
endif()
