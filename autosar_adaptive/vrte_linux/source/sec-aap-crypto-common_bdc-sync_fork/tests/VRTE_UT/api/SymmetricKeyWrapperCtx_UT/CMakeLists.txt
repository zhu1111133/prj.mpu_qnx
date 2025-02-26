add_crypto_ut(
  TARGET
  SymmetricKeyWrapperCtx_UT

  SOURCES
  SymmetricKeyWrapperCtx_UT.cpp
  ${API_DIR}/src/SymmetricKeyWrapperCtxImpl.cpp
  ${API_DIR}/src/ErrorHandlerSymmetricKeyWrapperCtx.cpp
  ${API_DIR}/src/SymmetricKeyWrapperCtxHandler.cpp

  LIBS
  api_crypto_primitive_id
  api_extension_service
  api_key
  api_error_handler_common
  api_crypto_handler_common
  api_secret_seed
  api_io_interface
  api_ipc_connection_mock
  api_crypto_object_handler
)
