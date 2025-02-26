set(TARGET_NAME DaemonProvidersEntrypoint_UT)

add_crypto_ut(
  TARGET
  ${TARGET_NAME}

  SOURCES
  Entrypoint_UT.cpp
  stubs/DummyCpProviderFactory.cpp
  stubs/DummyLcpProviderFactory.cpp
  stubs/WolfsslProviderFactory.cpp

  INCLUDES
  ${DAEMON_DIR}
)

if(${DO_COVERAGE} MATCHES "True")
  codecoverage(${TARGET_NAME})
endif()
