KeyDerivationFunction HKDF
==========================

.. test_spec:: KeyDerivationFunctionHKDF
	:id: TS_BT_KeyDerivationFunctionHKDF
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: PUB_KEYDERIVATIONFUNCTIONCTX, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_00608, SWS_CRYPT_00601, SWS_CRYPT_00603, SWS_CRYPT_00609, SWS_CRYPT_00610, SWS_CRYPT_00611, SWS_CRYPT_40944, SWS_CRYPT_40945, SWS_CRYPT_40946, SWS_CRYPT_21500, SWS_CRYPT_20748, SWS_CRYPT_21513, SWS_CRYPT_21514, SWS_CRYPT_21515, SWS_CRYPT_21516, SWS_CRYPT_21524, SWS_CRYPT_21521, SWS_CRYPT_21523, SWS_CRYPT_21525, SWS_CRYPT_21501, SWS_CRYPT_21500, SWS_CRYPT_21512, SWS_CRYPT_EXT_00006, SWS_CRYPT_EXT_00007

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class KeyDerivationFunctionCtx for the HKDF algorithm.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|   C2) StringView = "HKDF,SHA-256"
|   C3) ReadOnlyMemRegion = "000102030405060708090a0b0c"
|   C4) ReadOnlyMemRegion = {}
|   C7) :ref:`KeyData-28`
|   C8) :ref:`KeyData-43`
|   C9) StringView = "AES-256"
|   C10) StringView = "ECB/AES-256/PKCS7"
|   C11) AllowedUsageFlags kAllowDerivedDataEncryption
|   C12) AllowedUsageFlags kAllowDataEncryption
|   C14) AllowedUsageFlags = kAllowKdfMaterialAnyUsage
|   C15) AllowedUsageFlags = kAllowKdfMaterial
|   C16) StringView = "GCM/AES-128"
|   C17) uint8_t iterations = 4096;
|   C18) :ref:`KeyData-44`
|   C19) :ref:`KeyData-56`
|   C20) ReadOnlyMemRegion "79656c6c6f77207375626d6172696e65"
|   C21) ReadOnlyMemRegion "9740760e911e400e61669d3c30e79e2c"
|   C22) ReadOnlyMemRegion "c56f0eb455ec53c0bef7078b6dcbb894"
|   C23) ReadOnlyMemRegion "c02f029dc1e8b5244cb598c0b85a2803"
|   C24) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP"
|   C25) ReadOnlyMemRegion "f0f1f2f3f4f5f6f7f8f9"
|   Cx) Link for HKDF test data https://www.rfc-editor.org/rfc/rfc5869.html#appendix-A.1

| **<Common test steps>**
|  CTS1) Load crypto provider using InstanceSpecifier from C1)
|  CTS2) Create a KeyDerivationFunctionCtx using CTS1 and C2


**<QT-1 : KeyDerivationFunction SetSourceKeyMaterial>**

| **<Objective>**
| Verify SetSourceKeyMaterial

| **<Summary>**
| Instantiate a KeyDerivationFunctionCtx and set the data from a configured key.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a new KeyDerivationFunctionCtx with the same configuration as CTS2
      -  Valid KeyDerivationFunctionCtx returned
      -  SWS_CRYPT_00601, SWS_CRYPT_00603, SWS_CRYPT_20748, SWS_CRYPT_21500, SWS_CRYPT_EXT_00006, SWS_CRYPT_EXT_00007
   *  -  [TS2]
      -  Import a SymmetricKey according to C7)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Call SetSourceKeyMaterial() on the kdf context from TS1 using the key from TS2
      -  SetSourceKeyMaterial shall return a CryptoErrc::kUsageViolation error
      -  SWS_CRYPT_40944, SWS_CRYPT_21500, SWS_CRYPT_21525
   *  -  [TS4]
      -  Import a SymmetricKey according to C18)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS5]
      -  Call SetSourceKeyMaterial() on the kdf context from TS1 using the key from TS4
      -  SetSourceKeyMaterial called succesfully
      -  SWS_CRYPT_40944, SWS_CRYPT_21525

**<QT-2 : KeyDerivationFunction Init>**

| **<Objective>**
| Verify Init

