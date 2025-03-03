# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  ErrorHandlerCommon_UT

  SOURCES
  ErrorHandlerCommon_UT.cpp
  ${API_DIR}/src/ErrorHandlerCommon.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  LIBS
  api_digest_service
)
