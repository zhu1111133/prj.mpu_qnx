add_crypto_ut(
  TARGET
  MutexProtected_UT

  SOURCES
  MutexProtected_UT.cpp
)

add_crypto_ut(
  TARGET
  SafeMemFunctions_UT

  SOURCES
  SafeMemFunctions_UT.cpp
)

add_crypto_ut(
  TARGET
  BytesUtil_UT

  SOURCES
  BytesUtil_UT.cpp
)

add_crypto_ut(
  TARGET
  CryptoLog_UT

  SOURCES
  CryptoLog_UT.cpp
)


add_crypto_ut(
  TARGET
  AraCoreInitializer_UT

  SOURCES
  AraCoreInitializer_UT.cpp

  NO_REPEAT
)


add_crypto_ut(
  TARGET
  BitwiseUtil_UT

  SOURCES
  BitwiseUtil_UT.cpp
)
