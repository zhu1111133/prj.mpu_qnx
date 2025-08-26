set(TARGET_NAME DaemonProvidersEntrypoint_UT)

add_crypto_ut(
  TARGET
  ${TARGET_NAME}

  SOURCES
  Entrypoint_UT.cpp
  ${STUBS_DIR}/DummyCpProviderFactory.cpp
  ${STUBS_DIR}/DummyLcpProviderFactory.cpp
  ${STUBS_DIR}/WolfsslProviderFactory.cpp

  INCLUDES
  ${DAEMON_DIR}
)

if(${DO_COVERAGE} MATCHES "True")
  codecoverage(${TARGET_NAME})
endif()
