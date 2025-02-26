add_crypto_ut(
  TARGET
  SignatureServiceImpl_UT

  SOURCES
  SignatureServiceImpl_UT.cpp
  ${API_DIR}/src/SignatureServiceImpl.cpp

  INCLUDES
  ${MOCKS_DIR}
)
