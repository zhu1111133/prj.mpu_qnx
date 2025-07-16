KeyEncapsulator
================

.. test_spec:: KeyEncapsulator
	:id: TS_BT_KeyEncapsulator
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON,SWS_CRYPT_00901, SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099, SWS_CRYPT_20711, SWS_CRYPT_40970, SWS_CRYPT_40967, SWS_CRYPT_20752, SWS_CRYPT_03000, SWS_CRYPT_03002, SWS_CRYPT_03006, SWS_CRYPT_03007, SWS_CRYPT_03008, SWS_CRYPT_03009, SWS_CRYPT_21810, SWS_CRYPT_21813, SWS_CRYPT_21815, SWS_CRYPT_21817, SWS_CRYPT_21818, SWS_CRYPT_21802, SWS_CRYPT_00601, SWS_CRYPT_20748, SWS_CRYPT_13109, SWS_CRYPT_13110, SWS_CRYPT_10301, SWS_CRYPT_20721, SWS_CRYPT_40962, SWS_CRYPT_21525, SWS_CRYPT_40944, SWS_CRYPT_40945, SWS_CRYPT_21500, SWS_CRYPT_21523, SWS_CRYPT_00608, SWS_CRYPT_21514, SWS_CRYPT_00610, SWS_CRYPT_21800

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class KeyEncapsulatorPublicCtx.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated
| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated

| **<Configuration>**
|   C1) InstanceSpecifier = "wolfssl"
|   C2) CryptoAlgId = "KEM/RSA-2048"
|   C3) CryptoAlgId = "PBKDF2,SHA-224"
|   C4) CryptoAlgId = "KEYWRAP/AES-128"
|   C5) :ref:`KeyData-17`
|   C6) :ref:`KeyData-11`
|   C7) :ref:`KeyData-20`
|   C8) :ref:`KeyData-18`
|   C9) size_t = 0
|   C10) :ref:`KeyData-3`
|   C11) PrivateKey for C5: 0x308204a40201000282010100e0b14b99cd61cd3db9c2076668841324fa3174f33ce66ffd514394d34178d29a49493276b6777233e7d46a3e68bc7ca7e899e901d54f6dee0749c3e48ddf68685867ee2ae66df88eb563f6db137a9f6b175a112e0eda8368e88e45efe1ce14bc6016d52639627066af1872c72f60b9161c1d237eeb34b0f841b3f0896f9fe0e16b0f74352d101292cc464a7e7861bbeb86f6df6151cb265417c66c565ed8974bd8fc984d5ddfd4eb91a3d5234ce1b5467f3ade375f802ec07293f1236efa3068bc91b158551c875c5dc0a9d6fa321bf9421f08deac910e35c1c28549ee8eed8330cf70595ff70b94b49907e27698a9d911f7ac0706afcb1a4a39feb38b0a80490203010001028201001dbca92e4245c2d57bfba76210cc06029b502753b7c821a32b799fbd33c98b49db10226b1eac0143c8574ef652833b96374d034ef84daa5559c693f3f028d49716b82e87a3f682f25424563bd9409dcf9d08110500f73f74076f28e75e0199b1f29fa2f70b9a31190dec54e872a740e7a1b1e38c3d11bca8267deb842cef4262237ac875725068f32563b478aca8d6a99f34cb8876b97145b2e8529ec8adea83ead4ec63e3ff2d17a2ffefb05c902ca7a92168378c89f75c928fc4f0707e43487a4f47df70cae87e24272c136d3e98cf59066d41a3d038857d073d8b4d2c27b8f0ea6bfa50d263091a4a18c63f446bc9a61e8c4a688347b2435ec8e72eddaea702818100ea758d47882feccf4826a11d4e808fa02138144caf142e3591d7e25c91b8dec869145dd9ce604bdaad61a9d5b59f34ab151741638730ecc38df0711dfa70da6cb58ddba0bae1fa3561f2f20ae3a85a711a05828288109eb69b1226b12f057c5e554ad041539df3b5558d59c062a5f22f47c9bc9796a0c604e2f936fa5fb3b8db02818100f55608a0bbf228a3cac2075fcd51cee8dd66fe482592b5bc43052d21f2a585a9e662c4d2f8c31b9983c56aea0ee6065c2b7dba1b9e4c0b25c258c0ba29f9a20d832d8140c131778f7a5371cc8d02ea0b0827fa9e48b890446289fb9dc266b0e1126047d25e68b603e6c7b47070847dc829e431ba4b46f5b0ae47a9f54c6df2ab02818100e3e066f53c5f6029c2f590a85c5145c71c22565085e5f657a8ad8bdbeee220dde68b9e0000bec55b0023291f864bfbb3c066feedce4af603c72407bd5c596d62353f705492eee9f212863f4be8230bec5b9f394ec7126840110e1e3f1df5960055a3c62f8826bfe4e206e551c04f8bc8fa5c1009c1a3f7726e6c4c4c22d219fb02818100c1f40120295599615bf326e74b27a8bf1a01c9777a14d10e03a1fcfb409c30de8f9f77e11dff093bc51bf69911ac324cfda908cfbac67d6d9d8692deda3e5b29f991a9046b7753012001060f634f717dc535ee00e296de9ee1941a52af14863379569a912a47f7d57fc653d52c6ee20db3688f13ab5d6ef0fde6f3eb543ffbbf02818015db5a4df68597f27d1b85a9a580797e5da9f4c8cab81acf444b7b7bfe455f3cae97b82b99375cd994100e816b6ef033cdd87dcf12e215fe6a9ea3bb51572b52f82db695950f605e0aff91466003e4f4b7d8717327282bb69b691cf10f8adba8c751f008e5a8f77c6a49f0160cd6fe9571cf5ff90d144543aa3cce2c907a3e12
|   C12) AllowedUsageFlags = kAllowDataEncryption
|   C13) empty ReadOnlyMemRegion
|   C14) ReadOnlyMemRegion = 0x01160d4a34424826090a0b0c0d95017a1213
|   C15) int = 9
|   C16) CryptoAlgId = "AES-128"
|   C17) CryptoAlgId = "RSA-2048"
|   C18) InstanceSpecifier = "dummyCP"

