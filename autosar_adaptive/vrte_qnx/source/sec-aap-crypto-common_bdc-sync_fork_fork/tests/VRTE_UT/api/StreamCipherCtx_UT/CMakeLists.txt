# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  StreamCipherCtx_UT

  SOURCES
  StreamCipherCtx_UT.cpp
  ${API_DIR}/src/StreamCipherCtxImpl.cpp
  ${API_DIR}/src/StreamCipherCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerStreamCipherCtx.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  LIBS
  api_crypto_primitive_id
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
  api_block_service
)
