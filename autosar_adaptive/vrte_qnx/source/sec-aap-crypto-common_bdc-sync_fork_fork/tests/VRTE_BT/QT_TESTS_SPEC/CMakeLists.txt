add_crypto_qt(TARGET qt_RandomGenerator SOURCES RandomGenerator/RandomGenerator.cpp)
add_crypto_qt(TARGET qt_Mac SOURCES MAC/MAC.cpp)
add_crypto_qt(TARGET qt_Verifier SOURCES Verifier/Verifier.cpp)
add_crypto_qt(TARGET qt_Hash SOURCES Hash/Hash.cpp)
add_crypto_qt(TARGET qt_FlatCfgKeyStore SOURCES FlatCfgKeyStore/FlatCfgKeyStore.cpp NO_CTEST)
add_crypto_qt(TARGET qt_SymmetricBlockCipher SOURCES SymmetricBlockCipher/SymmetricBlockCipher.cpp)
add_crypto_qt(TARGET qt_StreamCipher SOURCES StreamCipher/StreamCipher.cpp)
add_crypto_qt(TARGET qt_SymmetricKeyWrapper SOURCES SymmetricKeyWrapper/SymmetricKeyWrapper.cpp)
add_crypto_qt(TARGET qt_KeyEncapsulator SOURCES KeyEncapsulator/KeyEncapsulator.cpp)
add_crypto_qt(TARGET qt_KeyDecapsulator SOURCES KeyDecapsulator/KeyDecapsulator.cpp)
add_crypto_qt(TARGET qt_AuthCipher SOURCES AuthCipher/AuthCipher.cpp)
add_crypto_qt(TARGET qt_KeyAgreement SOURCES KeyAgreement/KeyAgreement.cpp)
add_crypto_qt(TARGET qt_EncryptorPublic SOURCES EncryptorPublic/EncryptorPublic.cpp)
add_crypto_qt(TARGET qt_AllowedUsageFlags SOURCES CryptoProvider/AllowedUsageFlags_QTs.cpp)
add_crypto_qt(TARGET qt_CryptoObjectUid SOURCES CryptoProvider/CryptoObjectUid.cpp)
add_crypto_qt(TARGET qt_IOInterface SOURCES IOInterface/IOInterface.cpp)
add_crypto_qt(TARGET qt_KeyStorageProvider SOURCES KeyStorageProvider/KeyStorageProvider.cpp NO_CTEST)
add_crypto_qt(TARGET qt_KeySlot SOURCES KeySlot/KeySlot.cpp NO_CTEST)
add_crypto_qt(TARGET qt_KeySlotAccessControl SOURCES KeySlotAccessControl/KeySlotAccessControl.cpp NO_CTEST)
add_crypto_qt(TARGET qt_MachineKeySlotAccessControl SOURCES KeySlotAccessControl/MachineKeySlotAccessControl.cpp NO_CTEST)
add_crypto_qt(TARGET qt_PersistencyMachineKeySlot SOURCES PersistencyMachineKeys/PersistencyMachineKeySlot.cpp NO_CTEST)
add_crypto_qt(TARGET qt_PersistencyMachineKeySecondProcess SOURCES PersistencyMachineKeys/PersistencyMachineKeySecondProc.cpp NO_CTEST)
add_crypto_qt(TARGET qt_PersistencyMachineKey_KeyManagerAccess SOURCES PersistencyMachineKeys/PersistencyMachineKey_KeyManagerAccess.cpp NO_CTEST)
add_crypto_qt(TARGET qt_KeySlotContentProps SOURCES KeySlotContentProps/KeySlotContentProps.cpp)
add_crypto_qt(TARGET qt_KeySlotPrototypeProps SOURCES KeySlotPrototypeProps/KeySlotPrototypeProps.cpp)
add_crypto_qt(TARGET qt_X509Certificate SOURCES X509Certificate/X509Certificate.cpp NO_CTEST)
add_crypto_qt(TARGET qt_X509PublicKeyInfo SOURCES X509PublicKeyInfo/X509PublicKeyInfo.cpp NO_CTEST)
add_crypto_qt(TARGET qt_X509ImportFindAPIs SOURCES X509Provider/X509ImportFindAPIs.cpp NO_CTEST)
add_crypto_qt(TARGET qt_X509LoadAPIs SOURCES X509Provider/X509LoadAPIs.cpp NO_CTEST)
add_crypto_qt(TARGET qt_X509DnAPIs SOURCES X509Provider/X509DnAPIs.cpp NO_CTEST)
add_crypto_qt(TARGET qt_X509DN SOURCES X509DN/X509DN.cpp NO_CTEST)
add_crypto_qt(TARGET qt_Decryptor SOURCES Decryptor/Decryptor.cpp)
add_crypto_qt(TARGET qt_SigEncode SOURCES SigEncode/SigEncode.cpp)
add_crypto_qt(TARGET qt_MsgRecovery SOURCES MsgRecovery/MsgRecovery.cpp)
add_crypto_qt(TARGET qt_FcInit SOURCES FcInit/FcInit.cpp)

