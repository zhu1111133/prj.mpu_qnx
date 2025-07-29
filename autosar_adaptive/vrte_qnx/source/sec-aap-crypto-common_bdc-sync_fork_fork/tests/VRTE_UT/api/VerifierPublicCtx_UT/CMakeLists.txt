# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  VerifierPublicCtx_UT

  SOURCES
  VerifierPublicCtx_UT.cpp
  HashFunctionCtxStub.cpp
  HashFunctionCtxHandlerStub.cpp
  ErrorHandlerHashFunctionCtx.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp
  ${API_DIR}/src/VerifierPublicCtxImpl.cpp
  ${API_DIR}/src/VerifierPublicCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerVerifierPublicCtx.cpp

  LIBS
  api_crypto_primitive_id
  api_crypto_handler_common
  api_error_handler_common
  api_block_service
  api_digest_service
  api_signature_service
  api_signature
  api_crypto_object_handler
  api_io_interface
  api_ipc_connection_mock
)
