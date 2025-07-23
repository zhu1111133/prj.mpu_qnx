.. _QT FlatCfg KeyStore:

FlatCfg KeyStore
================

.. test_spec:: QT_Flatcfg_KeyStore
   :status: accepted
   :id: TS_BT_FLATCFG_KEYSTORE
   :links: TC_FLATCFG_KEYSTORE
   :tests: 
      SB_EXE_CRYPTO_DAEMON,
      TPS_MANI_03253,
      TPS_MANI_03254,
      TPS_MANI_03255,
      TPS_MANI_03263
   :tags:
      test_equi_class,
      test_boundary

Verification of proper usage of manifest content via KeyStorageProvider based flatcfg backend.

| **<Pre-Conditions>**
|  1) Crypto binaries including dependencies present on target
|  2) Flatcfg containing QT configuration as well as key bin files present on target
|  3) CryptoDaemon is runnig with EcuCfg option
|  4) KeyStorageProvider loaded

| **<Configuration>**
|  C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey2"
|  C2) KeySlotPrototypeProps 
|        {
|           KeySlotType = kApplication,
|           CryptoAlgId = kAlgIdAny,
|           Capacity = 100U,
|           CryptoObjectType = kPrivateKey,
|           AllocateSpareSlot = false,
|           AllowContentTypeChange = false,
|           MaxUpdateAllowed = 100,
|           ExportAllowed = false,
|           AllowedUsageFlags = kAllowSignature
|        }
|  C3) KeySlotContentProps
|        {
|           ObjectUid = {{1U, 2U}, 0U},
|           CryptoAlgId = kEd25519,
|           ObjectSize = 64U,
|           AllowedUsageFlags = kAllowSignature,
|           CryptoObjectType = kPrivateKey
|        }
|  C4) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|  C5) CryptoAlgId = "EDDSA/ED25519"
|  C6) Message = "AF82"
|  C7) Signature = "6291D657DEEC24024827E69C3ABE01A30CE548A284743A445E3680D7DB5AC3AC18FF9B538D16F290AE67F760984DC6594A7C15E9716ED28DC027BECEEA1EC40A"
|  C8) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_publicKey2"
|  C9) KeySlotPrototypeProps
|        {
|           KeySlotType = kApplication,
|           CryptoAlgId = kAlgIdAny,
|           Capacity = 100U,
|           CryptoObjectType = kPublicKey,
|           AllocateSpareSlot = false,
|           AllowContentTypeChange = false,
|           MaxUpdateAllowed = 100,
|           ExportAllowed = true,
|           AllowedUsageFlags = kAllowVerification
|        }
|  C10) KeySlotContentProps 
|        {
|           ObjectUid = {{1U, 2U}, 0U},
|           CryptoAlgId = kEd25519,
|           ObjectSize = 32U,
|           AllowedUsageFlags = kAllowVerification,
|           CryptoObjectType = kPublicKey
|        }
|  C11) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey"
|  C12) KeySlotPrototypeProps
|        {
|           KeySlotType = kApplication,
|           CryptoAlgId = kAes128,
|           Capacity = 256U,
|           CryptoObjectType = kSymmetricKey,
|           AllocateSpareSlot = false,
|           AllowContentTypeChange = false,
|           MaxUpdateAllowed = 10,
|           ExportAllowed = false,
|           AllowedUsageFlags = kAllowVerification | kAllowSignature
|        }
|  C13) KeySlotContentProps
|        {
|           ObjectUid = {{1U, 2U}, 0U},
|           CryptoAlgId = kAes128,
|           ObjectSize = 16U,
|           AllowedUsageFlags = kAllowVerification | kAllowSignature,
|           CryptoObjectType = kSymmetricKey
|        }
|  C14) CryptoAlgId = "CMAC/AES-128"
|  C15) Message = "6BC1BEE22E409F96E93D7E117393172A"
|  C16) CMAC Tag = "070A16B46B4D4144F79BDD9DD04A287C"
|  C17) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_UnknownInstanceSpecifier"
|  C18) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_MachineKey"
|  C19) KeySlotPrototypeProps
|        {
|           KeySlotType = kMachine,
|           CryptoAlgId = kAes128,
|           Capacity = 100U,
|           CryptoObjectType = kSymmetricKey,
|           AllocateSpareSlot = false,
|           AllowContentTypeChange = false,
|           MaxUpdateAllowed = 1,
|           ExportAllowed = true,
|           AllowedUsageFlags = kAllowVerification | kAllowSignature
|        }
|  C20) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile"
|  C21) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_NoKeyVal"
|  C22) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy"
|  C23) ImportData = "303281010082017C83020158840202348501108601018701018801048901008A01008B102B7E151628AED2A6ABF7158809CF4F3C"
.. code-block:: json

  {
  "metadataVersionNumber": 0,
  "mObjectUidQwordMs": 124,
  "mObjectUidQwordLs": 344,
  "mObjectUidVersionStamp": 564,
  "mObjectSize": 16,
  "mObjectType": "kSymmetricKey",
  "mAlgId": "AES-128",
  "mContentAllowedUsage": 4,
  "mObjectEncoding": "raw",
  "mSessionFlag": false,
  "mObject": "2b7e151628aed2a6abf7158809cf4f3c"
  }
