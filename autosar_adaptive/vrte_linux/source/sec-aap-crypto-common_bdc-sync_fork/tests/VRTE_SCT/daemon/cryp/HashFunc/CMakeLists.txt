add_crypto_sct(
  TARGET
  sct_HashFunc

  SOURCES
  HashFunc_SCT.cpp
  ${DAEMON_UT_MOCKS_DIR}/MockKeyStorageProvider.cpp
  ${DAEMON_DIR}/handlers/HashFunc.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/HashFuncImpl.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/util/Conversions.cpp
  ${DAEMON_DIR}/datastore/HashFunc.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_UT_MOCKS_DIR}

  LIBS
  ${wolfssl_LIBRARIES}
)
