# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  ExtensionServiceImpl_UT

  SOURCES
  ExtensionServiceImpl_UT.cpp
  ${API_DIR}/src/ExtensionServiceImpl.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  INCLUDES
  ${MOCKS_DIR}
)
