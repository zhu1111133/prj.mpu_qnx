AuthCipherCtx
==================================

.. test_spec:: AuthnCipher
	:id: TS_BT_AuthCipher
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: PUB_AUTHCIPHERCTX, SB_EXE_CRYPTO_DAEMON,SB_LIB_ARA_CRYPTO, SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099, SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_01808, SWS_CRYPT_24714, SWS_CRYPT_24715, SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101, SWS_CRYPT_01808, SWS_CRYPT_23911, SWS_CRYPT_01800, SWS_CRYPT_20312, SWS_CRYPT_20313, SWS_CRYPT_20314, SWS_CRYPT_01801, SWS_CRYPT_01802, SWS_CRYPT_01803, SWS_CRYPT_01804, SWS_CRYPT_01805, SWS_CRYPT_23634, SWS_CRYPT_20100, SWS_CRYPT_20102, SWS_CRYPT_29010, SWS_CRYPT_20103, SWS_CRYPT_01807, SWS_CRYPT_01811, SWS_CRYPT_20316, SWS_CRYPT_20412, SWS_CRYPT_20414, SWS_CRYPT_21715, SWS_CRYPT_29012, SWS_CRYPT_23635, SWS_CRYPT_20760, SWS_CRYPT_20319, SWS_CRYPT_20723, SWS_CRYPT_EXT_00031, SWS_CRYPT_EXT_00032, SWS_CRYPT_EXT_00026

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class AuthCipherCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) :ref:`KeyData-28`
|   C2) StringView = "GCM/AES-128"
|   C3) ReadOnlyMemRegion emptyIV = ""
|   C4) ReadOnlyMemRegion IV = "0xcafebabefacedbaddecaf888"
|   C5) :ref:`KeyData-29`
|   C6) ReadOnlyMemRegion plainText = "0xd9313225f88406e5a55909c5aff5269a86a7a9531534f7da2e4c303d8a318a721c3c0c95956809532fcf0e2449a6b525b16aedf5aa0de657ba637b391aafd255"
|   C7) ReadOnlyMemRegion associatedData = "0x3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b1cd7f598ece23881b00e3ed0306"
|   C8) const std::uint8_t in = 0x88
|   C9) expectedCipherText = "0x42831ec2217774244b7221b784d0d49ce3aa212f2c02a4e035c17e2329aca12e21d514b25466931c7d8f6a5aac84aa051ba30b396a0aac973d58e091473f5985"
|   C10) std::uint8_t tag = "0x64c0232904af398a5b67c10b53a5024d"
|   C11) std::uint8_t tagWithoutAssociatedData = "0x4d5c2af327cd64a62cf35abd2ba6fab4"
|   C12) expectedCipherTextWithoutAssociatedData = "0x42831ec2217774244b7221b784d0d49ce3aa212f2c02a4e035c17e2329aca12e21d514b25466931c7d8f6a5aac84aa051ba30b396a0aac973d58e091473f5985"
|   C13) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|   C14) :ref:`KeyData-30`
|   C15) StringView = "AES-128"
|   C16) StringView = "GMAC_AES_128"
|   C17) ReadOnlyMemRegion emptyData = ""
|   C18) ReadOnlyMemRegion accumulatedAssociateData = "3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b1cd7f598ece23881b00e3ed0306887b0c785e27e8ad3f8223207104725dd4"
|   C19) ReadWriteMemRegion tag of size 32;
|   C20) ReadWriteMemRegion of size 5 to be used as small output buffer.

**<QT-1 : AuthCipher - Start-Errors>**

