Key Agreement
==================================

.. test_spec:: KeyAgreement
	:id: TS_BT_KeyAgreement
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_40969, SWS_CRYPT_22500, SWS_CRYPT_10014, SWS_CRYPT_21300, SWS_CRYPT_10099, SWS_CRYPT_03300, SWS_CRYPT_03312, SWS_CRYPT_03313, SWS_CRYPT_29040, SWS_CRYPT_03301, SWS_CRYPT_23000, SWS_CRYPT_03302, SWS_CRYPT_23800, SWS_CRYPT_03303, SWS_CRYPT_10403, SWS_CRYPT_10401, SWS_CRYPT_20758, SWS_CRYPT_21312, SWS_CRYPT_21311, SWS_CRYPT_21302, SWS_CRYPT_21313, SWS_CRYPT_21301, SWS_CRYPT_10015, SWS_CRYPT_13105, SWS_CRYPT_01200, SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_01210, SWS_CRYPT_01211, SWS_CRYPT_22100, SWS_CRYPT_20746, SWS_CRYPT_22115, SWS_CRYPT_22116, SWS_CRYPT_22118, SWS_CRYPT_22110, SWS_CRYPT_22113, SWS_CRYPT_22101, SWS_CRYPT_40964, SWS_CRYPT_01659, SWS_CRYPT_01654, SWS_CRYPT_01657, SWS_CRYPT_23600, SWS_CRYPT_20744, SWS_CRYPT_23618, SWS_CRYPT_23623, SWS_CRYPT_23625, SWS_CRYPT_23601, SWS_CRYPT_21300, SWS_CRYPT_03304, SWS_CRYPT_03311, SWS_CRYPT_29041, SWS_CRYPT_21314, SWS_CRYPT_29042

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class KeyAgreementPrivateCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) InstanceSpecifier = "wolfssl"
|   C2) StringView = "ECDH-256"
|   C3) StringView = "CURVE25519"
|   C4) AllowedUsageFlags = kallowKeyAgreement
|   C5) :ref:`KeyData-32`
|   C6) :ref:`KeyData-36`
|   C7) :ref:`KeyData-33`
|   C8) :ref:`KeyData-37`
|   C9) :ref:`KeyData-34`
|   C10) :ref:`KeyData-35`
|   C11) :ref:`KeyData-38`
|   C12) StringView = "AES-128"
|   C13) AllowedUsageFlags = kAllowSignature
|   C14) StringView =  "CBC/AES-256/PKCS7"
|   C15) :ref:`KeyData-39`
|   C16) CryptoTransform = kEncrypt
|   C17) ReadOnlyMemRegion IV = "4a5d9d5ba4ce2de1728e3bf480350f25"
|   C18) ReadOnlyMemRegion Input plain text = "032e45326fa859a72ec235acff929b15d1372e30b207255f0611b8f785d764374152e0ac009e509e7ba30cd2f1778e113b64e135cf4e2292c75efe5288edfda4"
|   C19) ReadOnlyMemRegion Cipher-text = "9aaba2e022580e2980941065a7641e60fc993f3646ba9216848413ac7e66ee02e8d5191855f01870d0f9e6ddc0835884b35946bc59feb9456d4e8ce8aa7c142d1188709c0c45b4f810e0cf16b070e3e5"
|   C20) StringView = "CMAC/AES-128"
|   C21) :ref:`KeyData-40`
|   C22) ReadOnlyMemRegion Input plain-text = "e07e21c947d19e3376f09b3c1e161742"
|   C23) ReadOnlyMemRegion CMAC = "823fa3ef1690aabf84b3b6d16d5d47e3"
|   C24) InstanceSpecifier = "dummyCP"



**<Common test steps>**
|  CTS1) Load crypto provider using InstanceSpecifier from C1)
|  CTS2) Create a KeyAgreementPrivateCtx using CTS1 and C2

**<QT-1 : KeyAgreement GeneratePrivateKeyForKeyAgreement>**

| **<Objective>**
| Verify that GeneratePrivateKey supports generating private key instances matching the call to CryptoProvider::CreateKeyAgreementPrivateCtx

| **<Summary>**
| Instantiate a KeyAgreementPrivateCtx, generate a private key according to C2 and C3. A valid private key instance is expected.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Generate a private key with C3 and C4 using the crypto provider from CTS1
      -  Valid instance returned
      -  SWS_CRYPT_03300, SWS_CRYPT_13105

**<QT-2 : KeyAgreement SetKey>**

| **<Objective>**
| Verify the errors and correct behaviour when setting the key

