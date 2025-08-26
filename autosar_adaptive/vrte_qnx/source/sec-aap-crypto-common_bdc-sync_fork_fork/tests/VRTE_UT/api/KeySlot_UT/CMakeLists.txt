add_crypto_ut(
TARGET
KeySlot_UT

INCLUDES
${API_DIR}/src/

SOURCES
KeySlot_UT.cpp
${API_DIR}/src/keys/KeySlotImpl.cpp
${API_DIR}/src/keys/KeySlotHandler.cpp
${API_DIR}/src/ErrorHandlerKeySlot.cpp
${API_DIR}/src/IOInterfaceImpl.cpp
${API_DIR}/src/IOInterfaceHandler.cpp
${MOCKS_DIR}/StubObjectAllocator.cpp
${MOCKS_DIR}/StubCryptoProviderImpl.cpp
${MOCKS_DIR}/StubErrorHandlerCryptoProvider.cpp

LIBS
api_ipc_connection_mock
api_error_handler_common
api_crypto_handler_common
)
