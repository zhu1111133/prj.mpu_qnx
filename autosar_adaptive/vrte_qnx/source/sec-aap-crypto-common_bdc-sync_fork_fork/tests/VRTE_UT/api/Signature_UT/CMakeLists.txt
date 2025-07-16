# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  Signature_UT

  SOURCES
  Signature_UT.cpp
  ${API_DIR}/src/SignatureImpl.cpp
  ${API_DIR}/src/CryptoObjectHandler.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  INCLUDES
  ${MOCKS_DIR}

  LIBS
  api_crypto_primitive_id
  api_ipc_connection_mock
  api_io_interface
)
