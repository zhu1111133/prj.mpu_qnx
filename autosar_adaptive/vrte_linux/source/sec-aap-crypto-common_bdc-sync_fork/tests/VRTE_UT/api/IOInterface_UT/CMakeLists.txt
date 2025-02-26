add_crypto_ut(
TARGET
IOInterface_UT

SOURCES
IOInterface_UT.cpp
${API_DIR}/src/IOInterfaceImpl.cpp
${API_DIR}/src/IOInterfaceHandler.cpp
LIBS
api_ipc_connection_mock
)
