add_crypto_ut(
  TARGET
  DaemonWolfsslRng_UT

  SOURCES
  Rng_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/RngImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_util
)