| **<Summary>**
| Instantiate a KeyAgreementPrivateCtx and verify the expected errors and correct setting of the key using various keys

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Import and instantiate a PrivateKey according to C9)
      -  Valid instance returned
      -  SWS_CRYPT_03300, SWS_CRYPT_13105
   *  -  [TS2]
      -  Set the key from TS1 on the keyAgreementPrivateCtx from CTS2
      -  SetKey shall return a CryptoErrc::kUsageViolation error
      -  SWS_CRYPT_03312, SWS_CRYPT_21300
   *  -  [TS3]
      -  Import and instantiate a PrivateKey according to C10)
      -  Valid instance returned
      -
   *  -  [TS4]
      -  Set the key from [TS3] on the keyAgreementPrivateCtx from CTS2
      -  SetKey shall return a CryptoErrc::kIncompatibleObject error
      -
   *  -  [TS5]
      -  Import and instantiate a PrivateKey according to C5)
      -  Valid instance returned
      -
   *  -  [TS6]
      -  Set the key from TS5 on the keyAgreementPrivateCtx from CTS2
      -  keyAgreementPrivateCtx is initialized, no errors returned
      -
   *  -  [TS7]
      -  Call Reset() on the keyAgreementPrivateCtx from CTS2
      -  keyAgreementPrivateCtx is NOT initialized, no errors returned
      -  SWS_CRYPT_21314
   *  -  [TS8]
      -  Load crypto provider using InstanceSpecifier from C24
      -  Valid instance returned
      -
   *  -  [TS9]
      -  Generate a private key using the crypto provider from TS7,C3 and C4
      -  Valid key returned
      -
   *  -  [TS10]
      -  Set the key from TS8 on the keyAgreementPrivateCtx from CTS2
      -  SetKey shall return a CryptoErrc::kIncompatibleObject error
      -
      
**<QT-3 : KeyAgreement GetExtensionService>**

| **<Objective>**
| Verify GetExtensionService

| **<Summary>**
| Instantiate a KeyAgreementPrivateCtx and get the ara::crypto::cryp::ExtensionService associated with this context.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Call GetExtensionService() on the context from CTS2
      -  Valid instance returned
      -  SWS_CRYPT_03313, SWS_CRYPT_29040, SWS_CRYPT_29042

**<QT-4 : KeyAgreement AgreeSeed>**

| **<Objective>**
| Verify the error handling and correct behaviour for seed agreement

| **<Summary>**
| Instantiate a KeyAgreementPrivateCtx and verify the behaviour of seed agreement by passing it different public keys and via a StreamCipherCtx

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Import and instantiate a PublicKey according to C11)
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Using the context from CTS2 call AgreeSeed with the public key from TS1
      -  AgreeSeed() shall return a CryptoErrc::kUninitializedContext
      -
   *  -  [TS3]
      -  Import and instantiate a PrivateKey according to C5)
      -  Valid instance returned
      -
   *  -  [TS4]
      -  Set the key from TS3 on the context from CTS2
      -  setKey was succesfull
      -
   *  -  [TS5]
      -  Using the context from CTS2 call AgreeSeed with the public key from TS1
      -  AgreeSeed() shall return a CryptoErrc::kIncompatibleObject
      -
   *  -  [TS6]
      -  Import and instantiate a PublicKey according to C8)
      -  Valid instance returned
      -
   *  -  [TS7]
      -  Using the context from CTS2 call AgreeSeed with the public key from TS6
      -  valid unique pointer to a secretSeed is returned
      -
   *  -  [TS8]
      -  Create a StreamCipherCtx using CTS1 and C14
      -  valid instance returned
      -
   *  -  [TS9]
      -  Import and instantiate a SymmetricKey according to C15)
      -  Valid instance returned
      -
   *  -  [TS10]
      -  Set the key from TS9 and C16 on the context from TS8
      -  setKey was succesfull
      -
   *  -  [TS11]
      -  Call start() on the context from TS8 using C17
      -  start() was succesfull
      -
   *  -  [TS12]
      -  Call FinishBytes() on the context from TS8 using C18
      -  result matches C19
      -

**<QT-5 : KeyAgreement AgreeKey>**

| **<Objective>**
| Verify the error handling and correct behaviour for key agreement

| **<Summary>**
| Instantiate a KeyAgreementPrivateCtx,set a privateKey and verify the behaviour of key agreement by passing it different public keys.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Import and instantiate a PublicKey according to C11)
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Using the context from CTS2 call AgreeKey with the public key from TS1,C12 and C13
      -  AgreeKey() shall return a CryptoErrc::kUninitializedContext
      -
   *  -  [TS3]
      -  Import and instantiate a PrivateKey according to C7)
      -  Valid instance returned
      -
   *  -  [TS4]
      -  Set the key from TS3 on the context from CTS2
      -  setKey was succesfull
      -
   *  -  [TS5]
      -  Using the context from CTS2 call AgreeKey with the public key from TS1
      -  AgreeKey() shall return a CryptoErrc::kIncompatibleObject
      -
   *  -  [TS6]
      -  Import and instantiate a PublicKey according to C6)
      -  Valid instance returned
      -
   *  -  [TS7]
      -  Using the context from CTS2 call AgreeKey with the public key from TS6,C12 and C13
      -  valid SymmetricKey returned
      -
   *  -  [TS8]
      -  Create a MessageAuthnCodeCtx using the crypto provider from CTS1 and C20
      -  valid unique pointer to a MessageAuthnCodeCtx is returned
      -
   *  -  [TS9]
      -  Import and instantiate a SymmetricKey according to C21)
      -  Valid instance returned
      -
   *  -  [TS10]
      -  Set the key from TS9 on the context from TS8
      -  setKey was succesfull
      -
   *  -  [TS11]
      -  Call Start() on the MessageAuthnCodeCtx from TS8
      -  Start() was succesfull
      -
   *  -  [TS12]
      -  Call Update() on the MessageAuthnCodeCtx from TS8 with C22
      -  Start() was succesfull
      -
   *  -  [TS13]
      -  Call Finish() on the MessageAuthnCodeCtx from TS8
      -  valid signature object returned
      -
   *  -  [TS13]
      -  Call GetDigest() on the MessageAuthnCodeCtx from TS8
      -  result matches C23
      -
