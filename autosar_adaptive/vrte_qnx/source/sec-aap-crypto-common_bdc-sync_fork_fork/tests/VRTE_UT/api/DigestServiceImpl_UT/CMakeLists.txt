# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  DigestServiceImpl_UT

  SOURCES
  DigestServiceImpl_UT.cpp
  ${API_DIR}/src/DigestServiceImpl.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  LIBS
  api_crypto_handler_common
  api_ipc_connection_mock
)
