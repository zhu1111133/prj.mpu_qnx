Export APIs
================

.. test_spec:: CryptoProviderExportAPIs
	:id: TS_BT_CryptoProviderExportAPIs
	:status: accepted
	:tests: SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_04202, SWS_CRYPT_04203, SWS_CRYPT_04208, SWS_CRYPT_20728, SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_40959, SWS_CRYPT_20502, SWS_CRYPT_20501, SWS_CRYPT_02122, SWS_CRYPT_30115, SWS_CRYPT_04200

Qualification tests in this test specification verify the functional requirements for the export APIs from the implementation of the virtual class CryptoProvider.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|  C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|  C2) :ref:`KeySlot-1`
|  C3) CryptoAlgId = "KEYWRAP/AES-128"
|  C4) CryptoAlgId = "AES-128"
|  C5) :ref:`KeyData-21`
|  C6) :ref:`KeySlot-2`
|  C7) :ref:`KeyData-22`
|  C8) ReadOnlyMemRegion = 0x303e81010182080692a701a617d8f7830801ef1bb80d0be0b98401008501108601048701018801038901008a01008b102b7e151628aed2a6abf7158809cf4f3c

| **<Common test steps>**
|  CTS1) Load crypto provider using InstanceSpecifier from C1)
|  CTS2) Load key storage provider
|  CTS3) LoadKeySlot from C2), open it and load the SymmetricKey from it
|  CTS4) CreateSymmetricKeyWrapperCtx with C3) using CryptoProvider from CTS1)

**<QT-1 : ExportSecuredObject for CryptoObject>**

| **<Objective>**
| Verify correct behaviour of ExportSecuredObject(CryptoObject) API.

| **<Summary>**
| Try ExportSecuredObject() with an CryptoObject which doesn't have isExportable=true -> error
| Try ExportSecuredObject() with an uninitialized SymmetricKeyWrapperCtx -> error
| Try ExportSecuredObject() with an SymmetricKeyWrapperCtx initialized with an incompatible CryptoObject -> error
| Create a VolatileTrustedContainer, Import an object into it, load the object from it, Export that object then check if the exported data matches the one imported.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  GenerateSymmetricKey() with algId from C4), allowedUsage=kAllowDataEncryption, isSession=true, isExportable=false
      -  No errors and valid SymmetricKey instance
      -  SWS_CRYPT_20502, SWS_CRYPT_20501
   *  -  [TS2]
      -  Call ExportSecuredObject() with SymmetricKey from [TS1] and SymmetricKeyWrapperCtx from CTS4)
      -  kIncompatibleObject returned
      -  SWS_CRYPT_04202
   *  -  [TS3]
      -  GenerateSymmetricKey() with algId from C4), allowedUsage=kAllowKeyExporting, isSession=true, isExportable=true
      -  No errors and valid SymmetricKey instance
      -  SWS_CRYPT_20502, SWS_CRYPT_20501
   *  -  [TS4]
      -  Call ExportSecuredObject() with SymmetricKey from [TS3] and SymmetricKeyWrapperCtx from CTS4)
      -  kIncompleteArgState returned
      -  SWS_CRYPT_04202
   *  -  [TS5]
      -  SetKey() from [TS3] to SymmetricKeyWrapperCtx from CTS4) and with CryptoTransform::kEncrypt
      -  No errors
      -  SWS_CRYPT_02122
   *  -  [TS6]
      -  SetKey() from CTS3) to SymmetricKeyWrapperCtx from CTS4) and with CryptoTransform::kEncrypt
      -  No errors
      -  SWS_CRYPT_02122
   *  -  [TS7]
      -  AllocVolatileContainer() using CryptoProvider from CTS1) and GetIOInterface() from it
      -  No errors and valid VolatileTrustedContainer and IOInterface instances returned
      -  SWS_CRYPT_04208, SWS_CRYPT_40959
   *  -  [TS8]
      -  ImportSecuredObject() using IOInterface from [TS7], secured data from C5) and SymmetricKeyWrapperCtx from CTS4)
      -  No errors
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS9]
      -  LoadSymmetricKey() from IOInterface from [TS7]
      -  No errors and valid SymmetricKey instance returned
      -  SWS_CRYPT_04200
   *  -  [TS10]
      -  Call ExportSecuredObject() with SymmetricKey from [TS9] and SymmetricKeyWrapperCtx from CTS4)
      -  No errors
      -  SWS_CRYPT_20728
   *  -  [TS11]
      -  Compare output of [TS10] with secured data from C5)
      -  Output matches expected data
      -  SWS_CRYPT_04202

**<QT-2 : ExportSecuredObject for IOInterface>**

| **<Objective>**
| Verify correct behaviour of ExportSecuredObject(IOInterface) API.

