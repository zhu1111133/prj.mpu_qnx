# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  SigEncodePrivateCtx_UT

  SOURCES
  SigEncodePrivateCtx_UT.cpp
  ${API_DIR}/src/SigEncodePrivateCtxImpl.cpp
  ${API_DIR}/src/ErrorHandlerSigEncodePrivateCtx.cpp
  ${MOCKS_DIR}/StubSigEncodePrivateCtxHandler.cpp

  LIBS
  api_crypto_primitive_id
  api_extension_service
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
)
