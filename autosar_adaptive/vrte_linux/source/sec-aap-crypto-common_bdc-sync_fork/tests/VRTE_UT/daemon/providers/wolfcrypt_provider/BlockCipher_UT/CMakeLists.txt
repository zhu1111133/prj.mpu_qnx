add_crypto_ut(
  TARGET
  DaemonWolfsslBlockCipher_UT

  SOURCES
  BlockCipher_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/BlockCipherImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_util
)
