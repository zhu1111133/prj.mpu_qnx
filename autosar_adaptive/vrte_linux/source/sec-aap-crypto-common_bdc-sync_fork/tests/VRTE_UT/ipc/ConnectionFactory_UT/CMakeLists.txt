add_crypto_ut(
  TARGET
  IpcConnectionFactory_UT

  SOURCES
  ConnectionFactory_UT.cpp
  mocks/MockConnectionClient.cpp
  mocks/StubConnectionImpl.cpp
  mocks/StubSyscallerImpl.cpp
  ${IPC_DIR}/src/ConnectionFactory.cpp

  INCLUDES
  mocks
  ${IPC_DIR}/src/uds_shm
  ${IPC_DIR}/src/uds_shm/linux/
  ${IPC_DIR}/src/uds_shm/qnx/
)
