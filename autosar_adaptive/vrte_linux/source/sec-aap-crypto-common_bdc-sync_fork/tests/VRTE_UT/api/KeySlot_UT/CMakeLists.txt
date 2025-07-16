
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


LIBS
api_ipc_connection_mock
api_error_handler_common
)
