add_crypto_ut(
  TARGET
  KeyEncapsulatorPublicCtx_UT

  SOURCES
  KeyEncapsulatorPublicCtx_UT.cpp
  ${API_DIR}/src/KeyEncapsulatorPublicCtxImpl.cpp
  ${API_DIR}/src/KeyEncapsulatorPublicCtxHandler.cpp
  ${API_DIR}/src/ErrorHandlerKeyEncapsulatorPublicCtx.cpp

  LIBS
  api_crypto_primitive_id
  api_crypto_object_handler
  api_extension_service
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
  api_key
  api_key_derivation_function_ctx
  api_secret_seed
  api_io_interface
)
