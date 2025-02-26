add_crypto_ut(
  TARGET
  DaemonWolfsslSigEncode_UT

  SOURCES
  SigEncode_UT.cpp
  MockWolfsslLib.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/SigEncodeImpl.cpp

  LIBS
  daemon_ksp_mock
  daemon_util
)
