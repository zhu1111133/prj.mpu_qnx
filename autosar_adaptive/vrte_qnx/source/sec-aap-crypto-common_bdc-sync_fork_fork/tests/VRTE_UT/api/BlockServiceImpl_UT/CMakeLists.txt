# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  BlockServiceImpl_UT

  SOURCES
  BlockServiceImpl_UT.cpp
  ${API_DIR}/src/BlockServiceImpl.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${SHARED_DIR}

  LIBS
  api_crypto_primitive_id
)
