add_crypto_ut(
  TARGET
  DaemonExeFlagParser_UT

  SOURCES
  FlagParser_UT.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/exe/FlagParser.cpp

  INCLUDES
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/exe/
)
