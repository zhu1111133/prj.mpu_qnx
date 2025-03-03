configure_file(
  ${DAEMON_DIR}/certificates/CertificateContainerGetCertLib.cpp.in
  CertificateContainerGetCertLib.cpp
)

add_crypto_ut(
  TARGET
  CertificateContainerFactory_UT

  SOURCES
  CertificateContainerFactory_UT.cpp
  ${DAEMON_DIR}/certificates/CertificateContainerFactory.cpp
  CertificateContainerGetCertLib.cpp
  ${MOCKS_DIR}/StubMemoryManagerHeap.cpp
  StubCertConfigFactory.cpp
  ${STUBS_DIR}/StubCertSlotManager.cpp
  ${STUBS_DIR}/StubRamCertContainer.cpp
  ${STUBS_DIR}/StubCertificateContainer.cpp
  ${STUBS_DIR}/StubCertificateIOIHandledUtils.cpp
  ${STUBS_DIR}/StubWolfsslCert.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${DAEMON_DIR}

  NO_REPEAT
  NO_SANITIZERS
)