|  C24) Message = "6BC1BEE22E409F96E93D7E117393172A"
|  C25) CMAC Tag = "070A16B46B4D4144F79BDD9DD04A287C"
|  C26) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_OneTimeUpdatable"
|  C27) ImportData_metaDataVersion1 = "303281010182017C83020158840202348501108601018701018801048901008A01008B102B7E151628AED2A6ABF7158809CF4F3C"
.. code-block:: json

  {
  "metadataVersionNumber": 1,
  "mObjectUidQwordMs": 124,
  "mObjectUidQwordLs": 344,
  "mObjectUidVersionStamp": 564,
  "mObjectSize": 0,
  "mObjectType": "kSymmetricKey",
  "mAlgId": "AES-128",
  "mContentAllowedUsage": 4,
  "mObjectEncoding": "raw",
  "mSessionFlag": false,
  "mObject": "2b7e151628aed2a6abf7158809cf4f3c"
  }

| **<Current Limitations>**
|  1) At the modification of a KeySlot, the KeySlot object on the library is not updated and thus will not reflect the latest status of the underlying KeySlot via the KeySlot::IsEmpty and KeySlot::GetContentProps APIs. In order to get the latest status, the KeySlot needs to be reloaded. (Llink to Bug)

**<QT-1 : KeyStorageProvider - Load a KeySlot from persistent Storage - PrivateKey>**

| **<Objective>**
| Check the correct functionality to load a KeySlot based on the configuration

| **<Summary>**
| Load an existing KeySlot and verify the KeySlot Prototype and Content properties, as well as the actual key content.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C1
      -  Valid KeySlot is returned
      -  TPS_MANI_03253
   *  -  [TS2]
      -  Call GetPrototypedProps on the KeySlot
      -  Returned Result contains KeySlotPrototypeProps matching C2
      -  TPS_MANI_03254, TPS_MANI_03263
   *  -  [TS3]
      -  Call GetContentProps on the KeySlot
      -  Returned Result contains KeySlotContentProps matching C3
      -  -
   *  -  [TS4]
      -  Load the key in a CryptoProvider according to C4. Create a SignerPrivateCtx according to C5. Use the loaded key and C6 to genrate a signature.
      -  The returned signature shall match C7
      -  -      

**<QT-2 : KeyStorageProvider - Load a KeySlot from persistent Storage - PublicKey>**

| **<Objective>**
| Check the correct functionality to load a KeySlot based on the configuration

| **<Summary>**
| Load an existing KeySlot and verify the KeySlot Prototype and Content properties, as well as the actual key content.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C8
      -  Valid KeySlot is returned
      -  TPS_MANI_03253
   *  -  [TS2]
      -  Call GetPrototypedProps on the KeySlot
      -  Returned Result contains KeySlotPrototypeProps matching C9
      -  TPS_MANI_03254, TPS_MANI_03263
   *  -  [TS3]
      -  Call GetContentProps on the KeySlot
      -  Returned Result contains KeySlotContentProps matching C10
      -  -
   *  -  [TS4]
      -  Load the key in a CryptoProvider according to C4. Create a VerifierPublicCtx according to C5. Verify the Signature C7, with the loaded key and the input C6.
      -  The signature shall be evaluated as correct.
      -  -

**<QT-3 : KeyStorageProvider - Load a KeySlot from persistent Storage - SymmetricKey>**

| **<Objective>**
| Check the correct functionality to load a KeySlot based on the configuration

| **<Summary>**
| Load an existing KeySlot and verify the KeySlot Prototype and Content properties, as well as the actual key content.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C11
      -  Valid KeySlot is returned
      -  TPS_MANI_03253
   *  -  [TS2]
      -  Call GetPrototypedProps on the KeySlot
      -  Returned Result contains KeySlotPrototypeProps matching C12
      -  TPS_MANI_03254, TPS_MANI_03263
   *  -  [TS3]
      -  Call GetContentProps on the KeySlot
      -  Returned Result contains KeySlotContentProps matching C13
      -  -
   *  -  [TS4]
      -  Load the key in a CryptoProvider according to C4. Create a MessageAuthCodeCtx according to C14. Generate a digest using the loaded key and C15 as an input.
      -  The generated digest shall match C16
      -  -   

**<QT-4 : KeyStorageProvider - Load a KeySlot from persistent Storage - UnknownInstanceSpecifier>**

| **<Objective>**
| Check the correct functionality in the attempt of loading a KeySlot with an unknown InstanceSpecifier

| **<Summary>**
| Attempt to load a KeySlot with an unknown InstanceSpecifier and verify the correct error behaviour.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C17
      -  The returned result shall contain an kUnreservedResource error.
      -  TPS_MANI_03253

