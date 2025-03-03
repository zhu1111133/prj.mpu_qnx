KeyDerivationFunction PBKDF2
============================

.. test_spec:: KeyDerivationFunctionPBKDF2
	:id: TS_BT_KeyDerivationFunctionPBKDF2
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: PUB_KEYDERIVATIONFUNCTIONCTX, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_00608, SWS_CRYPT_00601, SWS_CRYPT_10301, SWS_CRYPT_20721, SWS_CRYPT_00603, SWS_CRYPT_00609, SWS_CRYPT_00610, SWS_CRYPT_00611, SWS_CRYPT_40944, SWS_CRYPT_40945, SWS_CRYPT_40946, SWS_CRYPT_21500, SWS_CRYPT_20748, SWS_CRYPT_21513, SWS_CRYPT_21514, SWS_CRYPT_21515, SWS_CRYPT_21516, SWS_CRYPT_21524, SWS_CRYPT_21521, SWS_CRYPT_21523, SWS_CRYPT_21525, SWS_CRYPT_21501, SWS_CRYPT_21500, SWS_CRYPT_21517, SWS_CRYPT_21519, SWS_CRYPT_21520, SWS_CRYPT_21512

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class KeyDerivationFunctionCtx for the PBKDF2 algorithm.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|   C2) StringView = "PBKDF2,SHA-1"
|   C3) ReadOnlyMemRegion = "73616c7453414c5473616c7453414c5473616c7453414c5473616c7453414c5473616c74"
|   C4) ReadOnlyMemRegion = {}
|   C5) :ref:`KeyData-41`
|   C6) :ref:`KeyData-42`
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
|   C19) :ref:`KeyData-45`
|   C20) ReadOnlyMemRegion "79656c6c6f77207375626d6172696e65"
|   C21) ReadOnlyMemRegion "9740760e911e400e61669d3c30e79e2c"
|   C22) ReadOnlyMemRegion "c56f0eb455ec53c0bef7078b6dcbb894"
|   C23) ReadOnlyMemRegion "c02f029dc1e8b5244cb598c0b85a2803"
|   C24) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP"
|   Cx) Link for test data https://www.ietf.org/rfc/rfc6070.txt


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
      -  SWS_CRYPT_00601, SWS_CRYPT_00603, SWS_CRYPT_20748, SWS_CRYPT_21500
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
      -  SWS_CRYPT_40944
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

**<QT-4 : KeyDerivationFunction AddSecretSalt>**

| **<Objective>**
| Verify AddSecretSalt

| **<Summary>**
| Instantiate a KeyDerivationFunctionCtx, add secret salt data and verify the expected behaviour.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Import a SecretSeed according to C5)
      -  Valid SecretSeed returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_21501
   *  -  [TS2]
      -  call AddSecretSalt on the kdf context from CTS2 using the secret seed from TS1
      -  AddSecretSalt shall return a CryptoErrc::kInvalidInputSize error
      -  SWS_CRYPT_00609, SWS_CRYPT_21513
   *  -  [TS3]
      -  Import a SecretSeed according to C6)
      -  Valid SecretSeed returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS4]
      -  call AddSecretSalt on the kdf context from CTS2 using the secret seed from TS3
      -  AddSecretSalt called succesfully
      -  SWS_CRYPT_00609, SWS_CRYPT_21513

**<QT-5 : KeyDerivationFunction GetTargetAllowedUsage>**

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
      -  SWS_CRYPT_40946
   *  -  [TS5]
      -  Call GetTargetAllowedUsage() on the kdf context from CTS2
      -  result matches (C15 | C12 | C11)
      -  SWS_CRYPT_40946, SWS_CRYPT_21521
   *  -  [TS6]
      -  Call Init() on the kdf context from CTS2 using C4, C9 and C12
      -  Init was succesfull
      -  SWS_CRYPT_40945, SWS_CRYPT_21523
   *  -  [TS7]
      -  Call GetTargetAllowedUsage() on the kdf context from CTS2
      -  result matches C12
      -  SWS_CRYPT_40946, SWS_CRYPT_21521

