add_crypto_ut(
  TARGET
  DaemonWolfsslHashFunc_UT

  SOURCES
  HashFunc_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/HashFuncImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_providers_wolfssl_util
  daemon_util
  daemon_datastore
)