| **<Summary>**
| Instantiate a KeyDerivationFunctionCtx and verify the expected errors and correct behaviour of Init

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Import a SymmetricKey according to C19)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS2]
      -  Call SetSourceKeyMaterial() on the kdf context from CTS2 using the key from TS1
      -  SetSourceKeyMaterial called succesfully
      -  SWS_CRYPT_40944, SWS_CRYPT_21525
   *  -  [TS3]
      -  call Init on the kdf context from CTS2 using C4, C9 and C15
      -  Init shall return a CryptoErrc::kUsageViolation error
      -  SWS_CRYPT_40945, SWS_CRYPT_21523
   *  -  [TS4]
      -  call Init on the kdf context from CTS2 using C4 , C9 and C12
      -  Init called succesfully
      -  SWS_CRYPT_40945, SWS_CRYPT_21523

**<QT-3 : KeyDerivationFunction AddSalt>**

| **<Objective>**
| Verify  AddSalt

| **<Summary>**
| Instantiate a KeyDerivationFunctionCtx, add salt data and verify the expected behaviour.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  call AddSalt on the kdf context from CTS2 using C4
      -  AddSalt return a CryptoErrc::kInvalidInputSize error
      -  SWS_CRYPT_00608
   *  -  [TS2]
      -  call AddSalt on the kdf context from CTS2 using C3
      -  AddSalled called succesfully
      -  SWS_CRYPT_00608

**<QT-4 : KeyDerivationFunction GetTargetAllowedUsage>**

| **<Objective>**
| Verify GetTargetAllowedUsage

| **<Summary>**
| Instantiate a KeyDerivationFunctionCtx and get the allowedUsage for different scenarios.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Call Reset() on the kdf context from CTS2
      -  Reset() called succesfully
      -  SWS_CRYPT_21524
   *  -  [TS2]
      -  Call GetTargetAllowedUsage() on the kdf context from CTS2
      -  result matches C14
      -  SWS_CRYPT_40946, SWS_CRYPT_21521
   *  -  [TS3]
      -  Import a SecretSeed according to C8)
      -  Valid SecretSeed returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS4]
      -  Call SetSourceKeyMaterial() on the kdf context from CTS2 using the secred seed from TS3
      -  SetSourceKeyMaterial called succesfully
      -  SWS_CRYPT_40946, SWS_CRYPT_21525
   *  -  [TS5]
      -  Call GetTargetAllowedUsage() on the kdf context from CTS2
      -  result matches (C15 | C12 | C11)
      -  SWS_CRYPT_40946
   *  -  [TS6]
      -  Call Init() on the kdf context from CTS2 using C4, C9 and C12
      -  Init was succesfull
      -  SWS_CRYPT_40945, SWS_CRYPT_21523
   *  -  [TS7]
      -  Call GetTargetAllowedUsage() on the kdf context from CTS2
      -  result matches C12
      -  SWS_CRYPT_40946

**<QT-5 : KeyDerivationFunction DeriveKey>**

| **<Objective>**
| Verify the expected behaviour of key derivation

| **<Summary>**
| Instantiate a KeyDerivationFunctionCtx,configure it and verify the results via a SymmetricKeyWrapperCtx.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a new KeyDerivationFunctionCtx with the same configuration as CTS2
      -  Valid KeyDerivationFunctionCtx returned
      -  SWS_CRYPT_00601, SWS_CRYPT_00603, SWS_CRYPT_20748, SWS_CRYPT_21500, SWS_CRYPT_EXT_00006, SWS_CRYPT_EXT_00007
   *  -  [TS2]
      -  Import a SymmetricKey according to C19
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Call SetSourceKeyMaterial() on the kdf context from CTS2 using the key from TS2
      -  SetSourceKeyMaterial called succesfully
      -  SWS_CRYPT_40944, SWS_CRYPT_21525
   *  -  [TS4]
      -  call Init on the kdf context from TS1 using C4, C9, C12, C25
      -  Init called succesfully
      -  SWS_CRYPT_40945, SWS_CRYPT_21523
   *  -  [TS5]
      -  call AddSalt on the kdf context from TS1 using C3
      -  AddSalt called succesfully
      -  SWS_CRYPT_00608, SWS_CRYPT_21512
   *  -  [TS6]
      -  Call DeriveKey on the kdf context from TS1 with isSession = false and isExportable = true
      -  valid SymmetricKey unique pointer returned
      -  SWS_CRYPT_00611, SWS_CRYPT_21515
   *  -  [TS7]
      -  Create a SymmetricBlockCipherCtx using CTS1 and C10
      -  valid SymmetricBlockCipherCtx unique pointer returned
      -  SWS_CRYPT_20742, SWS_CRYPT_40963
   *  -  [TS8]
      -  Set de derived key from TS7 on the context created at TS8 using CryptoTransform::kEncrypt
      -  valid SymmetricKey unique pointer returned
      -  SWS_CRYPT_01502
   *  -  [TS9]
      -  Call ProcessBlocks on the context from TS8 using C20
      -  valid cipher text returned
      -
   *  -  [TS10]
      -  Compare the cipher text from TS10 with C21
      -  result matches C18
      -

