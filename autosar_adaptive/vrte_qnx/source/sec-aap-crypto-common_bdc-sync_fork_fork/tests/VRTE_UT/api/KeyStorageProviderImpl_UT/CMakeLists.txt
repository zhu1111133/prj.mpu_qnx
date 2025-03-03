add_crypto_ut(
  TARGET
  KeyStorageProviderImpl_UT

  SOURCES
  KeyStorageProviderImpl_UT.cpp
  ${API_DIR}/src/keys/KeyStorageProviderImpl.cpp
  ${API_DIR}/src/keys/KeyStorageProviderHandler.cpp
  ${API_DIR}/src/keys/KeySlotImpl.cpp
  ${API_DIR}/src/keys/KeySlotHandler.cpp
  ${API_DIR}/src/ErrorHandlerKeySlot.cpp
  ${API_DIR}/src/ObjectAllocator.cpp
  ${MOCKS_DIR}/StubCryptoProviderImpl.cpp
  ${MOCKS_DIR}/StubActualInstanceSpecifier.cpp
  ${MOCKS_DIR}/StubErrorHandlerCryptoProvider.cpp

  INCLUDES
  ${API_DIR}/src/

  LIBS
  api_ipc_connection_mock
  api_crypto_primitive_id
  ut_importfmt_xaap
  api_error_handler_common
  api_io_interface
  api_crypto_handler_common

  WITH_OBJECT_ALLOCATOR
)
