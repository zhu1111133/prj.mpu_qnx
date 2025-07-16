add_crypto_ut(
  TARGET
  DaemonWolfsslStreamCipher_UT

  SOURCES
  StreamCipher_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/StreamCipherImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_util
)