**<QT-5 : KeyStorageProvider - Load a KeySlot from persistent Storage - Machine>**

| **<Objective>**
| Check the correct functionality in the attempt of loading a KeySlot of type machine

| **<Summary>**
| Load a KeySlot of type machine and verify that is correctly detected as such

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C18
      -  Valid KeySlot is returned
      -  TPS_MANI_03253
   *  -  [TS2]
      -  Call GetPrototypedProps on the KeySlot
      -  Returned Result contains KeySlotPrototypeProps matching C19
      -  TPS_MANI_03255, TPS_MANI_03263

**<QT-6 : KeyStorageProvider - Load a KeySlot from persistent Storage - EmptyKeySlot>**

| **<Objective>**
| Check the correct functionality when loading an empty KeySlot.

| **<Summary>**
| Load an empty KeySlot and check, the empty status of the KeySlot is correctly detected.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C20
      -  Valid KeySlot is returned
      -  TPS_MANI_03253
   *  -  [TS2]
      -  Call IsEmpty on the loaded Keyslot.
      -  True shall be returned.
      -  -

**<QT-7 : KeyStorageProvider - Load a KeySlot from persistent Storage - Broken Keyfile>**

| **<Objective>**
| Check the correct functionality in the attempt to load a KeySlot with a broken file.

| **<Summary>**
| Attempt to load a KeySlot, with a broken key file and check if the correct error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C21
      -  The returned result shall contain an error
      -  TPS_MANI_03253

**<QT-8 : KeyStorageProvider - Modify a KeySlot in persistent Storage - Clear>**

| **<Objective>**
| Check the correct functionality in the attempt to load a KeySlot with a non-existing file.

| **<Summary>**
| Attempt to load a KeySlot, which does not posses it's KeyFile and check if the correct error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C22
      -  A valid KeySlot is returned.
      -  TPS_MANI_03253
   *  -  [TS2]
      -  Call Clear on the loaded KeySlot
      -  True shall be returned
      -  -
   *  -  [TS3] - Disabled (see Limitations)
      -  Call IsEmpty on the loaded KeySlot
      -  True shall be returned
      -  -
   *  -  [TS4]
      -  Reload the KeySlot with InstanceSpecifier C22 and call IsEmpty on it.
      -  True shall be returned
      -  -

**<QT-9 : KeyStorageProvider - Modify a KeySlot in persistent Storage - Import into a KeySlot>**

| **<Objective>**
| Check the correct functionality in the attempt to load a KeySlot with a non-existing file.

| **<Summary>**
| Attempt to load a KeySlot, which does not posses it's KeyFile and check if the correct error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C22
      -  A valid KeySlot is returned.
      -  TPS_MANI_03253
   *  -  [TS2]
      -  Call Clear on the loaded KeySlot
      -  True shall be returned
      -  -
   *  -  [TS3]
      -  Open the KeySlot writable
      -  A valid IOInterface shall be returned
      -  -
   *  -  [TS4]
      -  Call ImportPublicObject with the created IOInterface, C23 as Input data and kSymmetricKey.
      -  True shall be returned
      -  -
   *  -  [TS5]
      -  Reload the KeySlot with InstanceSpecifier C22.
      -  A valid KeySlot is returned.
      -  -
   *  -  [TS6]
      -  Load the key in a CryptoProvider according to C4. Create a MessageAuthCodeCtx according to C14. Generate a digest using the loaded key and C24 as an input.
      -  The generated digest shall match C25
      -  -   

**<QT-10 : KeyStorageProvider - Modify a KeySlot in persistent Storage - Limited Number of Allowed Updates>**

| **<Objective>**
| Check the correct functionality to limit the number of allowed updates per KeySlot.

| **<Summary>**
| Attempt to update the content of a KeySlot multiple times, which does only allow a single modification.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C26
      -  A valid KeySlot is returned.
      -  TPS_MANI_03253
   *  -  [TS2]
      -  Open the KeySlot writable
      -  A valid IOInterface shall be returned
      -  -
   *  -  [TS3]
      -  Call ImportPublicObject with the created IOInterface, C23 as Input data and kSymmetricKey.
      -  True shall be returned
      -  -
   *  -  [TS4]
      -  Repeat TS3
      -  An kContentRestrictions error shall be returned.
      -  -

**<QT-11 : Verify correct behaviour of ImportPublicObject API with metaDataVersion 1>**

| **<Objective>**
| Check the correct functionality in the attempt to load a KeySlot.

| **<Summary>**
| ImportPublicObject() and verify that the object is updated

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Load a KeySlot with instance specifier C22
      -  A valid KeySlot is returned.
      -  TPS_MANI_03253
   *  -  [TS2]
      -  Call Clear on the loaded KeySlot
      -  True shall be returned
      -  -
   *  -  [TS3]
      -  Open the KeySlot writable
      -  A valid IOInterface shall be returned
      -  -
   *  -  [TS4]
      -  Call ImportPublicObject with the created IOInterface, C27 as Input data and kSymmetricKey.
      -  True shall be returned  
