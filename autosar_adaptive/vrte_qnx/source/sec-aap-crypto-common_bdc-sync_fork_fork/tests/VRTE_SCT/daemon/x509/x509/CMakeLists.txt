#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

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

####flatcfg.bin and header generation using vrteb required for CT
include(vrteb_fs_cli)

file(GLOB ARXML_FILES_FlATCFG ${CMAKE_CURRENT_SOURCE_DIR}/CryptoCTManifest/arxml/*.arxml)

##generate flatcfg header and bin
vrteb_generate_flatcfg(
   FLATCFG_LIB flatcfg-gen-crypto-sct-x509
   OUTDIR ${CMAKE_BINARY_DIR}/sct/flatcfgbin/x509
   ARXML ${ARXML_FILES_FlATCFG}
   DSL ${CMAKE_SOURCE_DIR}/studioartifacts/dsls/CRYPTO.ecucfgdsl
   VERBOSE
   GENERATE_CPP TRUE
)

add_custom_target(
  DaemonX509SCT ALL
  DEPENDS
  ${flatcfg-SCTDaemonX509}
)
####end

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
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/config/flatcfg/EcuCfgCertManagerConfig.cpp
  ${DAEMON_DIR}/config/flatcfg/FlatCfgFactory.cpp
  ${DAEMON_DIR}/config/flatcfg/FlatCfgParser.cpp
  ${DAEMON_DIR}/config/flatcfg/EcuCfgKeyManagerConfig.cpp

  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/util/InputStream.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/util/OutputStream.cpp

  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/certstore/MemoryManagerHeap.cpp

  INCLUDES
  ${DAEMON_DIR}
  ${API_DIR}
  ${DAEMON_DIR}/handlers

  LIBS
  ${wolfssl_LIBRARIES}
  ${CORE_TYPES_LIBRARIES}
  importfmt_xaap
  ${flatcfg-lib_LIBRARIES}
  flatcfg-gen-crypto
  flatcfg-gen-crypto-sct-x509

  NO_CTEST
)

install(
  FILES ${CMAKE_BINARY_DIR}/sct/flatcfgbin/x509/flatc/crypto__prp_class1_SWCL_flatcfg.bin
  DESTINATION share/test/bin/DaemonCertificates
)
