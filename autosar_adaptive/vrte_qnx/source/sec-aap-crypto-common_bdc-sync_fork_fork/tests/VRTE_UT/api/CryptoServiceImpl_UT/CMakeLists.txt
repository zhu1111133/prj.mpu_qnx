# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  CryptoServiceImpl_UT

  SOURCES
  CryptoServiceImpl_UT.cpp
  ${API_DIR}/src/CryptoServiceImpl.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${SHARED_DIR}
)
