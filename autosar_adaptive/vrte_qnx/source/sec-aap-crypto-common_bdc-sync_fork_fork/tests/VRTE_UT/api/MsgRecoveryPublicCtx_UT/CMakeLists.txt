# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  MsgRecoveryPublicCtx_UT

  SOURCES
  MsgRecoveryPublicCtx_UT.cpp
  ${API_DIR}/src/MsgRecoveryPublicCtxImpl.cpp
  ${API_DIR}/src/MsgRecoveryPublicCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerMsgRecoveryPublicCtx.cpp

  LIBS
  api_crypto_primitive_id
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
  api_extension_service
)
