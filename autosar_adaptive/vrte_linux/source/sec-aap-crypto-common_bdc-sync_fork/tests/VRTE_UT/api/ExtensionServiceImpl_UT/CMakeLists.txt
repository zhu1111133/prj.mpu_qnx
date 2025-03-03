add_crypto_ut(
  TARGET
  ExtensionServiceImpl_UT

  SOURCES
  ExtensionServiceImpl_UT.cpp
  ${API_DIR}/src/ExtensionServiceImpl.cpp

  INCLUDES
  ${MOCKS_DIR}
)