**<QT-6 : KeyDerivationFunction DeriveKey>**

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
      -  SWS_CRYPT_00601, SWS_CRYPT_00603, SWS_CRYPT_20748, SWS_CRYPT_21500
   *  -  [TS2]
      -  Import a SymmetricKey according to C19
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Call SetSourceKeyMaterial() on the kdf context from CTS2 using the key from TS2
      -  SetSourceKeyMaterial called succesfully
      -  SWS_CRYPT_40944
   *  -  [TS4]
      -  call Init on the kdf context from TS1 using C4 , C9 and C12
      -  Init called succesfully
      -  SWS_CRYPT_40945, SWS_CRYPT_21523
   *  -  [TS5]
      -  call AddSalt on the kdf context from TS1 using C3
      -  AddSalt called succesfully
      -  SWS_CRYPT_00608, SWS_CRYPT_21512
   *  -  [TS6]
      -  Call ConfigIterations on the kdf context from TS1 using C17
      -  ConfigIterations was succesfull
      -  SWS_CRYPT_00610, SWS_CRYPT_21514
   *  -  [TS7]
      -  Call DeriveKey on the kdf context from TS1 with isSession = false and isExportable = true
      -  valid SymmetricKey unique pointer returned
      -  SWS_CRYPT_00611, SWS_CRYPT_21515
   *  -  [TS8]
      -  Create a SymmetricBlockCipherCtx using CTS1 and C10
      -  valid SymmetricBlockCipherCtx unique pointer returned
      -  SWS_CRYPT_20742, SWS_CRYPT_40963
   *  -  [TS9]
      -  Set de derived key from TS7 on the context created at TS8 using CryptoTransform::kEncrypt
      -  valid SymmetricKey unique pointer returned
      -  SWS_CRYPT_01502
   *  -  [TS10]
      -  Call ProcessBlocks on the context from TS8 using C20
      -  valid cipher text returned
      -
   *  -  [TS11]
      -  Compare the cipher text from TS10 with C21
      -  result matches C18
      -
   *  -  [TS12]
      -  Call GetExtensionService() on the context from TS1
      -  Valid unique pointer to the ExtensionService instance returned
      -  [SWS_CRYPT_21517]
   *  -  [TS13]
      -  Call GetKeyIdSize() on the context from TS1
      -  KeyIdSize must be
      -  [SWS_CRYPT_21519]
   *  -  [TS14]
      -  Call GetTargetAlgId() on the context from TS1
      -  KeyIdSize must be equal with AlgId from C9
      -  [SWS_CRYPT_21520]

**<QT-7 : KeyDerivationFunction DeriveSeed>**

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
      -  SWS_CRYPT_00601, SWS_CRYPT_00603, SWS_CRYPT_20748, SWS_CRYPT_21500
   *  -  [TS2]
      -  Import a SymmetricKey according to C19
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Import a SecretSeed according to C8
      -  Valid SecretSeed returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS4]
      -  Call SetSourceKeyMaterial() on the kdf context from TS1 using the symmetric key from TS2
      -  SetSourceKeyMaterial called succesfully
      -  SWS_CRYPT_40944
   *  -  [TS5]
      -  Call Init on the kdf context from TS1 using C4 , C9 and C12
      -  Init called succesfully
      -  SWS_CRYPT_40945, SWS_CRYPT_21523
   *  -  [TS6]
      -  Call AddSecretSalt on the kdf context from TS1 using the secret seed from TS3
      -  AddSecretSalt called succesfully
      -  SWS_CRYPT_00609, SWS_CRYPT_21513
   *  -  [TS7]
      -  Call ConfigIterations on the kdf context from TS1 using C17
      -  ConfigIterations was succesfull
      -  SWS_CRYPT_00610, SWS_CRYPT_21514
   *  -  [TS8]
      -  Call DeriveSeed on the kdf context from TS1 with isSession = false and isExportable = true
      -  valid SecretSeed unique pointer returned
      -  SWS_CRYPT_00611, SWS_CRYPT_21516
   *  -  [TS9]
      -  Create a SymmetricAuthCipherCtx using CTS1 and C16
      -  valid SymmetricBlockCipherCtx unique pointer returned
      -  SWS_CRYPT_20742, SWS_CRYPT_40963
   *  -  [TS10]
      -  Import a SymmetricKey according to C7)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS11]
      -  Set the symmetric key from TS10 on the context created at TS9 using CryptoTransform::kEncrypt
      -  valid SymmetricKey unique pointer returned
      -  SWS_CRYPT_01502
   *  -  [TS12]
      -  Call Start on the context from TS9 using the derived seed from TS8
      -  Start succesfully called
      -  SWS_CRYPT_01808, SWS_CRYPT_24715
   *  -  [TS13]
      -  Call ProcessConfidentialData on the context from TS9 using C20
      -  No errors, the provided plaintext is encrypted and returned.
      -  SWS_CRYPT_01803, SWS_CRYPT_01804, SWS_CRYPT_01805, SWS_CRYPT_23634
   *  -  [TS14]
      -  Compare the cipher text from TS13 with C22
      -  The two of them must be equal
      -
   *  -  [TS15]
      -  Call GetDigest on the context from TS9
      -  Valid digest returned
      -  SWS_CRYPT_01804, SWS_CRYPT_20316
   *  -  [TS16]
      -  Compare the digest from TS15 with C23
      -  result matches C23
      -

**<QT-8 : SetSourceKeyMaterial DifferentProvider>**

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
      -  SWS_CRYPT_10301, SWS_CRYPT_20721
   *  -  [TS4]
      -  Call SetSourceKeyMaterial on the KDF from TS1 using the Key from TS3
      -  SetSourceKeyMaterial shall return a CryptoErrc::kIncompatibleObject error
      -  SWS_CRYPT_21525, SWS_CRYPT_40944
