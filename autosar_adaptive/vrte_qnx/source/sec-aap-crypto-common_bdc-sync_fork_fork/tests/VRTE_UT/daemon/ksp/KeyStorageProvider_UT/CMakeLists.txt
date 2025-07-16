add_crypto_ut(
  TARGET
  KeyStorageProvider_UT

  SOURCES
  KeyStorageProvider_UT.cpp
  ${DAEMON_DIR}/ksp/KeyStorageProvider.cpp
  ${STUBS_DIR}/StubEncoder.cpp
  ${STUBS_DIR}/StubDecoder.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${MOCKS_DIR}
  ${UTILITIES_DIR}
  ${STUBS_DIR}
)
