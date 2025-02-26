set(FACTORY_DIR ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/providers/wolfcrypt_provider)

if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
set(DL_LIB "dl")
endif()

add_crypto_sct(
  TARGET
  sct_CryptoProviderRegistry

  SOURCES
  CryptoProviderRegistry_SCT.cpp
  ${DAEMON_DIR}/config/flatcfg/FlatCfgFactory.cpp
  ${DAEMON_DIR}/config/flatcfg/FlatCfgParser.cpp
  ${DAEMON_DIR}/providers/CryptoProviderRegistryFactory.cpp
  ${DAEMON_DIR}/handlers/CryptoProviderRegistry.cpp
  ${DAEMON_DIR}/providers/wolfcrypt_provider/Factory.cpp
  ${DAEMON_DIR}/providers/dummy_lcp/Factory.cpp
  ${DAEMON_DIR}/providers/dummy_cp/Factory.cpp
  ${DAEMON_DIR}/providers/dummy_cp/BlockCipherImpl.cpp
  ${DAEMON_DIR}/providers/dummy_cp/CryptoProviderImpl.cpp
  ${DAEMON_DIR}/providers/dummy_cp/DecryptorPrivateImpl.cpp
  ${DAEMON_DIR}/providers/dummy_cp/EncryptorPublicImpl.cpp
  ${DAEMON_DIR}/ksp/KeyStorageProviderFactory.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/config/flatcfg/DeploymentConfigFileManager.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/config/seccfg/KeyStoreManager.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/config/seccfg/CryptoProviderConfigParser.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/config/seccfg/fs/impl/Dir.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/config/seccfg/CipherImpl.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/config/ConfigFactory.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/config/seccfg/Factory.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/config/flatcfg/EcuCfgKeyManagerConfig.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/util/OutputStream.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/util/InputStream.cpp
  ${FACTORY_DIR}/AuthCipherImpl.cpp
  ${FACTORY_DIR}/BlockCipherImpl.cpp
  ${FACTORY_DIR}/CryptoProviderImpl.cpp
  ${FACTORY_DIR}/PublicKeyExporter.cpp
  ${FACTORY_DIR}/SignatureExporter.cpp
  ${FACTORY_DIR}/DecryptorPrivateImpl.cpp
  ${FACTORY_DIR}/EncryptorPublicImpl.cpp
  ${FACTORY_DIR}/EncryptorPublicImpl.cpp
  ${FACTORY_DIR}/HashFuncImpl.cpp
  ${FACTORY_DIR}/KeyAgreeImpl.cpp
  ${FACTORY_DIR}/KeyDecapsulatorImpl.cpp
  ${FACTORY_DIR}/KeyDerivFuncImpl.cpp
  ${FACTORY_DIR}/KeyEncapsulatorImpl.cpp
  ${FACTORY_DIR}/KeyWrapperImpl.cpp
  ${FACTORY_DIR}/MacImpl.cpp
  ${FACTORY_DIR}/MsgRecoveryImpl.cpp
  ${FACTORY_DIR}/RngImpl.cpp
  ${FACTORY_DIR}/SigEncodeImpl.cpp
  ${FACTORY_DIR}/SignerImpl.cpp
  ${FACTORY_DIR}/StreamCipherImpl.cpp
  ${FACTORY_DIR}/VerifierImpl.cpp
  ${FACTORY_DIR}/Globals.cpp
  ${FACTORY_DIR}/Factory.cpp
  ${FACTORY_DIR}/SHEImpl.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/providers/DeploymentConfig.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/providers/wolfcrypt_provider/util/Conversions.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/util/ksp/CryptoObjectCleanup.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/util/UUID.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/ksp/DeploymentManager.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/ksp/KeyStorageProvider.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/ksp/RuntimeKeyContainer.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/ksp/KeySlotManager.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/ksp/deployment/FileSystemKeyStoreManager.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/ksp/deployment/HardwareEphemeralObject.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/ksp/deployment/HardwareEphemeralObjectManager.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/ksp/deployment/HardwareKeyStoreManager.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/ksp/deployment/HardwareRuntimeObject.cpp
  ${CMAKE_SOURCE_DIR}/source/crypto_daemon/svc/ksp/deployment/HeapRuntimeObject.cpp

  INCLUDES
  ${flatcfg-lib_INCLUDE_DIRS}
  ${seccfg-lib_INCLUDE_DIRS}
  ${DAEMON_DIR}
  ${CMAKE_SOURCE_DIR}/_build/svc/config/seccfg/
  ${CMAKE_SOURCE_DIR}/source/crypto_ipc/inc/


  LIBS
  flatcfg-gen-crypto
  ${flatcfg-lib_LIBRARIES}
  ${CORE_TYPES_LIBRARIES}
  ${wolfssl_LIBRARIES}
  ${log-framework-if_LIBRARIES}
  importfmt_xaap
  ${DL_LIB}

  NO_CTEST

)
