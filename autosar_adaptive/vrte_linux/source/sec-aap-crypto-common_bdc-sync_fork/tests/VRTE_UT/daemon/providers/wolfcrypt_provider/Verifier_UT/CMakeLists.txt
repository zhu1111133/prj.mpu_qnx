add_crypto_ut(
  TARGET
  DaemonWolfsslVerifier_UT

  SOURCES
  Verifier_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/VerifierImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_providers_wolfssl_util
  daemon_datastore
  daemon_util
)