**<QT-1 : KeyEncapsulatorPublicCtx SetKey>**

| **<Objective>**
| Verify the error handling of SetKey.

| **<Summary>**
| Instantiate a KeyEncapsulatorPublicCtx and  set a known key.
| Verify the implementation of errors and correct behaviour by calling SetKey().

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
      -  Create KeyEncapsulatorPublicCtx according to C2)
      -  Valid KeyEncapsulatorPublicCtx returned
      -  SWS_CRYPT_40967, SWS_CRYPT_20752, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21800
   *  -  [TS3]
      -  Import and instantiate a PublicKey according to C6)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS4]
      -  Set the instantiated PublicKey from TS3 on context created at TS2
      -  SetKey shall return kUsageViolation error
      -  SWS_CRYPT_03006, SWS_CRYPT_21815
   *  -  [TS5]
      -  Import and instantiate a PublicKey according to C7)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS6]
      -  Set the instantiated PublicKey from TS5 on context created at TS1
      -  SetKey shall return kIncompatibleObject error
      -  SWS_CRYPT_03006, SWS_CRYPT_21815
   *  -  [TS7]
      -  Import and instantiate a PublicKey according to C5)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS8]
      -  Set the instantiated PublicKey from TS7 on context created at TS1
      -  SetKey successful
      -  SWS_CRYPT_03006, SWS_CRYPT_21815

**<QT-2 : KeyEncapsulatorPublicCtx AddKeyingData>**

| **<Objective>**
| Verify the error handling of AddKeyingData.

