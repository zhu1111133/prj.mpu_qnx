# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  SignatureServiceImpl_UT

  SOURCES
  SignatureServiceImpl_UT.cpp
  ${API_DIR}/src/SignatureServiceImpl.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  INCLUDES
  ${MOCKS_DIR}
)
