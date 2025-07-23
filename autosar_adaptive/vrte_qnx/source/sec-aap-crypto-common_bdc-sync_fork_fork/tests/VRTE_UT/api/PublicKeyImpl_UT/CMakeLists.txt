# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  PublicKeyImpl_UT

  SOURCES
  PublicKeyImpl_UT.cpp
  ${API_DIR}/src/PublicKeyImpl.cpp
  ${API_DIR}/src/RestrictedUseObjectImpl.cpp
  ${API_DIR}/src/CryptoObjectHandler.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  LIBS
  api_ipc_connection_mock
  api_io_interface
  api_crypto_primitive_id
)
