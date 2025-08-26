# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  VolatileTrustedContainer_UT

  SOURCES
  VolatileTrustedContainer_UT.cpp
  ${API_DIR}/src/VolatileTrustedContainerImpl.cpp
  ${API_DIR}/src/CryptoObjectHandler.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp

  LIBS
  api_ipc_connection_mock
  api_io_interface
  api_crypto_primitive_id
)
