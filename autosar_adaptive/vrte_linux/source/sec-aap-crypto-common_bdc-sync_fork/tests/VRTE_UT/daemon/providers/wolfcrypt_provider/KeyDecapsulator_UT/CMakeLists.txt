add_crypto_ut(
  TARGET
  DaemonWolfsslKeyDecapsulator_UT

  SOURCES
  KeyDecapsulator_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyDecapsulatorImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_providers_wolfssl_blockcipher
  daemon_providers_wolfssl_keyderivfunc
  daemon_providers_wolfssl_decryptorprivate
  daemon_providers_wolfssl_globals
  daemon_providers_wolfssl_util
  daemon_datastore
  daemon_util
)
