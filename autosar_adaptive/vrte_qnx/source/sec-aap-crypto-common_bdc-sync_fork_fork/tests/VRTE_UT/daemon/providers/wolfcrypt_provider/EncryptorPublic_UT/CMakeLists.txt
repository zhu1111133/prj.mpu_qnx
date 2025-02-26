add_crypto_ut(
  TARGET
  DaemonWolfsslEncryptorPublic_UT

  SOURCES
  EncryptorPublic_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/EncryptorPublicImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_providers_wolfssl_util
  daemon_util
)
