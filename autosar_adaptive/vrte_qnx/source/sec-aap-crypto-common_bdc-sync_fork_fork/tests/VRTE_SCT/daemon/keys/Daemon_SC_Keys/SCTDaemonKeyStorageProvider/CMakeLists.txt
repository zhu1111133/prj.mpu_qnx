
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

if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
set(DL_LIB "dl")
endif()

install(FILES   ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/QT_APP/PersistentKeysRbQT/HW_dummySymKey.bin
                ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/QT_APP/PersistentKeysRbQT/HW_dummySymKey_copy.bin
        DESTINATION share/test/bin/sct/per)

add_crypto_sct(
    TARGET
    sct_DaemonKeyStorageProvider

    SOURCES
    SCTDaemonKeyStorageProvider.cpp
    ${DAEMON_SOURCES}
    ${CMAKE_SOURCE_DIR}/source/crypto_api/src/AlgIdMapping.cpp

    INCLUDES
    ${DAEMON_DIR}
    ${DAEMON_DIR}/handlers
    ${CMAKE_BINARY_DIR}/svc/config/crypto_provider
    ${CMAKE_BINARY_DIR}/svc/config/seccfg/

    LIBS
    ${flatcfg-lib_LIBRARIES}
    ${wolfssl_LIBRARIES}
    ${log-framework-if_LIBRARIES}
    flatcfg-gen-crypto
    importfmt_xaap
    ${DL_LIB}

    NO_CTEST
)