| **<Summary>**
| Instantiate a KeyEncapsulatorPublicCtx and  set a known key.
| Verify the implementation of errors and correct behaviour by calling AddKeyingData().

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
      -  Create KeyEncapsulatorPublicCtx according to C2)
      -  Valid KeyEncapsulatorPublicCtx returned
      -  SWS_CRYPT_40967, SWS_CRYPT_20752, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21800
   *  -  [TS3]
      -  Import and instantiate a PublicKey according to C5)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS4]
      -  Set the instantiated PublicKey from TS3 on context created at TS2
      -  SetKey succesful
      -  SWS_CRYPT_03006, SWS_CRYPT_21815
   *  -  [TS5]
      -  Import and instantiate a PublicKey (RestrictedUseObject) according to C5)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS6]
      -  Call AddKeyingData with RestrictedUseObject from TS5
      -  AddKeyingData shall return kUsageViolation
      -  SWS_CRYPT_03000, SWS_CRYPT_21810
   *  -  [TS7]
      -  Import and instantiate a PublicKey (RestrictedUseObject) according to C8)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS8]
      -  Call AddKeyingData with the RestrictedUseObject from TS7
      -  AddKeyingData succesful
      -  SWS_CRYPT_03000, SWS_CRYPT_21810

**<QT-3 : KeyEncapsulatorPublicCtx Encapsulate>**

| **<Objective>**
| Verify the error handling of Encapsulate.

| **<Summary>**
| Instantiate a KeyEncapsulatorPublicCtx and set a known key.
| Verify the implementation of errors by calling Encapsulate().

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
      -  Create KeyEncapsulatorPublicCtx according to C2)
      -  Valid KeyEncapsulatorPublicCtx returned
      -  SWS_CRYPT_40967, SWS_CRYPT_20752, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21800
   *  -  [TS3]
      -  Create KeyDerivationFunctionCtx according to C3)
      -  Valid KeyDerivationFunctionCtx returned
      -  SWS_CRYPT_00601, SWS_CRYPT_20748, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21800
   *  -  [TS4]
      -  Call Encapsulate with the KeyDerivationFunctionCtx from TS3 and the algId from C4)
      -  Encapsulate shall return kUninitializedContext
      -  SWS_CRYPT_03002, SWS_CRYPT_21813
   *  -  [TS5]
      -  Import and instantiate a PublicKey according to C5)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS6]
      -  Set the instantiated PublicKey from TS5 on context created at TS2
      -  SetKey successful
      -  SWS_CRYPT_03006, SWS_CRYPT_21815
   *  -  [TS7]
      -  Call Encapsulate with the KeyDerivationFunctionCtx from TS3 and the algId from C4)
      -  Encapsulate shall return kUninitializedContext
      -  SWS_CRYPT_03002, SWS_CRYPT_21813
   *  -  [TS8]
      -  Import and instantiate a PublicKey (RestrictedUseObject) according to C8)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS9]
      -  Call AddKeyingData with the RestrictedUseObject from TS7
      -  AddKeyingData succesful
      -  SWS_CRYPT_03000, SWS_CRYPT_21810
   *  -  [TS10]
      -  Call Encapsulate with the KeyDerivationFunctionCtx from TS3 and C2
      -  Encapsulate shall return kInvalidArgument
      -  SWS_CRYPT_03002, SWS_CRYPT_21813

**<QT-4 : KeyEncapsulatorPublicCtx GetEncapsulatedSize>**

| **<Objective>**
| Verify if the output of GetEncapsulatedSize is the one expected - shall return the size of the encapsulated keying-data in Bytes. The interfaces shall return 0, if the size
| is unknown at this time, because the keying-data has not been set yet (encapsulation).


