add_crypto_ut(
  TARGET
  KeyDerivationFunctionCtx_UT

  SOURCES
  KeyDerivationFunctionCtx_UT.cpp
  ${API_DIR}/src/KeyDerivationFunctionCtxImpl.cpp
  ${API_DIR}/src/ErrorHandlerKeyDerivationFunctionCtx.cpp
  ${API_DIR}/src/KeyDerivationFunctionCtxHandler.cpp

  LIBS
  api_crypto_primitive_id
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
  api_key
  api_secret_seed
  api_extension_service
  api_io_interface
  api_crypto_object_handler
)
