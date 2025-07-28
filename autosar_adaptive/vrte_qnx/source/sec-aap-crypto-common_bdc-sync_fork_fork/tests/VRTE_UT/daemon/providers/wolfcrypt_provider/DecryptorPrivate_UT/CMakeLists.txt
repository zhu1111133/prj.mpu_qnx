add_crypto_ut(
  TARGET
  DaemonWolfsslDecryptorPrivate_UT

  SOURCES
  DecryptorPrivate_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/DecryptorPrivateImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_util
)
