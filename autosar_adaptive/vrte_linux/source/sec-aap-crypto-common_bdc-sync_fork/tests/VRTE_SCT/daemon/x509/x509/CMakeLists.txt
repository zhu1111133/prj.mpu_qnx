configure_file( 
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/CertificateContainerGetCertLib.cpp.in
	CertificateContainerGetCertLib.cpp 
)

install(
  DIRECTORY "${CMAKE_SOURCE_DIR}/tools/GenCertMaterialBin_RB/_gen/"
  DESTINATION share/test/bin/certstore
  FILES_MATCHING
  PATTERN "*.bin"
)

add_crypto_sct(
  TARGET
  sct_svc_x509

  SOURCES
  X509_SCT.cpp
  CertificateContainerGetCertLib.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/certlib/wolfssl/wolfsslCertLib.cpp

  ${CMAKE_SOURCE_DIR}/source/crypto_api/src/AlgIdMapping.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/handlers/x509/Certificate.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/handlers/x509/X509Provider.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/CertificateContainerFactory.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/CertificateContainer.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/certstore/CertificateIOIHandleIdUtils.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/certstore/CertSlotManager.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/certstore/RamCertContainer.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/config/CertConfigFactory.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/config/CertQuery.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/config/EcuCfgCertManagerConfig.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/config/EcuCfgCertManagerConfigTable.cpp

  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/util/InputStream.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/util/OutputStream.cpp

  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/ksp/MemoryManagerHeap.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${API_DIR}
  ${DAEMON_DIR}/handlers

  LIBS
  ${wolfssl_LIBRARIES}
  ${CORE_TYPES_LIBRARIES}
  importfmt_xaap
  ${flatcfg-lib_LIBRARIES}

  NO_CTEST
)
