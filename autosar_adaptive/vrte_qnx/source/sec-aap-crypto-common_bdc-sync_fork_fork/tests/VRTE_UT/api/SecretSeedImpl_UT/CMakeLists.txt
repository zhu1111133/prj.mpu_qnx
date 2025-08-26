# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  SecretSeedImpl_UT

  SOURCES
  SecretSeedImpl_UT.cpp
  ${API_DIR}/src/SecretSeedImpl.cpp
  ${API_DIR}/src/CryptoObjectHandler.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  LIBS
  api_ipc_connection_mock
  api_io_interface
  api_crypto_primitive_id
)
