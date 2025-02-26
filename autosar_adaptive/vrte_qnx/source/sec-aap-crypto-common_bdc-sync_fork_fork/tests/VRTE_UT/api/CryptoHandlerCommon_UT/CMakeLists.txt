# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  CryptoHandlerCommon_UT

  SOURCES
  CryptoHandlerCommon_UT.cpp
  ${API_DIR}/src/CryptoHandlerCommon.cpp

  LIBS
  api_ipc_connection_mock
)
