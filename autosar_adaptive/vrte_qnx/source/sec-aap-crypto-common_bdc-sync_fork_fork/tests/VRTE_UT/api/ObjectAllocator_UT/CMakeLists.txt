# @copyright 2024 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  ObjectAllocator_UT

  SOURCES
  ObjectAllocator_UT.cpp
  ${API_DIR}/src/ObjectAllocator.cpp

  WITH_OBJECT_ALLOCATOR
)
