add_crypto_ut(
  TARGET
  DaemonWolfsslMac_UT

  SOURCES
  Mac_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/MacImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_providers_wolfssl_globals
  daemon_providers_wolfssl_util
  daemon_util
)
