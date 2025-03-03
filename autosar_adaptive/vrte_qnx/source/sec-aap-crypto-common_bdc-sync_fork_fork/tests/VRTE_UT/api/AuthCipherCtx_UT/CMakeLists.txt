# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  AuthCipherCtx_UT

  SOURCES
  AuthCipherCtx_UT.cpp
  ${API_DIR}/src/AuthCipherCtxImpl.cpp
  ${API_DIR}/src/AuthCipherCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerAuthCipher.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp


  INCLUDES
  ${MOCKS_DIR}

  LIBS
  api_crypto_primitive_id
  api_crypto_handler_common
  api_error_handler_common
  api_block_service
  api_digest_service
  api_ipc_connection_mock
)