| **<Summary>**
| Instantiate a KeyEncapsulatorPublicCtx and  set a known key.
| Verify the implementation of errors and correct behaviour by calling GetEncapsulatedSize().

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
      -  Create KeyEncapsulatorPublicCtx according to C2)
      -  Valid KeyEncapsulatorPublicCtx returned
      -  SWS_CRYPT_40967, SWS_CRYPT_20752, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21800
   *  -  [TS3]
      -  Call GetEncapsulatedSize() on the context created at TS2
      -  GetEncapsulatedSize shall return 0
      -  SWS_CRYPT_03008, SWS_CRYPT_21818
   *  -  [TS4]
      -  Import and instantiate a PublicKey according to C5)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS5]
      -  Set the instantiated PublicKey from TS4 on context created at TS2
      -  SetKey succesful
      -  SWS_CRYPT_03006, SWS_CRYPT_21815
   *  -  [TS6]
      -  Import and instantiate a SymmetricKey according to C11)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS7]
      -  Call AddKeyingData with the RestrictedUseObject from TS6
      -  AddKeyingData succesful
      -  SWS_CRYPT_03000, SWS_CRYPT_21810
   *  -  [TS8]
      -  Create KeyDerivationFunctionCtx according to C3)
      -  Valid KeyDerivationFunctionCtx returned
      -  SWS_CRYPT_00601, SWS_CRYPT_20748, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21500, SWS_CRYPT_21800
   *  -  [TS9]
      -  Call Init() on the KDF context from TS8 with C13,C10 and C12
      -  Init() called succesfully
      -  SWS_CRYPT_40945, SWS_CRYPT_21523
   *  -  [TS10]
      -  Call AddSalt on the KDF context from TS8 with C14
      -  AddSalt was successful
      -  SWS_CRYPT_00608, SWS_CRYPT_21512
   *  -  [TS11]
      -  Call ConfigIterations on the KDF context from TS8 with C15
      -  Function shall return C15
      -  SWS_CRYPT_21514, SWS_CRYPT_00610
   *  -  [TS12]
      -  Call Encapsulate with the KeyDerivationFunctionCtx from TS8 and the algId from C4)
      -  Encapsulate succesful - shall return a valid byte-vector
      -  SWS_CRYPT_03002, SWS_CRYPT_21813
   *  -  [TS13]
      -  Write test details to log for use with external validator. Format is: "validate-<test_suite>.<test_case>:<json>" where <test_suite>.<test_case> are taken from googletest defintion(i.e. KeyEncapsulator.QT_4) and <json> is the test details encoded as JSON.
      -  n.a.
      -

**<QT-5 : KeyEncapsulatorPublicCtx GetExtensionService>**

| **<Objective>**
| Verify the error handling of GetExtensionService.

| **<Summary>**
| Instantiate a KeyEncapsulatorPublicCtx and call GetExtensionService() on it.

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
      -  Create KeyEncapsulatorPublicCtx according to C2)
      -  Valid KeyEncapsulatorPublicCtx returned
      -  SWS_CRYPT_40967, SWS_CRYPT_20752, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21800
   *  -  [TS3]
      -  Call GetExtensionService() on the context created at TS2
      -  Valid unique pointer to the ara::crypto::cryp::ExtensionService associated with this context returned
      -  SWS_CRYPT_03009, SWS_CRYPT_21802

**<QT-6 : SetKey Different Provider>**

| **<Objective>**
| Verify the error handling of SetKey if the key belongs to a different Provider.

| **<Summary>**
| Instantiate a KeyEncapsulatorPublicCtx and  set a known key that belongs to a different CryptoProvider.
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
      -  Create KeyEncapsulatorPublicCtx according to C2)
      -  Valid KeyEncapsulatorPublicCtx returned
      -  SWS_CRYPT_40967, SWS_CRYPT_20752, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21800
   *  -  [TS3]
      -  Load crypto provider using InstanceSpecifier from C17
      -  Valid instance returned
      -
   *  -  [TS4]
      -  Generate a private key using the crypto provider from C18, algId from C17 and kAllowKeyExporting
      -  Valid key returned
      -
   *  -  [TS5]
      -  Call GetPublicKey() on the key from TS4
      -  Valid key returned
      -
   *  -  [TS6]
      -  Set the key from TS5 on the KeyEncapsulatorPublicCtx from TS2
      -  SetKey shall return a CryptoErrc::kIncompatibleObject error
      -  SWS_CRYPT_03006, SWS_CRYPT_21815
