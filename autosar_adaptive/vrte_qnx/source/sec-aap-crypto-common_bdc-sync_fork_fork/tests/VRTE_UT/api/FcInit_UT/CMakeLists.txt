# @copyright 2022 DENSO CORPORATION. All rights reserved.

add_crypto_ut(
  TARGET
  FcInit_UT

  SOURCES
  FcInit_UT.cpp
  ${API_DIR}/src/FcInit.cpp
  ${MOCKS_DIR}/StubObjectAllocator.cpp
  ${API_DIR}/src/entrypoint/CryptoProviderRegistryFactory.cpp
  ${API_DIR}/src/entrypoint/CryptoProviderRegistry.cpp
  ${API_DIR}/src/entrypoint/CryptoProviderRegistryHandler.cpp
  ${API_DIR}/src/CryptoHandlerCommon.cpp

  INCLUDES
  ${MOCKS_DIR}

  LIBS
  api_ipc_connection_mock
)
