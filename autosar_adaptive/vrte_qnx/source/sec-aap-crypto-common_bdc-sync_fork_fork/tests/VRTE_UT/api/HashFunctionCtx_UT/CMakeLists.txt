# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  HashFunctionCtx_UT

  SOURCES
  HashFunctionCtx_UT.cpp
  ${API_DIR}/src/HashFunctionCtxImpl.cpp
  ${API_DIR}/src/HashFunctionCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerHashFunctionCtx.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  LIBS
  api_crypto_primitive_id
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
  api_extension_service
  api_digest_service
)
