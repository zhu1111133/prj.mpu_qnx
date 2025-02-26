KeyDecapsulator
===============

.. test_spec:: KeyDecapsulator
  	:id: TS_BT_KeyDecapsulator
  	:status: accepted
   	:links: TC_SecuredKeyImport
   	:tests: PUB_KEYDECAPSULATORPRIVATECTX, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_40968, SWS_CRYPT_20753, SWS_CRYPT_40970, SWS_CRYPT_13110, SWS_CRYPT_20711, SWS_CRYPT_21400, SWS_CRYPT_03009, SWS_CRYPT_21402, SWS_CRYPT_03005, SWS_CRYPT_21413, SWS_CRYPT_00601, SWS_CRYPT_20748, SWS_CRYPT_40945, SWS_CRYPT_00608, SWS_CRYPT_00610, SWS_CRYPT_03003, SWS_CRYPT_21412, SWS_CRYPT_40963, SWS_CRYPT_20742, SWS_CRYPT_01502, SWS_CRYPT_23710, SWS_CRYPT_01503, SWS_CRYPT_23716, SWS_CRYPT_03004, SWS_CRYPT_21411, SWS_CRYPT_21400, SWS_CRYPT_03008, SWS_CRYPT_21416, SWS_CRYPT_03910

Qualification tests in this test specification verify all functional requirements for the
implementation of the virtual class KeyDecapsulatorPrivateCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated


| **<Configuration>**
|    C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|    C2) InstanceSpecifier = "dummyCP"
|    C3) CryptoAlgId = "KEM/RSA-2048,AES-128"
|    C4) CryptoAlgId = "RSA-2048"
|    C5) :ref:`KeyData-5`
|    C6) :ref:`KeyData-54`
|    C7) :ref:`KeyData-53`
|    C8) CryptoAlgId = "PBKDF2,SHA-256"
|    C9) CryptoAlgId = "KEYWRAP/AES-128"
|    C10) CryptoAlgId = "GMAC/AES-128"
|    C11) CryptoAlgId = "AES-128"
|    C12) ReadOnlyMemRegion salt = 0x81ff4d9275c517f1ce270c7485720e7d2185e2d5352c3923f01dbfc914cba9a3
|    C13) iterations=1100
|    C14) ReadOnlyMemRegion encapsulatedData = 0x2de5373c640844d15efb112df329312118f1f9ed971e2c8b3f9aecb6fbbb7d0b26992a2b7ef0b3f4fcd506cd1fe721f021f88ae36380d5071c19c6da71dd75e8de40f3a40d52c19950ed1b605b84d557daad804f833b508139fbc91f9d797ab782ba1eb7fc472d88ac33f7016f85a46b0f223aeb10395192b09180bff7d45e890b6c145f490e0fa5cf8191e84305f930691e25e1075fdca4b42656cec5a784dd6893460c15e8ba4560c177c69d97c34c9d0c8e3892fa8418388c04afea5b4a3e1ed13b79e569dbd5c9032b10439d1c681bf204c8aba27b7285da1510138dc934fa7dce6a98de870a354eda65ed14fa00f9ee6bb6e6b29d886444abcba52261f0f93e9eb75d4f1370aac5ae46e5097b8d273f70b052f7dc95
|    C15) empty ReadOnlyMemRegion
|    C16) CryptoAlgId = "ECB/AES-128/PKCS7"
|    C17) ReadOnlyMemRegion plainText = 0x00010203000102030001020300010203
|    C18) ReadOnlyMemRegion expected = 0xdf486dbad9926992bd214e6afbf3a6ca
|    C19) bool supressPadding = true

**<QT-1 : KeyDecapsulatorPrivateCtx SetKey>**

| **<Objective>**
| Verify the error handling of SetKey.

| **<Summary>**
| Instantiate a KeyDecapsulatorPrivateCtx and  set a known key.
| Verify the implementation of errors and correct behaviour by calling SetKey().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  - Test Step
      - Description
      - Pass Criteria
      - Requirement tested
   *  - [TS1]
      - Instantiate the Crypto provider with C1 (LoadCryptoProvider)
      - Valid instance returned
      - SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  - [TS2]
      - Create KeyDecapsulatorPrivateCtx according to C3
      - Valid KeyDecapsulatorPrivateCtx returend
      - SWS_CRYPT_40968, SWS_CRYPT_20753, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21400
   *  - [TS3]
      - Call GetExtensionService() on the context created at TS2
      - Valid unique pointer to the ara::crypto::cryp::ExtensionService associated with this context returned
      - SWS_CRYPT_03009, SWS_CRYPT_21402
   *  - [TS4]
      - Import and instantiate a PrivateKey according to C5
      - Valid PrivateKey returned
      - SWS_CRYPT_04204, SWS_CRYPT_20730
   *  - [TS5]
      - Set the instantiated PrivateKey from TS4 on context created at TS2
      - SetKey shall return kUsageViolation error
      - SWS_CRYPT_03005, SWS_CRYPT_21413
   *  - [TS6]
      - Import and instantiate a PrivateKey according to C6
      - Valid PrivateKey returned
      - SWS_CRYPT_04204, SWS_CRYPT_20730
   *  - [TS7]
      - Set the instantiated PrivateKey from TS6 on context created at TS2
      - SetKey shall return kIncompatibleObject error
      - SWS_CRYPT_03005, SWS_CRYPT_21413
   *  - [TS8]
      - Import and instantiate a PrivateKey according to C7)
      - Valid PublicKey returned
      - SWS_CRYPT_04204, SWS_CRYPT_20730
   *  - [TS9]
      - Set the instantiated PrivateKey from TS8 on context created at TS2
      - SetKey successful
      - SWS_CRYPT_03005, SWS_CRYPT_21413

