# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  SignerPrivateCtx_UT

  SOURCES
  SignerPrivateCtx_UT.cpp
  ${API_DIR}/src/SignerPrivateCtxImpl.cpp
  ${API_DIR}/src/SignerPrivateCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerSignerPrivateCtx.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp


  LIBS
  api_crypto_primitive_id
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
  api_crypto_object_handler
  api_io_interface
  api_signature
  api_signature_service
  api_digest_service
  api_hash_function_ctx
)