**<QT-6 : KeyDerivationFunction DeriveSeed>**

| **<Objective>**
| Verify the expected behaviour of seed derivation

| **<Summary>**
| Instantiate a KeyDerivationFunctionCtx,configure it and verify the results via a SymmetricKeyWrapperCtx.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a new KeyDerivationFunctionCtx with the same configuration as CTS2
      -  Valid KeyDerivationFunctionCtx unique pointer returned.
      -  SWS_CRYPT_00601, SWS_CRYPT_00603, SWS_CRYPT_20748, SWS_CRYPT_21500, SWS_CRYPT_EXT_00006, SWS_CRYPT_EXT_00007
   *  -  [TS2]
      -  Import a SymmetricKey according to C19
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Call SetSourceKeyMaterial() on the kdf context from TS1 using the symmetric key from TS2
      -  SetSourceKeyMaterial called succesfully
      -  SWS_CRYPT_40944, SWS_CRYPT_21525
   *  -  [TS4]
      -  Call Init on the kdf context from TS1 using C4, C9, C12, C25
      -  Init called succesfully
      -  SWS_CRYPT_40945, SWS_CRYPT_21523
   *  -  [TS5]
      -  Call AddSecretSalt on the kdf context from TS1 using C3
      -  AddSalt called succesfully
      -  SWS_CRYPT_00609, SWS_CRYPT_21513
   *  -  [TS6]
      -  Call ConfigIterations on the kdf context from TS1 using C17
      -  ConfigIterations was succesfull
      -  SWS_CRYPT_00610, SWS_CRYPT_21514
   *  -  [TS7]
      -  Call DeriveSeed on the kdf context from TS1 with isSession = false and isExportable = true
      -  valid SecretSeed unique pointer returned
      -  SWS_CRYPT_00611, SWS_CRYPT_21516, SWS_CRYPT_21501
   *  -  [TS8]
      -  Create a SymmetricAuthCipherCtx using CTS1 and C16
      -  valid SymmetricBlockCipherCtx unique pointer returned
      -  SWS_CRYPT_20742, SWS_CRYPT_40963
   *  -  [TS9]
      -  Import a SymmetricKey according to C7)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS10]
      -  Set the symmetric key from TS10 on the context created at TS8 using CryptoTransform::kEncrypt
      -  valid SymmetricKey unique pointer returned
      -  SWS_CRYPT_01502
   *  -  [TS11]
      -  Call Start on the context from TS9 using the derived seed from TS7
      -  Start succesfully called
      -  SWS_CRYPT_01808, SWS_CRYPT_24715
   *  -  [TS12]
      -  Call ProcessConfidentialData on the context from TS8 using C20
      -  No errors, the provided plaintext is encrypted and returned.
      -  SWS_CRYPT_01803, SWS_CRYPT_01804, SWS_CRYPT_01805, SWS_CRYPT_23634
   *  -  [TS13]
      -  Compare the cipher text from TS12 with C22
      -  The two of them must be equal
      -
   *  -  [TS14]
      -  Call GetDigest on the context from TS8
      -  Valid digest returned
      -  SWS_CRYPT_01804, SWS_CRYPT_20316
   *  -  [TS15]
      -  Compare the digest from TS14 with C23
      -  result matches C22
      -

**<QT-7 : SetSourceKeyMaterial DifferentProvider>**

| **<Objective>**
| Verify the error handling of SetSourceKeyMaterial if the key belongs to a different Provider.

| **<Summary>**
| Instantiate a KeyDerivationFunctionCtx and set the data from a configured key that belongs to a different CryptoProvider.
| Verify if the generated errors by calling SetSourceKeyMaterial() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a KDF following CTS1 and CTS2
      -  Valid KDF returned
      -  SWS_CRYPT_40944, SWS_CRYPT_21500
   *  -  [TS2]
      -  Load crypto provider using InstanceSpecifier from C24
      -  Valid instance returned
      -
   *  -  [TS3]
      -  Generate a symmetric key using the crypto provider from TS2, C9 and C13
      -  Valid key returned
      -
   *  -  [TS4]
      -  Call SetSourceKeyMaterial on the KDF from TS1 using the Key from TS3
      -  SetSourceKeyMaterial shall return a CryptoErrc::kIncompatibleObject error
      -  SWS_CRYPT_21525, SWS_CRYPT_40944
