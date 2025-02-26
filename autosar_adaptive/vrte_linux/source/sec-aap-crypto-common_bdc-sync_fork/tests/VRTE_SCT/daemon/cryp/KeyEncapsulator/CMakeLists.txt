add_crypto_sct(
  TARGET
  sct_KeyEncapsulator

  SOURCES
  KeyEncapsulator_SCT.cpp
  ${DAEMON_UT_MOCKS_DIR}/MockKeyStorageProvider.cpp
  ${DAEMON_DIR}/handlers/KeyEncapsulator.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyEncapsulatorImpl.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/EncryptorPublicImpl.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyDerivFuncImpl.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/BlockCipherImpl.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/RngImpl.cpp
  ${DAEMON_DIR}/datastore/DataStore.cpp
  ${DAEMON_DIR}/datastore/Kdf.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/util/Conversions.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/Globals.cpp
  ${DAEMON_DIR}/util/UUID.cpp
  ${DAEMON_DIR}/util/ksp/CryptoObjectCleanup.cpp
  ${DAEMON_DIR}/util/ksp/Helpers.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_UT_MOCKS_DIR}

  LIBS
  ${wolfssl_LIBRARIES}
)