add_crypto_qt(
  TARGET
  qt_X509Verify

  SOURCES
  X509Provider/X509Verify.cpp
  X509Provider/X509CustomExtensionParserTestImpl.cpp

  NO_CTEST
  )

add_crypto_qt(
  TARGET
  qt_X509Parse

  SOURCES
  X509Provider/X509Parse.cpp
  X509Provider/X509CustomExtensionParserTestImpl.cpp

  NO_CTEST
  )

add_crypto_qt(
  TARGET
  qt_KeySlotAccessControlWAP

  SOURCES
  KeySlotAccessControlWAP/KeySlotAccessControlWAP.cpp

  NO_CTEST

  PROCESSIDENTIFIER=CryptoQTWrongAccessProcess

)

add_crypto_qt(
  TARGET
  qt_KeyDerivationFunction

  SOURCES
  KeyDerivationFunction/PBKDF2.cpp
  KeyDerivationFunction/HKDF.cpp
)

add_crypto_qt(
  TARGET
  qt_MultiCryptoProvider

  SOURCES
  MultiCryptoProvider/MultiCryptoProvider.cpp

  DAEMON_ARGS "-p ${CMAKE_BINARY_DIR}/tests/dynamiccryptoprovider/source"
)

add_crypto_qt(
  TARGET
  qt_Signer

  SOURCES
  Signer/Sign.cpp
  Signer/SignPreHashed.cpp
  Signer/SignPreHashedWithHashCtx.cpp
)

add_crypto_qt(
  TARGET
  qt_CryptoProvider

  SOURCES
  CryptoProvider/CryptoProviderContextCreationAPIs.cpp
  CryptoProvider/CryptoProviderImportAPIs.cpp
  CryptoProvider/CryptoProviderLoadObjectAPIs.cpp
  CryptoProvider/CryptoProviderExportAPIs.cpp
  CryptoProvider/MultiCryptoProvider.cpp
)

add_crypto_qt(
  TARGET
  qt_CryptoObject

  SOURCES
  CryptoObject/PublicKey.cpp
  CryptoObject/Signature.cpp
)


message(STATUS "USE_UCM = ${USE_UCM}")

if(${USE_UCM})
add_crypto_qt(
  TARGET
  qt_UcmTriggerReceiver

  SOURCES
  UcmTrigger/UcmTriggerReceiver.cpp

  LIBRARIES
  UCMS::ucm-aap-ipc_cxx

  NO_CTEST
)
endif()

add_subdirectory(PersistencyMachineKeys) # only to invoke flatcfg generation

add_subdirectory(SeccfgConfiguration)

# generate input files for key import
execute_process(
  COMMAND
  ${CMAKE_SOURCE_DIR}/tools/bin/importfmt
  batch -hex
  ${CMAKE_CURRENT_SOURCE_DIR}/import_data/json
  ${CMAKE_CURRENT_SOURCE_DIR}/import_data/txt

  RESULTS_VARIABLE IMPORTFMT_RESULT
)

if(IMPORTFMT_RESULT EQUAL "0")
  message(STATUS "Inputs for key import generated succesfully")
else()
  message(FATAL_ERROR "Failed to generate inputs for key import: ${IMPORTFMT_RESULT}")
endif()

file(
  COPY ${CMAKE_CURRENT_SOURCE_DIR}/import_data/txt
  DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/import_data/
)

install(
  DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/import_data/txt
  DESTINATION share/test/bin/qt/import_data/
)
