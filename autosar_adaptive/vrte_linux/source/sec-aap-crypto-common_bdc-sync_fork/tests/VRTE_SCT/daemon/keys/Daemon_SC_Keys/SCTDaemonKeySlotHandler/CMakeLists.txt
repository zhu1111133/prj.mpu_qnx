
message(STATUS "###################### SCT Keys daemon ")

# include all daemon sources for build
file(GLOB_RECURSE DAEMON_SOURCES ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/*.cpp)


# add the generated files
configure_file( ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/certificates/CertificateContainerGetCertLib.cpp.in
	CertificateContainerGetCertLib.cpp )
list(APPEND DAEMON_SOURCES CertificateContainerGetCertLib.cpp)

# exclude the certificate libraries as per configuration
# TODO: Need a better exclusion logic when more libraries need to be supported
if (${CERTLIB} STREQUAL "wolfssl")
  list(FILTER DAEMON_SOURCES EXCLUDE REGEX ".*/certlib/openssl/.*")
elseif(${CERTLIB} STREQUAL "openssl")
  list(FILTER DAEMON_SOURCES EXCLUDE REGEX ".*/certlib/wolfssl/.*")
endif()


add_crypto_sct(
  TARGET
  sct_DaemonKeySlotHandler

  SOURCES
  SCTDaemonKeySlotHandler.cpp
  ${DAEMON_SOURCES}

  INCLUDES
  ${DAEMON_DIR}
  ${DAEMON_DIR}/handlers
  ${DAEMON_DIR}/ksp
  ${CMAKE_BINARY_DIR}/svc/config/crypto_provider
  ${CMAKE_BINARY_DIR}/svc/config/seccfg/

  LIBS
  ${flatcfg-lib_LIBRARIES}
  ${wolfssl_LIBRARIES}
  flatcfg_generate_schema_header
  importfmt_xaap

)

install(
  FILES ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/QT_APP/PersistentKeysRbQT/aes128_1.bin
  ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/QT_APP/PersistentKeysRbQT/emptyFile.bin
  ${CMAKE_SOURCE_DIR}/tests/VRTE_QT/QT_APP/PersistentKeysRbQT/aes128_1_copy.bin
  
  DESTINATION share/test/bin/sct/per
)



####flatcfg.bin and header generation using vrteb required for CT
set(ARXML_FILES_FlATCFG
                ${CMAKE_CURRENT_SOURCE_DIR}/../CryptoCTManifest/arxml/CryptoCTApp_CryptoMappings.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/../CryptoCTManifest/arxml/CryptoCTApp_Design.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/../CryptoCTManifest/arxml/CryptoCTApp_ExecutionManifest.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/../CryptoCTManifest/arxml/prp_type1_MachineManifest.arxml
                ${CMAKE_CURRENT_SOURCE_DIR}/../CryptoCTManifest/arxml/prpClass1_SWCluster.arxml
)
set(fbs_bin "${CMAKE_BINARY_DIR}/sct/flatcfgbin/crypto_flatcfg.fbs")
set(json_bin "${CMAKE_BINARY_DIR}/sct/flatcfgbin/prp_class1_swcl/crypto__prp_class1_SWCL_flatcfg.json")

include(vrteb_fs_cli)

set(flatcfg-crypto-build-sct flatcfg-gen-crypto-sct)
##generate flatcfg header and bin
vrteb_generate_ecucfg(
   OUTDIR ${CMAKE_BINARY_DIR}/sct/flatcfgbin
   ECUCFG_LIB ${flatcfg-crypto-build-sct}
   ARXML ${ARXML_FILES_FlATCFG}
   DSL "${CMAKE_SOURCE_DIR}/studioartifacts/dsls/CRYPTO.ecucfgdsl"
   HEADER_SCHEMA ${fbs_bin}
   BINARY_SCHEMA ${fbs_bin}
   BINARY_JSON_DATA ${json_bin}
   ECUCFG_COMMAND "flatbuffers"
   VERBOSE
)


install(FILES ${CMAKE_BINARY_DIR}/sct/flatcfgbin/flatc/crypto__prp_class1_SWCL_flatcfg.bin
    DESTINATION share/test/bin/DaemonKeys
)
####end
