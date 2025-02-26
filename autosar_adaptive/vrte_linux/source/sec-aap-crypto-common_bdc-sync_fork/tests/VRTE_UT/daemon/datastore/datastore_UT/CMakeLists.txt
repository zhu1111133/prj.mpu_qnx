add_crypto_ut(
  TARGET
  DaemonDatastore_UT

  SOURCES
  datastore_UT.cpp
  ${DAEMON_DIR}/datastore/DataStore.cpp
  ${DAEMON_DIR}/datastore/HashFunc.cpp
  ${DAEMON_DIR}/datastore/Kdf.cpp
  ${DAEMON_DIR}/datastore/KeyWrapper.cpp

  INCLUDES
  ${DAEMON_DIR}
)
