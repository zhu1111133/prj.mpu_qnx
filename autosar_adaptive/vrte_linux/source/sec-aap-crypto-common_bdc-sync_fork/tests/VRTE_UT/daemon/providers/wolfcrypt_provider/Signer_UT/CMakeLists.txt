add_crypto_ut(
  TARGET
  DaemonWolfsslSigner_UT

  SOURCES
  Signer_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/SignerImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_providers_wolfssl_globals
  daemon_providers_wolfssl_util
  daemon_datastore
  daemon_util
)
