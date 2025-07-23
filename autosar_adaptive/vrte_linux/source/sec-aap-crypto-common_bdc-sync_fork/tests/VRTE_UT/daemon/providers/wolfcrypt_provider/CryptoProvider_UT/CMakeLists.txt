add_crypto_ut(
  TARGET
  DaemonWolfsslCryptoProvider_UT

  SOURCES
  CryptoProvider_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/CryptoProviderImpl.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/SHEImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_providers_wolfssl_keyderivfunc
  daemon_providers_wolfssl_blockcipher
  daemon_providers_wolfssl_streamcipher
  daemon_providers_wolfssl_keywrapper
  daemon_providers_wolfssl_rng
  daemon_providers_wolfssl_mac
  daemon_providers_wolfssl_globals
  daemon_providers_wolfssl_util
  daemon_datastore
  daemon_util
)
