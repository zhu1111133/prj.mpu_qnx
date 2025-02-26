# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  AlgIdFuncs_UT
  SOURCES
  AlgIdFuncs_UT.cpp
  ${API_DIR}/src/ObjectAllocator.cpp

  INCLUDES
  {MOCKS_DIR}

  LIBS
  api_crypto_primitive_id

  WITH_OBJECT_ALLOCATOR
)