| **<Objective>**
| Verify Start`s error handling.

| **<Summary>**
| Instantiate a AuthCipherCtx and start the authenticated encryption process.
| Verify if the generated errors by calling Start() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Call start with the IV from C3 -> AuthCipherCtx::Start(C3)
      -  The function shall return kUninitializedContext
      -  SWS_CRYPT_01808, SWS_CRYPT_24714
   *  -  [TS4]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS5]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS4 and CryptoTransform::kEncrypt-> AuthCipherCtx::SetKey(TS3, kEncrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01808, SWS_CRYPT_23911
   *  -  [TS6]
      -  Call start with the IV from C3 -> AuthCipherCtx::Start(C3)
      -  The function shall return kInvalidInputSize
      -  SWS_CRYPT_01808, SWS_CRYPT_24714
   *  -  [TS7]
      -  Generate a SecretSeed according to C15 and kAllowExport (CryptoProvider->GeneraSeed)
      -  Valid unique pointer to the generated secret seed object returned
      -  SWS_CRYPT_20723, SWS_CRYPT_40962
   *  -  [TS8]
      -  Call start with the secret seed from TS7 -> AuthCipherCtx::Start(TS7)
      -  The function shall return kUsageViolation
      -  SWS_CRYPT_01808, SWS_CRYPT_24715
   *  -  [TS9]
      -  Call Reset () -> AuthCipherCtx::Reset()
      -  No errors returned, AuthCipherCtx is not initialized
      -  SWS_CRYPT_20414

**<QT-2 : AuthCipher - SetKey-Errors>**

| **<Objective>**
| Verify SetKey`s error handling.

| **<Summary>**
| Instantiate a AuthCipherCtx and initialize the context with a known key.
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
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS4]
      -  Import and instantiate a SymmetricKey according to C14)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015
   *  -  [TS5]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kDecrypt-> AuthCipherCtx::SetKey(TS3, kDecrypt)
      -  The function shall return kUsageViolation
      -  SWS_CRYPT_01808, SWS_CRYPT_23911
   *  -  [TS6]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS4 and CryptoTransform::kEncrypt-> AuthCipherCtx::SetKey(TS4, kEncrypt)
      -  The function shall return kUsageViolation
      -  SWS_CRYPT_01808, SWS_CRYPT_23911
   *  -  [TS7]
      -  Import and instantiate a SymmetricKey according to C5)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS8]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS7 and CryptoTransform::kEncrypt-> AuthCipherCtx::SetKey(TS7, kEncrypt)
      -  The function shall return kIncompatibleObject
      -  SWS_CRYPT_01808, SWS_CRYPT_23911

**<QT-3 : AuthCipher - UpdateAssociatedData-Errors>**