**<QT-2 : KeyDecapsulatorPrivateCtx DecapsulateKey errors>**

| **<Objective>**
| Verify the error handling of DecapsulateKey

| **<Summary>**
| Instantiate a KeyDecapsulatorPrivateCtx and set a known key.
| Verify the implementation of errors and correct behaviour by calling DecapsulateKey().


.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  - Test Step
      - Description
      - Pass Criteria
      - Requirement tested
   *  - [TS1]
      - Instantiate the Crypto provider with C1 (LoadCryptoProvider)
      - Valid instance returned
      - SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  - [TS2]
      - Create KeyDecapsulatorPrivateCtx according to C3
      - Valid KeyDecapsulatorPrivateCtx returend
      - SWS_CRYPT_40968, SWS_CRYPT_20753, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21400
   *  - [TS3]
      - Create KeyDerivationFunctionCtx according to C8
      - Valid KeyDerivationFunctionCtx returend
      - SWS_CRYPT_00601, SWS_CRYPT_20748, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21400
   *  - [TS4]
      - Import and instantiate a PrivateKey according to C7
      - Valid PrivateKey returned
      - SWS_CRYPT_04204, SWS_CRYPT_20730
   *  - [TS5]
      - Call Init on the kdf context from TS3 using C1 and C11
      - Init called succesfully
      - SWS_CRYPT_40945
   *  - [TS6]
      - Call AddSalt on the kdf context from TS3 using C12
      - AddSalled called succesfully
      - SWS_CRYPT_00608
   *  - [TS7]
      - Call ConfigIterations on the kdf context from TS3 using C13
      - ConfigIterations was succesfull
      - SWS_CRYPT_00610
   *  - [TS8]
      - Call DecapsulateKey on the decapsulator context from TS2 using C14, C11, kdf context from TS3, C9 and kAllowDataEncryption
      - DecapsulateKey shall return kUninitializedContext
      - SWS_CRYPT_03003, SWS_CRYPT_21412
   *  - [TS9]
      - Set the instantiated PrivateKey from TS3 on context created at TS2
      - SetKey successful
      - SWS_CRYPT_03005, SWS_CRYPT_21413
   *  - [TS10]
      - Call DecapsulateKey on the decapsulator context from TS2 using C15, C11, kdf context from TS3, C9 and kAllowDataEncryption
      - DecapsulateKey shall return kInvalidInputSize
      - SWS_CRYPT_03003, SWS_CRYPT_21412

**<QT-3 : KeyDecapsulatorPrivateCtx DecapsulateKey>**

| **<Objective>**
| Verify the flow of DecapsulateKey

| **<Summary>**
| Instantiate a KeyDecapsulatorPrivateCtx and set a known key.
| Verify correct behaviour by calling DecapsulateKey().


.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  - Test Step
      - Description
      - Pass Criteria
      - Requirement tested
   *  - [TS1]
      - Instantiate the Crypto provider with C1 (LoadCryptoProvider)
      - Valid instance returned
      - SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  - [TS2]
      - Create KeyDecapsulatorPrivateCtx according to C3
      - Valid KeyDecapsulatorPrivateCtx returend
      - SWS_CRYPT_40968, SWS_CRYPT_20753, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21400
   *  - [TS3]
      - Call GetEncapsulatedSize() on the context created at TS2
      - GetEncapsulatedSize shall return the size of the encapsulated keying-data in Bytes, equal with C20
      - SWS_CRYPT_03008, SWS_CRYPT_21416
   *  - [TS4]
      - Create KeyDerivationFunctionCtx according to C8
      - Valid KeyDerivationFunctionCtx returend
      - SWS_CRYPT_00601, SWS_CRYPT_20748, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21400
   *  - [TS5]
      - Call Init on the kdf context from TS4 using C1 and C11
      - Init called succesfully
      - SWS_CRYPT_40945
   *  - [TS6]
      - Call AddSalt on the kdf context from TS4 using C12
      - AddSalled called succesfully
      - SWS_CRYPT_00608
   *  - [TS7]
      - Call ConfigIterations on the kdf context from TS4 using C13
      - ConfigIterations was succesfull
      - SWS_CRYPT_00610
   *  - [TS8]
      - Import and instantiate a PrivateKey according to C7
      - Valid PrivateKey returned
      - SWS_CRYPT_04204, SWS_CRYPT_20730
   *  - [TS9]
      - Set the instantiated PrivateKey from TS8 on context created at TS2
      - SetKey successful
      - SWS_CRYPT_03005, SWS_CRYPT_21413
   *  - [TS10]
      - Call DecapsulateKey on the decapsulator context from TS2 using C14, C11, kdf context from TS4, C9 and kAllowDataEncryption
      - DecapsulateKey succesfull
      - SWS_CRYPT_03003, SWS_CRYPT_21412
   *  - [TS11]
      - Create SymmetricBlockCipherCtx according to C16 using the CryptoProvider from TS1
      - Valid SymmetricBlockCipher returned
      - SWS_CRYPT_40963, SWS_CRYPT_20742, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  - [TS12]
      - Set the decapsulated key from TS10 on context created at TS11
      - SetKey successful
      - SWS_CRYPT_01502, SWS_CRYPT_23710
   *  - [TS13]
      - Call ProcessBlock() using the ReadOnlyMemRegion from C17 and C19 on the context from TS11
      - ProcessBlock() called successfully and the result should be equal with the ecrypted text from C18 (with padding)
      - SWS_CRYPT_01503, SWS_CRYPT_23716

