add_crypto_sct(
  TARGET
  sct_CryptoObject

  SOURCES
  CryptoObject_SCT.cpp
  ${DAEMON_UT_MOCKS_DIR}/MockKeyStorageProvider.cpp
  ${DAEMON_DIR}/handlers/CryptoObject.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_UT_MOCKS_DIR}
)