| **<Objective>**
| Verify UpdateAssociatedData`s error handling.

| **<Summary>**
| Instantiate a AuthCipherCtx and update the MAC calculation with the associated data.
| Verify if the generated errors by calling UpdateAssociatedData() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS4]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kEncrypt-> AuthCipherCtx::SetKey(TS3, kEncrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911
   *  -  [TS5]
      -  Call UpdateAssociatedData() with the ReadOnlyMemRegion from C7 -> AuthCipherCtx::UpdateAssociatedData(C7)
      -  The function shall return kProcessingNotStarted
      -  SWS_CRYPT_01800, SWS_CRYPT_20313, SWS_CRYPT_01801, SWS_CRYPT_01802
   *  -  [TS6]
      -  Import and instantiate a SymmetricKey according to C5)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS7]
      -  Call UpdateAssociatedData() with the RestrictedUseObject from TS6 -> AuthCipherCtx::UpdateAssociatedData(TS6)
      -  The function shall return kProcessingNotStarted
      -  SWS_CRYPT_01800, SWS_CRYPT_20312, SWS_CRYPT_01801, SWS_CRYPT_01802
   *  -  [TS8]
      -  Call UpdateAssociatedData() with the std::uint8_t from C8 -> AuthCipherCtx::UpdateAssociatedData(C8)
      -  The function shall return kProcessingNotStarted
      -  SWS_CRYPT_01800, SWS_CRYPT_20314, SWS_CRYPT_01801, SWS_CRYPT_01802
   *  -  [TS9]
      -  Call start with the IV from C4 -> AuthCipherCtx::Start(C4)
      -  No errors returned, AuthCipherCtx is started
      -  SWS_CRYPT_01808, SWS_CRYPT_24715
   *  -  [TS10]
      -  Call ProcessConfidentialData() with C6 -> AuthCipherCtx::ProcessConfidentialData(C6)
      -  No errors, valid byte vector returned
      -  SWS_CRYPT_01803, SWS_CRYPT_01804, SWS_CRYPT_01805, SWS_CRYPT_23634
   *  -  [TS11]
      -  Call UpdateAssociatedData() with C7 -> AuthCipherCtx::UpdateAssociatedData(C7)
      -  The function shall return kInvalidUsageOrder
      -  SWS_CRYPT_01800, SWS_CRYPT_20313, SWS_CRYPT_01801, SWS_CRYPT_01802
   *  -  [TS12]
      -  Call UpdateAssociatedData() the RestrictedUseObject from TS6 -> AuthCipherCtx::UpdateAssociatedData(TS6)
      -  The function shall return kInvalidUsageOrder
      -  SWS_CRYPT_01800, SWS_CRYPT_20312, SWS_CRYPT_01801, SWS_CRYPT_01802
   *  -  [TS13]
      -  Call UpdateAssociatedData() with C8 -> AuthCipherCtx::UpdateAssociatedData(C8)
      -  The function shall return kInvalidUsageOrder
      -  SWS_CRYPT_01800, SWS_CRYPT_20314, SWS_CRYPT_01801, SWS_CRYPT_01802

**<QT-4 : AuthCipher - ProcessConfidentialData-kEncrypt - With Associated Data>**

| **<Objective>**
| Generate an Authenticated Encryption with Associated Data (AEAD).

| **<Summary>**
| Instantiate a AuthCipherCtx and update the MAC calculation with the associated data, also encrypt the provided plaintext data and return the ciphertext.
| Verify if the generated ciphertext matches the expected chiphertext.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS4]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kEncrypt-> AuthCipherCtx::SetKey(TS3, kEncrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911
   *  -  [TS5]
      -  Call start with the IV from C4 -> AuthCipherCtx::Start(C4)
      -  No errors, AuthCipherCtx is started
      -  SWS_CRYPT_01808, SWS_CRYPT_24715
   *  -  [TS6]
      -  Call UpdateAssociatedData() with the ReadOnlyMemRegion from C7 -> AuthCipherCtx::UpdateAssociatedData(C7)
      -  No errors, the MAC calculation is updated with the associated data
      -  SWS_CRYPT_01800, SWS_CRYPT_20313, SWS_CRYPT_01801, SWS_CRYPT_01802
   *  -  [TS7]
      -  Call UpdateAssociatedData() with the std::uint8_t from C8 -> AuthCipherCtx::UpdateAssociatedData(C8)
      -  No errors, the MAC calculation is updated with the associated data
      -  SWS_CRYPT_01800, SWS_CRYPT_20314, SWS_CRYPT_01801, SWS_CRYPT_01802
   *  -  [TS8]
      -  Import and instantiate a SymmetricKey according to C5)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS9]
      -  Call UpdateAssociatedData() with the RestrictedUseObject from TS8 -> AuthCipherCtx::UpdateAssociatedData(C5)
      -  No errors, the MAC calculation is updated with the associated data
      -  SWS_CRYPT_01800, SWS_CRYPT_20312, SWS_CRYPT_01801, SWS_CRYPT_01802
   *  -  [TS10]
      -  Call ProcessConfidentialData() with C6 -> AuthCipherCtx::ProcessConfidentialData(C6)
      -  No errors, the provided plaintext is encrypted and returned.
      -  SWS_CRYPT_01803, SWS_CRYPT_01804, SWS_CRYPT_01805, SWS_CRYPT_23634
   *  -  [TS11]
      -  Compare the ciphertext from TS10 with the expected ciphertext from C9
      -  Ciphertext from TS6 must be equal with ciphertext from C9
      -
   *  -  [TS12]
      -  Create a signature with the CryptoProvider from TS1 using C10, C16 and the key from TS3 -> CryptoProvider.CreateSignature(C10,C16,TS3)
      -  Valid unique pointer to the signature object created
      -  SWS_CRYPT_20760
   *  -  [TS13]
      -  Call Check() on the AuthCipherCtx from TS2 using the signature from TS12
      -  TRUE returned
      -  SWS_CRYPT_20319
   *  -  [TS14]
      -  Call GetDigest() on the AuthCipherCtx from TS2-> AuthCipherCtx::GetDigest()
      -  Valid digest returned
      -  SWS_CRYPT_20316, SWS_CRYPT_01811
   *  -  [TS15]
      -  Compare the digest from TS14 with the tag from C10
      -  Digest from TS14 must be equal with tag from C10
      -
   *  -  [TS16]
      -  Call GetDigest() on the AuthCipherCtx from TS2 with offset=2
      -  Valid digest returned
      -  SWS_CRYPT_20316, SWS_CRYPT_01811
   *  -  [TS17]
      -  Compare the digest from TS16 with the tag from C10(without the first 2 bytes)
      -  Digest from TS16 must be equal with tag from C10(without the first 2 bytes)
      -
   *  -  [TS18]
      -  Call GetDigest() on the AuthCipherCtx from TS2 with offset bigger than digest size
      -  Empty digest(i.e. size=0) returned
      -  SWS_CRYPT_20316, SWS_CRYPT_01811
   *  -  [TS19]
      -  Call GetDigestService() on the AuthCipherCtx from TS2
      -  Valid unique pointer to the DigestService
      -  SWS_CRYPT_20102, SWS_CRYPT_29010
   *  -  [TS20]
      -  Call GetDigestSize() on the DigestService from TS19
      -  The returned size must be 16
      -  SWS_CRYPT_29012
   *  -  [TS21]
      -  Call GetMaxAssociatedDataSize() on the AuthCipherCtx from TS2
      -  The returned size must be 16
      -  SWS_CRYPT_20103

**<QT-5 : AuthCipher - ProcessConfidentialData-kDecrypt - With Associated Data>**

| **<Objective>**
| Generate an Authenticated Decryption with Associated Data (AEAD).

| **<Summary>**
| Instantiate a AuthCipherCtx and update the MAC calculation with the associated data, also decrypt the provided ciphertext data and return the plaintext.
| Verify if the provided ciphertext matches the expected plaintext.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C14)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015
   *  -  [TS4]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kDecrypt-> AuthCipherCtx::SetKey(TS3, kDecrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911, SWS_CRYPT_20412
   *  -  [TS5]
      -  Call start with the IV from C4 -> AuthCipherCtx::Start(C4)
      -  No errors, AuthCipherCtx is started
      -  SWS_CRYPT_01808, SWS_CRYPT_24715
   *  -  [TS6]
      -  Call UpdateAssociatedData() with the ReadOnlyMemRegion from C7 -> AuthCipherCtx::UpdateAssociatedData(C7)
      -  No errors, the MAC calculation is updated with the associated data
      -  SWS_CRYPT_01800, SWS_CRYPT_20313, SWS_CRYPT_01801, SWS_CRYPT_01802
   *  -  [TS7]
      -  Call UpdateAssociatedData() with the std::uint8_t from C8 -> AuthCipherCtx::UpdateAssociatedData(C8)
      -  No errors, the MAC calculation is updated with the associated data
      -  SWS_CRYPT_01800, SWS_CRYPT_20314, SWS_CRYPT_01801, SWS_CRYPT_01802
   *  -  [TS8]
      -  Import and instantiate a SymmetricKey according to C5)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS9]
      -  Call UpdateAssociatedData() with the RestrictedUseObject from TS8 -> AuthCipherCtx::UpdateAssociatedData(TS8)
      -  No errors, the MAC calculation is updated with the associated data
      -  SWS_CRYPT_01800, SWS_CRYPT_20312, SWS_CRYPT_01801, SWS_CRYPT_01802
   *  -  [TS10]
      -  Call ProcessConfidentialData() with C9 and C11 -> AuthCipherCtx::ProcessConfidentialData(C9, C11)
      -  The function shall return kAuthTagNotValid
      -  SWS_CRYPT_01803, SWS_CRYPT_01804, SWS_CRYPT_01805, SWS_CRYPT_23634
   *  -  [TS11]
      -  Call ProcessConfidentialData() with C9 and C10-> AuthCipherCtx::ProcessConfidentialData(C9, C10)
      -  No errors, the provided ciphertext is decrypted and returned.
      -  SWS_CRYPT_01803, SWS_CRYPT_01804, SWS_CRYPT_01805, SWS_CRYPT_23634
   *  -  [TS12]
      -  Compare the plaintext from TS11 with the expected plaintext from C6
      -  Plaintext from TS11 must be equal with plaintext from C6
      -

**<QT-6 : AuthCipher - ProcessConfidentialData-kEncrypt - Without Associated Data>**

| **<Objective>**
| Generate an Authenticated Encryption without Associated Data.

| **<Summary>**
| Instantiate a AuthCipherCtx and generate an Authenticated Encryption(AE).
| Verify if the generated ciphertext matches the expected ciphertext.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015
   *  -  [TS4]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kEncrypt-> AuthCipherCtx::SetKey(TS3, kEncrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911
   *  -  [TS5]
      -  Call start with the IV from C4 -> AuthCipherCtx::Start(C4)
      -  No errors returned, AuthCipherCtx is started
      -  SWS_CRYPT_01808, SWS_CRYPT_24715
   *  -  [TS6]
      -  Call ProcessConfidentialData() with C6 -> AuthCipherCtx::ProcessConfidentialData(C6)
      -  No errors, the provided plaintext is encrypted and returned.
      -  SWS_CRYPT_01803, SWS_CRYPT_01804, SWS_CRYPT_01805, SWS_CRYPT_23634
   *  -  [TS7]
      -  Compare the ciphertext from TS6 with the expected ciphertext from C12
      -  Ciphertext from TS6 must be equal with ciphertext from C12
      -
   *  -  [TS8]
      -  Call GetDigest() on the AuthCipherCtx from TS2-> AuthCipherCtx::GetDigest()
      -  Valid digest returned
      -  SWS_CRYPT_01811, SWS_CRYPT_20316
   *  -  [TS9]
      -  Compare the digest from TS8 with the tag from C11
      -  Digest from TS8 must be equal with tag from c11
      -

**<QT-7 : AuthCipher - ProcessConfidentialData-kDecrypt - Without Associated Data>**

| **<Objective>**
| Generate an Authenticated Encryption without Associated Data.

| **<Summary>**
| Instantiate a AuthCipherCtx and generate an Authenticated Encryption(AE).
| Verify if the decrypted ciphertext matches the expected plaintext.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C14)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015
   *  -  [TS4]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kDecrypt-> AuthCipherCtx::SetKey(TS3, kDecrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911
   *  -  [TS5]
      -  Call start with the IV from C4 -> AuthCipherCtx::Start(C4)
      -  No errors returned, AuthCipherCtx is started
      -  SWS_CRYPT_01808, SWS_CRYPT_24715
   *  -  [TS6]
      -  Call ProcessConfidentialData() with C12 and C11 -> AuthCipherCtx::ProcessConfidentialData(C12, C11)
      -  No errors, the provided plaintext is decrypted and returned.
      -  SWS_CRYPT_01803, SWS_CRYPT_01804, SWS_CRYPT_01805, SWS_CRYPT_23634
   *  -  [TS7]
      -  Compare the plaintext from TS6 with the expected plaintext from C6
      -  Plaintext from TS6 must be equal with plaintext from C6
      -

**<QT-8 : AuthCipher - GetTransformation>**

| **<Objective>**
| Verify GetTransformation().

| **<Summary>**
| Instantiate a AuthCipherCtx, initialize the context with a known key and get the current CryptoTransform.
| Verify if the current CryptoTansform is correctly  set.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS4]
      -  Import and instantiate a SymmetricKey according to C14)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015
   *  -  [TS5]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kEncrypt-> AuthCipherCtx::SetKey(TS3, kEncrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911
   *  -  [TS6]
      -  Call GetTransformation() -> AuthCipherCtx::GetTransformation()
      -  Current transformation should be CryptoTransform::kEncrypt
      -  SWS_CRYPT_21715
   *  -  [TS7]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS4 and CryptoTransform::kDecrypt-> AuthCipherCtx::SetKey(TS4, kDecrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911
   *  -  [TS8]
      -  Call GetTransformation() -> AuthCipherCtx::GetTransformation()
      -  Current transformation should be CryptoTransform::kDecrypt
      -  SWS_CRYPT_21715

**<QT-9 : AuthCipher - ProcessConfidentialData()-kDecrypt - Without Associated Data>**

| **<Objective>**
| Generate an Authenticated Encryption without Associated Data.

| **<Summary>**
| Instantiate a AuthCipherCtx and generate an Authenticated Encryption(AE).
| Verify if the decrypted ciphertext matches the expected plaintext.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C14)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015
   *  -  [TS4]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kDecrypt-> AuthCipherCtx::SetKey(TS3, kDecrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911
   *  -  [TS5]
      -  Call start with the IV from C4 -> AuthCipherCtx::Start(C4)
      -  No errors returned, AuthCipherCtx is started
      -  SWS_CRYPT_01808, SWS_CRYPT_24715
   *  -  [TS6]
      -  Declare a ReadWriteMemRegion using C12 -> ReadWriteMemRegion = C12
      -  Valid ReadWriteMemRegion
      -
   *  -  [TS7]
      -  Call ProcessConfidentialData() with the ReadWriteMemRegion from TS6 and C11 -> AuthCipherCtx::ProcessConfidentialData(TS6, C11)
      -  No errors, the provided plaintext is encrypted and overwritten on the ReadWriteMemRegion from TS6.
      -  SWS_CRYPT_01803, SWS_CRYPT_01804, SWS_CRYPT_01805, SWS_CRYPT_23635
   *  -  [TS8]
      -  Compare the plaintext from the ReadWriteMemRegion from TS6 with the expected plaintext from C6
      -  Plaintext from TS6 must be equal with plaintext from C6
      -

**<QT-10 : AuthCipher - ProcessSingleShot-kEncrypt - With Associated Data>**

| **<Objective>**
| Generate an Authenticated Encryption by sending a single request to daemon.

| **<Summary>**
| Instantiate an AuthCipherCtx and call ProcessSingleShot, which will update the MAC calculation with the associated data, also encrypt the provided plaintext data and return the ciphertext.
| Verify if the generated ciphertext matches the expected chiphertext.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS4]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kEncrypt-> AuthCipherCtx::SetKey(TS3, kEncrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911
   *  -  [TS5]
      -  Declare a ReadWriteMemRegion using C17 -> ReadWriteMemRegion = C17
      -  Valid ReadWriteMemRegion
      -
   *  -  [TS6]
      -  Call ProcessSingleShot with the plain text from C6), the ReadWriteMemRegion from TS5, associated data from C18), C19 and IV from C4) ->AuthCipherCtx::ProcessSingleShot(C6, TS5, C18, C19, C4)
      -  No errors, the provided plaintext is encrypted and overwritten on the ReadWriteMemRegion from TS6.
      -
   *  -  [TS7]
      -  Compare the output data from TS6 with the expected ciphertext from C9
      -  Output data from TS6 must be equal with ciphertext from C9
      -
   *  -  [TS8]
      -  Create a signature with the CryptoProvider from TS1 using C16, C10 and the key from TS3 -> CryptoProvider.CreateSignature(C16,C10,TS3)
      -  Valid unique pointer to the signature object created
      -  SWS_CRYPT_20760
   *  -  [TS9]
      -  Call Check() on the AuthCipherCtx from TS2 using the signature from TS8
      -  TRUE returned
      -  SWS_CRYPT_20319
   *  -  [TS10]
      -  Call GetDigest() on the AuthCipherCtx from TS2-> AuthCipherCtx::GetDigest()
      -  Valid digest returned
      -  SWS_CRYPT_20316, SWS_CRYPT_01811
   *  -  [TS11]
      -  Compare the digest from TS14 with the tag from C10
      -  Digest from TS14 must be equal with tag from C10
      -
   *  -  [TS12]
      -  Call GetDigest() on the AuthCipherCtx from TS2 with offset=2
      -  Valid digest returned
      -  SWS_CRYPT_20316, SWS_CRYPT_01811
   *  -  [TS13]
      -  Compare the digest from TS12 with the tag from C10(without the first 2 bytes)
      -  Digest from TS16 must be equal with tag from C10(without the first 2 bytes)
      -
   *  -  [TS14]
      -  Call GetDigest() on the AuthCipherCtx from TS1 with offset bigger than digest size
      -  Empty digest(i.e. size=0) returned
      -  SWS_CRYPT_20316, SWS_CRYPT_01811
   *  -  [TS15]
      -  Call GetDigestService() on the AuthCipherCtx from TS2
      -  Valid unique pointer to the DigestService
      -  SWS_CRYPT_20102, SWS_CRYPT_29010
   *  -  [TS16]
      -  Call GetDigestSize() on the DigestService from TS15
      -  The returned size must be 16
      -  SWS_CRYPT_29012
   *  -  [TS17]
      -  Call GetMaxAssociatedDataSize() on the AuthCipherCtx from TS2
      -  The returned size must be 16
      -  SWS_CRYPT_20103

**<QT-11 : AuthCipher - ProcessSingleShot-kEncrypt - Without Associated Data>**

| **<Objective>**
| Generate an Authenticated Encryption without Associated Data by sending a single request to daemon.

| **<Summary>**
| Instantiate a AuthCipherCtx and generate an Authenticated Encryption(AE).
| Verify if the generated ciphertext matches the expected ciphertext.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015
   *  -  [TS4]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kEncrypt-> AuthCipherCtx::SetKey(TS3, kEncrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911
   *  -  [TS5]
      -  Declare a ReadWriteMemRegion using C17 -> ReadWriteMemRegion = C17
      -  Valid ReadWriteMemRegion
      -
   *  -  [TS6]
      -  Call ProcessSingleShot with the plain text from C6), the ReadWriteMemRegion from TS5,C17 ,C19 and IV from C4) -> AuthCipherCtx::ProcessSingleShot(C6, TS5, C17, C19, C4)
      -  No errors, the provided plaintext is encrypted and overwritten on the ReadWriteMemRegion from TS5.
      -
   *  -  [TS7]
      -  Compare the ciphertext from TS6 with the expected ciphertext from C12
      -  Ciphertext from TS6 must be equal with ciphertext from C12
      -
   *  -  [TS8]
      -  Call GetDigest() on the AuthCipherCtx from TS1-> AuthCipherCtx::GetDigest()
      -  Valid digest returned
      -  SWS_CRYPT_01811, SWS_CRYPT_20316
   *  -  [TS9]
      -  Compare the digest from TS8 with the tag from C11
      -  Digest from TS8 must be equal with tag from c11
      -

**<QT-12 : AuthCipher - ProcessSingleShot-kDecrypt - With Associated Data>**

| **<Objective>**
| Generate an Authenticated Decryption with Associated Data (AEAD) by sending a single request to daemon.

| **<Summary>**
| Instantiate a AuthCipherCtx and update the MAC calculation with the associated data, also decrypt the provided ciphertext data and return the plaintext.
| Verify if the provided ciphertext matches the expected plaintext.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C14)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015
   *  -  [TS4]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kDecrypt-> AuthCipherCtx::SetKey(TS3, kDecrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911, SWS_CRYPT_20412
   *  -  [TS5]
      -  Declare a ReadOnlyMemRegion using C9, a ReadWriteMemRegion using C17 and another ReadWriteMemRegion using C10 -> ReadOnlyMemRegion = C9, ReadWriteMemRegion = C17, ReadWriteMemRegion = C10
      -  Valid ReadWriteMemRegions and ReadOnlyMemRegion
      -
   *  -  [TS6]
      -  Call ProcessSingleShot with the ReadOnlyMemRegion for C9 from TS5, the ReadWriteMemRegions for C17 and C10 from TS5, associated data from C18) and IV from C4) -> AuthCipherCtx::ProcessSingleShot(C9, C17, C18, C4)
      -  No errors, the provided ciphertext is decrypted and overwritten on the ReadWriteMemRegion for C17 from TS5.
      -
   *  -  [TS7]
      -  Compare the output data from TS6 with the plaintext from C6
      -  Plaintext from TS6 must be equal with plaintext from C6
      -

**<QT-13 : AuthCipher - ProcessSingleShot-kDecrypt - Without Associated Data>**

| **<Objective>**
| Generate an Authenticated Decryption without Associated Data (AEAD) by sending a single request to daemon.n.

| **<Summary>**
| Instantiate a AuthCipherCtx and generate an Authenticated Decryption.
| Verify if the decrypted ciphertext matches the expected plaintext.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C14)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS4]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kDecrypt-> AuthCipherCtx::SetKey(TS3, kDecrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911
   *  -  [TS5]
      -  Declare a ReadOnlyMemRegion using C12, a ReadWriteMemRegion using C17 and another ReadWriteMemRegion using C11 -> ReadOnlyMemRegion = C12, ReadWriteMemRegion = C17, ReadWriteMemRegion = C11
      -  Valid ReadWriteMemRegions and ReadOnlyMemRegion
      -
   *  -  [TS6]
      -  Call ProcessSingleShot with the ReadOnlyMemRegion for C12 from TS5, the ReadWriteMemRegions for C17 and C11 from TS5, associated data from C18) and IV from C4) -> AuthCipherCtx::ProcessSingleShot(C9, C17, C18, C4)
      -  No errors, the provided ciphertext is decrypted and overwritten on the ReadWriteMemRegion for C17 from TS5.
      -
   *  -  [TS7]
      -  Compare the output data from TS6 with the plaintext from C6
      -  Plaintext from TS6 must be equal with plaintext from C6
      -
      
**<QT-14 : AuthCipher - ProcessSingleShot - ErrorHandling>**

| **<Objective>**
| Verify the error handling for ProcessSingleShot

| **<Summary>**
| Instantiate an AuthCipherCtx and call ProcessSingleShot with various eronous data.
| Verify if ProcessSingleShot api returns the correct errors.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C13 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a AuthCipherCtx according to C2) -> CryptoProvider->CreateAuthCipherCtx(C2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_20100
   *  -  [TS3]
      -  Call ProcessSingleShot with empty data ->AuthCipherCtx::ProcessSingleShot({}, {}, {}, {}, ara::core::nullopt)
      -  kInvalidUsageOrder is returned.
      -  SWS_CRYPT_EXT_00026
   *  -  [TS4]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13101
   *  -  [TS5]
      -  Initialize the AuthCipherCtx from TS2 with the key from TS3 and CryptoTransform::kEncrypt-> AuthCipherCtx::SetKey(TS3, kEncrypt)
      -  AuthCipherCtx is initialized
      -  SWS_CRYPT_01807, SWS_CRYPT_23911
   *  -  [TS6]
      -  Call ProcessSingleShot with the plain text from C6), C19 ,C20, associated data from C18) and IV from C4) ->AuthCipherCtx::ProcessSingleShot(C6, C19, C20, C18, C4)
      -  kInsufficientCapacity is returned.
      -  SWS_CRYPT_EXT_00026
   *  -  [TS7]
      -  Call ProcessSingleShot with the plain text from C6), 64 byte output buffer ,C20, associated data from C18) and IV from C4)
      -  kInsufficientCapacity is returned.
      -  SWS_CRYPT_EXT_00026
   *  -  [TS8]
      -  Call ProcessSingleShot with the plain text from C6), 64 byte output buffer ,64 byte output buffer, associated data from C18) and nullopt)
      -  kMissingArgument is returned.
      -  SWS_CRYPT_EXT_00026