| **<Summary>**
| Try ExportSecuredObject() with an uninitialized SymmetricKeyWrapperCtx -> error
| Try ExportSecuredObject() with an empty IOInterface -> error
| Try ExportSecuredObject() with an IOInterface associated to a modified keyslot -> error
| Try ExportSecuredObject() with an SymmetricKeyWrapperCtx initialized with an incompatible CryptoObject -> error
| ExportSecuredObject() from an IOInterface which was populated previously with ImportSecuredObject and check if exported data matches the imported data.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Call ExportSecuredObject() with IOInterface from CTS3) and SymmetricKeyWrapperCtx from CTS4)
      -  kIncompleteArgState returned -> DONT FORGET TO ADD SWS_CRYPT_04213 into the ":tests:" field when a correct implementation will be available
      -  
   *  -  [TS2]
      -  LoadKeySlot() using KeyStorageProvider from CTS2) and InstanceSpecifier from C6) keyslot
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30115
   *  -  [TS3]
      -  Clear() the keyslot from [TS2] to make it empty
      -  No errors
      -
   *  -  [TS4]
      -  Open() keyslot from [TS2] with subscribeForUpdates = false and writeable = true
      -  No errors and valid IOInterface instance returned
      -
   *  -  [TS5]
      -  Call ExportSecuredObject() with IOInterface from [TS4] and SymmetricKeyWrapperCtx from CTS4)
      -  kEmptyContainer returned
      -  
   *  -  [TS6]
      -  SetKey() from CTS3) to SymmetricKeyWrapperCtx from CTS4)
      -  No errors
      -  SWS_CRYPT_02122
   *  -  [TS7]
      -  ImportSecuredObject() using IOInterface from [TS4], secured data from C5) and SymmetricKeyWrapperCtx from CTS4)
      -  No errors
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS8]
      -  Call ExportSecuredObject() with IOInterface from [TS4] and SymmetricKeyWrapperCtx from CTS4)
      -  kModifiedResource returned
      -  
   *  -  [TS9]
      -  Repeat [TS2] and [TS4]
      -  Same as [TS2] and [TS4]
      -
   *  -  [TS10]
      -  GenerateSymmetricKey() with algId from C4), allowedUsage=kAllowDataEncryption, isSession=true, isExportable=true
      -  No errors and valid SymmetricKey instance
      -  SWS_CRYPT_20502, SWS_CRYPT_20501
   *  -  [TS11]
      -  SetKey() from [TS10] to SymmetricKeyWrapperCtx from CTS4)
      -  No errors
      -  SWS_CRYPT_02122
   *  -  [TS12]
      -  Repeat [TS6]
      -  Same as [TS6]
      -
   *  -  [TS13]
      -  Repeat [TS8]
      -  No errros
      -  
   *  -  [TS14]
      -  Compare output of [TS14] with secured data from C5)
      -  Output matches expected data
      -  
   *  -  [TS15]
      -  Perform cleanup by calling Clear() on the keyslot from [TS9](keyslot will be reused for next tests)
      -  No errors
      -

**<QT-3 : ExportPublicObject>**

| **<Objective>**
| Verify correct behaviour of ExportPublicObject API.

| **<Summary>**
| Try ExportPublicObject() with an empty IOInterface -> error
| Try ExportPublicObject() with an IOInterface associated to a modified keyslot -> error
| Try ExportPublicObject() with an IOInterface which contains a RestrictedUseObject -> error
| ExportPublicObject() from an IOInterface which was populated previously with ImportSecuredObject and check if exported data matches the imported data.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  LoadKeySlot() using KeyStorageProvider from CTS2) and InstanceSpecifier from C6) keyslot
      -  No errors and valid KeySlot instance returned
      -  SWS_CRYPT_30115
   *  -  [TS2]
      -  Clear() the keyslot from [TS1] to make it empty
      -  No errors
      -
   *  -  [TS3]
      -  Open() keyslot from [TS1] with subscribeForUpdates = false and writeable = true
      -  No errors and valid IOInterface instance returned
      -
   *  -  [TS4]
      -  Call ExportPublicObject() with IOInterface from [TS3]
      -  kEmptyContainer returned
      -  SWS_CRYPT_04203
   *  -  [TS5]
      -  SetKey() from CTS3) to SymmetricKeyWrapperCtx from CTS4)
      -  No errors
      -  SWS_CRYPT_02122
   *  -  [TS6]
      -  ImportSecuredObject() using IOInterface from [TS3], secured data from C5) and SymmetricKeyWrapperCtx from CTS4)
      -  No errors
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS7]
      -  Repeat [TS4]
      -  kModifiedResource returned
      -  SWS_CRYPT_04203
   *  -  [TS8]
      -  Repeat [TS1] and [TS3]
      -  Same as [TS1] and [TS3]
      -
   *  -  [TS9]
      -  Call ExportPublicObject() with IOInterface from [TS8]
      -  kUnexpectedValue returned
      -  SWS_CRYPT_04203
   *  -  [TS10]
      -  ImportSecuredObject() using IOInterface from [TS8], secured data from C7) and SymmetricKeyWrapperCtx from CTS4)
      -  No errors
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS11]
      -  Repeat [TS1] and [TS3]
      -  Same as [TS1] and [TS3]
      -
   *  -  [TS12]
      -  Call ExportPublicObject() with IOInterface from [TS11]
      -  No errors
      -  SWS_CRYPT_04203
   *  -  [TS13]
      -  Compare output of [TS12] with C8)
      -  Output matches expected data
      -  SWS_CRYPT_04203
   *  -  [TS14]
      -  Perform cleanup by calling Clear() on the keyslot from [TS11](keyslot will be reused for next tests)
      -  No errors
      -
