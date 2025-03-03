add_crypto_ut(
  TARGET
  ErrorHandlerCommon_UT

  SOURCES
  ErrorHandlerCommon_UT.cpp
  ${API_DIR}/src/ErrorHandlerCommon.cpp

  LIBS
  api_digest_service
)
