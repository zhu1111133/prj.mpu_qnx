# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  CryptoPrimitiveId_UT

  SOURCES
  CryptoPrimitiveId_UT.cpp
  ${API_DIR}/src/CryptoPrimitiveIdImpl.cpp
  ${API_DIR}/src/AlgIdMapping.cpp
  ${API_DIR}/src/ObjectAllocator.cpp

  WITH_OBJECT_ALLOCATOR
)
