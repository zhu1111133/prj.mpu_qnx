add_crypto_ut(
  TARGET
  CryptoServiceImpl_UT

  SOURCES
  CryptoServiceImpl_UT.cpp
  ${API_DIR}/src/CryptoServiceImpl.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${SHARED_DIR}
)
