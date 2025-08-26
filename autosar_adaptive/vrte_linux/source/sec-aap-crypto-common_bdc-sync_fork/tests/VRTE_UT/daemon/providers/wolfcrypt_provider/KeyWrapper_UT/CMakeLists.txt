add_crypto_ut(
  TARGET
  DaemonWolfsslKeyWrapper_UT

  SOURCES
  KeyWrapper_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyWrapperImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_providers_wolfssl_globals
  daemon_providers_wolfssl_util
  daemon_datastore
  daemon_util
)
