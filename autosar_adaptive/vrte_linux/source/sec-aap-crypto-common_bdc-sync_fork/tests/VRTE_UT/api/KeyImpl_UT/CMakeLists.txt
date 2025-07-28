add_crypto_ut(
  TARGET
  KeyImpl_UT

  SOURCES
  KeyImpl_UT.cpp
  ${API_DIR}/src/KeyImpl.cpp
  ${API_DIR}/src/CryptoObjectHandler.cpp

  LIBS
  api_ipc_connection_mock
  api_io_interface
  api_crypto_primitive_id
)
