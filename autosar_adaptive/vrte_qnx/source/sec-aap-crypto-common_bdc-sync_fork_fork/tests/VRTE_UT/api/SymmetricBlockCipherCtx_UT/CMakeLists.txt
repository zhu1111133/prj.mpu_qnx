# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  SymmetricBlockCipherCtx_UT

  SOURCES
  SymmetricBlockCipherCtx_UT.cpp
  ${API_DIR}/src/SymmetricBlockCipherCtxImpl.cpp
  ${API_DIR}/src/SymmetricBlockCipherCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerBlockCipherCtx.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  LIBS
  api_crypto_primitive_id
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
  api_crypto_service
)