**<QT-4 : KeyDecapsulatorPrivateCtx DecapsulateSeed errors>**

| **<Objective>**
| Verify the error handling of DecapsulateSeed

| **<Summary>**
| Instantiate a KeyDecapsulatorPrivateCtx and set a known key.
| Verify the implementation of errors and correct behaviour by calling DecapsulateSeed().


.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  - Test Step
      - Description
      - Pass Criteria
      - Requirement tested
   *  - [TS1]
      - Instantiate the Crypto provider with C1 (LoadCryptoProvider)
      - Valid instance returned
      - SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  - [TS2]
      - Create KeyDecapsulatorPrivateCtx according to C3
      - Valid KeyDecapsulatorPrivateCtx returend
      - SWS_CRYPT_40968, SWS_CRYPT_20753, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21400
   *  - [TS3]
      - Create KeyDerivationFunctionCtx according to C8
      - Valid KeyDerivationFunctionCtx returend
      - SWS_CRYPT_00601, SWS_CRYPT_20748, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21400
   *  - [TS4]
      - Import and instantiate a PrivateKey according to C7
      - Valid PrivateKey returned
      - SWS_CRYPT_04204, SWS_CRYPT_20730
   *  - [TS5]
      - Call Init on the kdf context from TS3 using C1 and C11
      - Init called succesfully
      - SWS_CRYPT_40945
   *  - [TS6]
      - Call AddSalt on the kdf context from TS3 using C12
      - AddSalled called succesfully
      - SWS_CRYPT_00608
   *  - [TS7]
      - Call ConfigIterations on the kdf context from TS3 using C13
      - ConfigIterations was succesfull
      - SWS_CRYPT_00610
   *  - [TS8]
      - Call DecapsulateSeed on the decapsulator context from TS2 using C14 and kAllowDataEncryption
      - DecapsulateSeed shall return kUninitializedContext
      - SWS_CRYPT_03004, SWS_CRYPT_21411
   *  - [TS9]
      - Set the instantiated PrivateKey from TS4 on context created at TS2
      - SetKey successful
      - SWS_CRYPT_03005, SWS_CRYPT_21413
   *  - [TS10]
      - Call DecapsulateSeed on the decapsulator context from TS2 using C15 and kAllowDataEncryption
      - DecapsulateSeed shall return kInvalidInputSize
      - SWS_CRYPT_03004, SWS_CRYPT_21411
   *  - [TS11]
      - Call DecapsulateSeed on the decapsulator context from TS2 using C14 and kAllowDataEncryption
      - DecapsulateSeed succesfull
      - SWS_CRYPT_03004, SWS_CRYPT_21411

**<QT-5 : SetKey Different Provider>**

| **<Objective>**
| Verify the error handling of SetKey if the key belongs to a different Provider.

| **<Summary>**
| Instantiate a KeyDecapsulatorPrivateCtx and  set a known key that belongs to a different CryptoProvider.
| Verify if the generated errors by calling SetKey() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C1 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create KeyDecapsulatorPrivateCtx according to C3
      -  Valid KeyDecapsulatorPrivateCtx returned
      -  SWS_CRYPT_40968, SWS_CRYPT_20753, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21800
   *  -  [TS3]
      -  Load crypto provider using InstanceSpecifier from C2
      -  Valid instance returned
      -
   *  -  [TS4]
      -  Generate a private key using the crypto provider from TS3, algId from C4 and kAllowKeyImporting
      -  Valid key returned
      -  SWS_CRYPT_13110
   *  -  [TS5]
      -  Set the key from TS4 on the KeyDecapsulatorPrivateCtx from TS2
      -  SetKey shall return a CryptoErrc::kIncompatibleObject error
      -  SWS_CRYPT_03005, SWS_CRYPT_21413
