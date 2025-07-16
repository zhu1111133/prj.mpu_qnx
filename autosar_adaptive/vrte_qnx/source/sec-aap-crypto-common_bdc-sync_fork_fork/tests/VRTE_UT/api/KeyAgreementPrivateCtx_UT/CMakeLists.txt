# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  KeyAgreementPrivateCtx_UT

  SOURCES
  KeyAgreementPrivateCtx_UT.cpp
  ${API_DIR}/src/KeyAgreementPrivateCtxImpl.cpp
  ${API_DIR}/src/KeyAgreementPrivateCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerKeyAgreementPrivateCtx.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  LIBS
  api_crypto_primitive_id
  api_extension_service
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
  api_symmetric_key
  api_restrictedUseObject
  api_key_derivation_function_ctx
  api_secret_seed
  api_io_interface
  api_crypto_object_handler
)
