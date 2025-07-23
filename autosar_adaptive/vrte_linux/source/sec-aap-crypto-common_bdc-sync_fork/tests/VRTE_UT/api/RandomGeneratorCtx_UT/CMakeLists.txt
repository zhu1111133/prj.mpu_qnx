add_crypto_ut(
  TARGET
  RandomGeneratorCtx_UT

  SOURCES
  RandomGeneratorCtx_UT.cpp
  ${API_DIR}/src/RandomGeneratorCtxImpl.cpp
  ${API_DIR}/src/RandomGeneratorCtxHandler.cpp

  LIBS
  api_crypto_primitive_id
  api_ipc_connection_mock
  api_crypto_handler_common
  api_error_handler_common
  api_extension_service
)
