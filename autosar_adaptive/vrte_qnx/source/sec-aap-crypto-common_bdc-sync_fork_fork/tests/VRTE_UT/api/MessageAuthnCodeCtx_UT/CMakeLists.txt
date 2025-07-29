# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  MessageAuthnCodeCtx_UT

  SOURCES
  MessageAuthnCodeCtx_UT.cpp
  ${API_DIR}/src/MessageAuthnCodeCtxImpl.cpp
  ${API_DIR}/src/MessageAuthnCodeCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerMessageAuthnCodeCtx.cpp
  ${API_DIR}/src/ObjectAllocator.cpp


  LIBS
  api_crypto_primitive_id
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
  api_digest_service
  api_signature
  api_crypto_object_handler
  api_io_interface

  WITH_OBJECT_ALLOCATOR
)
