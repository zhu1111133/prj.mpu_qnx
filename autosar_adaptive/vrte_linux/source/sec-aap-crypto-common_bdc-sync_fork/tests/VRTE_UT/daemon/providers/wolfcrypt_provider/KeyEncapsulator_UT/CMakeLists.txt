add_crypto_ut(
  TARGET
  DaemonWolfsslKeyEncapsulator_UT

  SOURCES
  KeyEncapsulator_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyEncapsulatorImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_providers_wolfssl_blockcipher
  daemon_providers_wolfssl_keyderivfunc
  daemon_providers_wolfssl_encryptorpublic
  daemon_providers_wolfssl_rng
  daemon_providers_wolfssl_globals
  daemon_providers_wolfssl_util
  daemon_datastore
  daemon_util
)
