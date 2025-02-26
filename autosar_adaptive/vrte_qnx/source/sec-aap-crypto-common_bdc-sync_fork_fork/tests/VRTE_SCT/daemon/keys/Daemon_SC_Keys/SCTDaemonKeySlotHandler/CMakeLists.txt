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

message(STATUS "###################### SCT Keys daemon ")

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


####flatcfg.bin and header generation using vrteb required for CT
include(vrteb_fs_cli)

file(GLOB ARXML_FILES_FlATCFG ${CMAKE_CURRENT_SOURCE_DIR}/../CryptoCTManifest/arxml/*.arxml)

##generate flatcfg header and bin
vrteb_generate_flatcfg(
   FLATCFG_LIB flatcfg-gen-crypto-sct-keys
   OUTDIR ${CMAKE_BINARY_DIR}/sct/flatcfgbin/keys
   ARXML ${ARXML_FILES_FlATCFG}
   DSL ${CMAKE_SOURCE_DIR}/studioartifacts/dsls/CRYPTO.ecucfgdsl
   VERBOSE
   GENERATE_CPP TRUE
)

add_custom_target(
  DaemonKeySlotHandlerSCT ALL
  DEPENDS
  ${flatcfg-SCTDaemonKeySlotHandler}
)
####end

add_crypto_sct(
    TARGET
    sct_DaemonKeySlotHandler

    SOURCES
    SCTDaemonKeySlotHandler.cpp
    ${DAEMON_DIR}/ksp/KeyStorageProviderFactory.cpp
    ${DAEMON_DIR}/ksp/KeySlotManager.cpp
    ${DAEMON_DIR}/ksp/KeyStorageProvider.cpp
    ${DAEMON_DIR}/config/ConfigFactory.cpp
    ${DAEMON_DIR}/certificates/config/flatcfg/EcuCfgCertManagerConfig.cpp
    ${DAEMON_DIR}/handlers/keys/KeySlot.cpp
    ${DAEMON_DIR}/ksp/RuntimeKeyContainer.cpp
    ${DAEMON_DIR}/ksp/DeploymentManager.cpp
    ${DAEMON_DIR}/ksp/deployment/HeapRuntimeObject.cpp
    ${DAEMON_DIR}/ksp/deployment/HardwareEphemeralObject.cpp
    ${DAEMON_DIR}/ksp/deployment/FileSystemKeyStoreManager.cpp
    ${DAEMON_DIR}/ksp/deployment/HardwareRuntimeObject.cpp
    ${DAEMON_DIR}/ksp/deployment/HardwareEphemeralObjectManager.cpp
    ${DAEMON_DIR}/ksp/deployment/HardwareKeyStoreManager.cpp
    ${DAEMON_DIR}/config/flatcfg/DeploymentConfigFileManager.cpp
    ${DAEMON_DIR}/config/flatcfg/EcuCfgKeyManagerConfig.cpp
    ${DAEMON_DIR}/config/flatcfg/FlatCfgParser.cpp
    ${DAEMON_DIR}/config/flatcfg/FlatCfgFactory.cpp
    ${DAEMON_DIR}/config/seccfg/Factory.cpp
    ${DAEMON_DIR}/config/seccfg/KeyStoreManager.cpp
    ${DAEMON_DIR}/config/seccfg/fs/impl/Dir.cpp
    ${DAEMON_DIR}/config/seccfg/CipherImpl.cpp
    ${DAEMON_DIR}/config/seccfg/CryptoProviderConfigParser.cpp
    ${DAEMON_DIR}/util/InputStream.cpp
    ${DAEMON_DIR}/util/OutputStream.cpp
    ${DAEMON_DIR}/util/UUID.cpp
    ${DAEMON_DIR}/util/ksp/CryptoObjectCleanup.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/Factory.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/CryptoProviderImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/PublicKeyExporter.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/SignatureExporter.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/BlockCipherImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/MacImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyWrapperImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/RngImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/StreamCipherImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/HashFuncImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/AuthCipherImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/SignerImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/VerifierImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/DecryptorPrivateImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/EncryptorPublicImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyEncapsulatorImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyDecapsulatorImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/SigEncodeImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/MsgRecoveryImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyAgreeImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/KeyDerivFuncImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/Globals.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/SHEImpl.cpp
    ${DAEMON_DIR}/providers/wolfcrypt_provider/util/Conversions.cpp
    ${DAEMON_DIR}/providers/DeploymentConfig.cpp
    ${DAEMON_DIR}/providers/CryptoProviderRegistryFactory.cpp
    ${DAEMON_DIR}/providers/dummy_lcp/Factory.cpp
    ${DAEMON_DIR}/providers/dummy_cp/Factory.cpp
    ${DAEMON_DIR}/providers/dummy_cp/BlockCipherImpl.cpp
    ${DAEMON_DIR}/providers/dummy_cp/CryptoProviderImpl.cpp
    ${DAEMON_DIR}/providers/dummy_cp/DecryptorPrivateImpl.cpp
    ${DAEMON_DIR}/providers/dummy_cp/EncryptorPublicImpl.cpp

    INCLUDES
    ${DAEMON_DIR}
    ${DAEMON_DIR}/handlers
    ${DAEMON_DIR}/ksp
    ${CMAKE_BINARY_DIR}/svc/config/crypto_provider
    ${CMAKE_BINARY_DIR}/svc/config/seccfg/

    LIBS
    ${flatcfg-lib_LIBRARIES}
    ${wolfssl_LIBRARIES}
    ${log-framework-if_LIBRARIES}
    flatcfg-gen-crypto
    flatcfg-gen-crypto-sct-keys
    importfmt_xaap
    ${DL_LIB}

    NO_CTEST
)

install(
  FILES ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/QT_APP/PersistentKeysRbQT/aes128_1.bin
  ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/QT_APP/PersistentKeysRbQT/emptyFile.bin
  ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/QT_APP/PersistentKeysRbQT/aes128_1_copy.bin

  DESTINATION share/test/bin/sct/per
)

install(
  FILES ${CMAKE_BINARY_DIR}/sct/flatcfgbin/keys/flatc/crypto__prp_class1_SWCL_flatcfg.bin
  DESTINATION share/test/bin/DaemonKeys
)
