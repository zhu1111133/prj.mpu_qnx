add_crypto_ut(
  TARGET
  DaemonWolfsslAuthCipher_UT

  SOURCES
  AuthCipher_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/AuthCipherImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_util
)
