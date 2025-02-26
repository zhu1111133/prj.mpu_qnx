add_crypto_ut(
  TARGET
  AlgIdFuncs_UT
  SOURCES
  AlgIdFuncs_UT.cpp

  INCLUDES
  {MOCKS_DIR}

  LIBS
  api_crypto_primitive_id
)
