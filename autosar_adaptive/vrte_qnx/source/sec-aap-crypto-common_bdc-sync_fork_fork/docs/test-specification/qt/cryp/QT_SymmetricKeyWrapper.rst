Symmetric Key Wrapper
==================================

.. test_spec:: SymmetricKeyWrapper
	:id: TS_BT_SymmetricKeyWrapper
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: PUB_SYMMETRICKEYWRAPPERCTX, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON,SWS_CRYPT_00901, SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099, SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13109, SWS_CRYPT_23800, SWS_CRYPT_40965, SWS_CRYPT_20743, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_02121, SWS_CRYPT_24013, SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123, SWS_CRYPT_02105, SWS_CRYPT_24014, SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123, SWS_CRYPT_01659, SWS_CRYPT_23623, SWS_CRYPT_01654, SWS_CRYPT_23625, SWS_CRYPT_01657, SWS_CRYPT_23618, SWS_CRYPT_02108, SWS_CRYPT_24015, SWS_CRYPT_02109, SWS_CRYPT_02107, SWS_CRYPT_24002, SWS_CRYPT_24016, SWS_CRYPT_24002, SWS_CRYPT_24019, SWS_CRYPT_29046, SWS_CRYPT_29049, SWS_CRYPT_29048

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class SymmetricKeyWrapperCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|   C2) StringView = "KEYWRAP/AES-128"
|   C3) CryptoTransform::kDecrypt
|   C4) CryptoTransform::kEncrypt
|   C5) ReadOnlyMemRegion emptyMemRegion = {}
|   C6) :ref:`KeyData-23`
|   C7) :ref:`KeyData-24`
|   C8) :ref:`KeyData-25`
|   C9) expectedWrappedKey = {0x1F, 0xA6, 0x8B, 0x0A, 0x81, 0x12, 0xB4, 0x47, 0xAE, 0xF3, 0x4B, 0xD8, 0xFB, 0x5A, 0x7B, 0x82, 0x9D, 0x3E, 0x86, 0x23, 0x71, 0xD2, 0xCF, 0xE5}
|   C10) ReadOnlyMemRegion plainText = "0x5c,0x33,0x7d,0xe5,0xca,0xf3,0x5d,0x18,0xed,0x90,0xb5,0xcd,0xdf,0xce,0x00,0x1c"
|   C11) ReadOnlyMemRegion expectedCipherText = "0x02,0x50,0xd7,0x00,0x1f,0xa9,0x43,0xe7,0x18,0xca,0x0c,0xb7,0x72,0xec,0x88,0xc5"
|   C12) ReadOnlyMemRegion IV = { 0xE7,0xCC,0x8D,0x8C,0xED,0xE6,0x2B,0xE6,0xE7,0xCC,0x8D,0x8C,0xED,0xE6,0x2B,0xE6 }
|   C13) StringView = "CTR/AES-128"
|   C14) StringView = "AES-128"
|   C15) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP"
|   C16) :ref:`KeyData-57`

**<QT-1 : SymmetricKeyWrapper CalculateWrappedKeySize>**

| **<Objective>**
| Verify the size of the wrapped key based on a key length.

| **<Summary>**
| Instantiate a SymmetricKeyWrapperCtx, generate a symmetric key and calculate the wrapped key size based on the payload size of the key.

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
      -  Import and instantiate a SymmetricKey according to C6 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13109
   *  -  [TS3]
      -  Create SymmetricKeyWrapperCtx according to C2 (CreateSymmetricKeyWrapperCtx))
      -  Valid SymmetricKeyWrapperCtx returned
      -  SWS_CRYPT_40965, SWS_CRYPT_20743, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS4]
      -  Calculate the wrapped key size by passing the payload size of the key from [TS1] in bits (SymmetricKeyWrapperCtx::CalculateWrappedKeySize)
      -  Valid size returned
      -  SWS_CRYPT_02121, SWS_CRYPT_24013

**<QT-2 : SymmetricKeyWrapper SetKey>**

| **<Objective>**
| Verify the errors and correct behaviour when setting the key-encryption-key

| **<Summary>**
| Instantiate a SymmetricKeyWrapperCtx, generate a symmetric key and verify the expected errors and correct setting of the key-encryption-key.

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
      -  Import and instantiate a SymmetricKey according C6 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13109, SWS_CRYPT_23800
   *  -  [TS3]
      -  Create SymmetricKeyWrapperCtx according to C2 (CreateSymmetricKeyWrapperCtx)
      -  Valid SymmetricKeyWrapperCtx returned
      -  SWS_CRYPT_40965, SWS_CRYPT_20743, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS4]
      -  Set the key from [TS2] with C3 (SymmetricKeyWrapperCtx::SetKey)
      -  SetKey shall return a CryptoErrorDomain::kUsageViolation error
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018
   *  -  [TS5]
      -  Set the key from [TS2] with C4 (SymmetricKeyWrapperCtx::SetKey)
      -  SetKey was succesfull
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018

**<QT-3 : SymmetricKeyWrapper WrapKeyMaterial>**

| **<Objective>**
| Verify the errors and correct behaviour when wrapping a key material using the key-encryption-key

| **<Summary>**
| Instantiate a SymmetricKeyWrapperCtx and generate symmetric keys with different configurations in order to verify the expected errors and correct behaviour of the key wrapping mechanism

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
      -  Import and instantiate a SymmetricKey according to C6 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13109, SWS_CRYPT_23800
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C7 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13110, SWS_CRYPT_23800
   *  -  [TS4]
      -  Import and instantiate a key according to C16 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated key object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13110, SWS_CRYPT_23800
   *  -  [TS5]
      -  Create SymmetricKeyWrapperCtx according to C2 (CreateSymmetricKeyWrapperCtx)
      -  Valid SymmetricKeyWrapperCtx returned
      -  SWS_CRYPT_40965, SWS_CRYPT_20743, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS6]
      -  Call SymmetricKeyWrapperCtx::WrapKeyMaterial with the key from [TS3]
      -  WrapKeyMaterial shall return a CryptoErrorDomain::kUninitializedContext error
      -  SWS_CRYPT_02105, SWS_CRYPT_24014
   *  -  [TS7]
      -  Set the key from [TS2] using C4 (SymmetricKeyWrapperCtx::SetKey)
      -  SetKey was succesfull
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123
   *  -  [TS8]
      -  Call SymmetricKeyWrapperCtx::WrapKeyMaterial with the key from [TS3]
      -  WrapKeyMaterial shall return a CryptoErrorDomain::kUsageViolation error
      -  SWS_CRYPT_02105, SWS_CRYPT_24014
   *  -  [TS9]
      -  Call SymmetricKeyWrapperCtx::WrapKeyMaterial with the key from [TS4]
      -  WrapKeyMaterial shall return a CryptoErrorDomain::kInvalidInputSize error
      -  SWS_CRYPT_02105, SWS_CRYPT_24014
   *  -  [TS10]
      -  Import and instantiate a SymmetricKey according to C8 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13109, SWS_CRYPT_23800
   *  -  [TS11]
      -  Call SymmetricKeyWrapperCtx::WrapKeyMaterial with the key from [TS10]
      -  Valid byte vector that matches the wrapped key from C9
      -  SWS_CRYPT_02105, SWS_CRYPT_24014
   *  -  [TS12]
      -  Call SymmetricKeyWrapperCtx::GetExtensionService()
      -  Valid unique ptr to the ExtensionService returned
      -  SWS_CRYPT_24002
   *  -  [TS13]
      -  Call GetAllowedUsage on the ExtensionService from TS12
      -  Valid unique ptr to the ExtensionService returned
      -  SWS_CRYPT_29046
   *  -  [TS14]
      -  Call IsKeyAvailable() on the ExtensionService from TS12
      -  True returned
      -  SWS_CRYPT_29049
   *  -  [TS15]
      -  Call IsKeyBitLengthSupported() on the ExtensionService from TS12 using the size of the AlgId from C2 as a parameter -> hint : use KeySizeFromAlgId(C2)
      -  True returned
      -  SWS_CRYPT_29048
   *  -  [TS16]
      -  Call SymmetricKeyWrapperCtx::Reset()
      -  The context now isn`t initialized hint -> use SymmetricKeyWrapperCtx::IsInitialized()
      -  SWS_CRYPT_24019

**<QT-4 : SymmetricKeyWrapper UnwrapKey>**

| **<Objective>**
| Verify the correct behaviour when Unwrapping into a key

| **<Summary>**
| Instantiate a SymmetricKeyWrapperCtx wrap a key material and unwrap it in order to verify the correct behaviour of the key Unwrapping mechanism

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
      -  Import and instantiate a SymmetricKey according to C7 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13110, SWS_CRYPT_23800
   *  -  [TS3]
      -  Create SymmetricKeyWrapperCtx according to C2 (CreateSymmetricKeyWrapperCtx)
      -  Valid SymmetricKeyWrapperCtx returned
      -  SWS_CRYPT_40965, SWS_CRYPT_20743, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS4]
      -  Set the key from [TS2] using C3 (SymmetricKeyWrapperCtx::SetKey)
      -  SetKey was succesfull
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123
   *  -  [TS5]
      -  Unwrap the key from C9 using C14 and kAllowDataEncryption -> SymmetricKeyWrapperCtx::UnwrapKey(C9, C14, kAllowDataEncryption)
      -  UnwrapKey shall return a valid unique pointer to a RestrictedUseObject
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123, SWS_CRYPT_24016
   *  -  [TS6]
      -  Create a StreamCipherCtx according to C13
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744
   *  -  [TS7]
      -  Initialize the StreamCipherCtx from TS6 with the Unwraped key from TS5
      -  StreamCipherCtx is initialized
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS8]
      -  Start the encryption process using the IV from C12-> StreamCipher::Start(C12)
      -  StreamCipherCtx is started no errors returned
      -  SWS_CRYPT_01654, SWS_CRYPT_23625
   *  -  [TS9]
      -  Encrypt the message from C10 -> StreamCipherCtx::FinishBytes(10)
      -  Valid vector of bytes that contains the encrypted message returned
      -  SWS_CRYPT_01657, SWS_CRYPT_23618
   *  -  [TS10]
      -  Compare the cipher text from TS9 with the expected cipher text from C11
      -  Cipher text from TS9 should be equal with the expected cipher text from C11
      -

**<QT-5 : SymmetricKeyWrapper UnwrapKeyErrors>**

| **<Objective>**
| Verify the errors when Unwrapping into a key

| **<Summary>**
| Instantiate a SymmetricKeyWrapperCtx wrap a key material and unwrap it in order to verify the expected errors of the key Unwrapping mechanism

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
      -  Import and instantiate a SymmetricKey according to C6 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13109, SWS_CRYPT_23800
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C7 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13110, SWS_CRYPT_23800
   *  -  [TS4]
      -  Create SymmetricKeyWrapperCtx according to C2 (CreateSymmetricKeyWrapperCtx)
      -  Valid SymmetricKeyWrapperCtx returned
      -  SWS_CRYPT_40965, SWS_CRYPT_20743, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS5]
      -  Call SymmetricKeyWrapperCtx::UnwrapKey with C5, C2 and kAllowKeyImporting
      -  UnwrapKey shall return a CryptoErrorDomain::kUninitializedContext error
      -  SWS_CRYPT_02109
   *  -  [TS6]
      -  Set the key from [TS2] using C4 (SymmetricKeyWrapperCtx::SetKey)
      -  SetKey was succesfull
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123
   *  -  [TS7]
      -  Call SymmetricKeyWrapperCtx::UnwrapKey with C5, C2 and kAllowKeyImporting
      -  UnwrapKey shall return a CryptoErrorDomain::kUsageViolation error
      -  SWS_CRYPT_02109
   *  -  [TS8]
      -  Set the key from [TS3] using C3 (SymmetricKeyWrapperCtx::SetKey)
      -  SetKey was succesfull
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123
   *  -  [TS9]
      -  Call SymmetricKeyWrapperCtx::UnwrapKey with C8, C2 and C5
      -  CryptoErrorDomain::KInvalidInputSize is returned
      -  SWS_CRYPT_02109
   *  -  [TS10]
      -  Call SymmetricKeyWrapperCtx::UnwrapKey with data not aligned properly(e.g. size=42), C2 and kAllowKeyImporting
      -  CryptoErrorDomain::KInvalidInputSize is returned
      -  SWS_CRYPT_02109

**<QT-6 : SymmetricKeyWrapper UnwrapSeed>**

| **<Objective>**
| Verify the errors and correct behaviour when Unwrapping a secretSeed

| **<Summary>**
| Instantiate a SymmetricKeyWrapperCtx wrap a secret seed and unwrap it in order to verify the correct behaviour of the seed Unwrapping mechanism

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
      -  Import and instantiate a SymmetricKey according to C6 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13109, SWS_CRYPT_23800
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C7 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13110, SWS_CRYPT_23800
   *  -  [TS4]
      -  Create SymmetricKeyWrapperCtx according to C2 (CreateSymmetricKeyWrapperCtx)
      -  Valid SymmetricKeyWrapperCtx returned
      -  SWS_CRYPT_40965, SWS_CRYPT_20743, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS5]
      -  Set the key from [TS2] using C4 (SymmetricKeyWrapperCtx::SetKey)
      -  SetKey was succesfull
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123
   *  -  [TS6]
      -  Generate a SecretSeed according to C14 and kAllowExport (CryptoProvider::GeneraSeed)
      -  Valid unique pointer to the generated secret seed object returned
      -  SWS_CRYPT_20723, SWS_CRYPT_40962
   *  -  [TS7]
      -  Call SymmetricKeyWrapperCtx::WrapKeyMaterial with the seed from [TS6]
      -  Valid byte vector returned
      -  SWS_CRYPT_02105, SWS_CRYPT_24014
   *  -  [TS8]
      -  Set the key from [TS3] using C3 (SymmetricKeyWrapperCtx::SetKey)
      -  SetKey was succesfull
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123
   *  -  [TS9]
      -  Call SymmetricKeyWrapperCtx::UnwrapSeed with the byte vector from [TS7], C2 and kAllowKeyImporting
      -  UnwrapSeed shall return a valid unique pointer to a RestrictedUseObject
      -  SWS_CRYPT_02108, SWS_CRYPT_24015

**<QT-7 : SymmetricKeyWrapper UnwrapSeedErrors>**

| **<Objective>**
| Verify the errors when Unwrapping into a secret seed

| **<Summary>**
| Instantiate a SymmetricKeyWrapperCtx wrap a seed and unwrap it in order to verify the expected errors of the seed Unwrapping mechanism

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
      -  Import and instantiate a SymmetricKey according to C6 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13109, SWS_CRYPT_23800
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C7 (ImportSecuredObjFromFile)
      -  Valid unique pointer to the generated SymmetricKey object returned
      -  SWS_CRYPT_10301, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_10015, SWS_CRYPT_13110, SWS_CRYPT_23800
   *  -  [TS4]
      -  Create SymmetricKeyWrapperCtx according to C2 (CreateSymmetricKeyWrapperCtx))
      -  Valid SymmetricKeyWrapperCtx returned
      -  SWS_CRYPT_40965, SWS_CRYPT_20743, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS5]
      -  Call SymmetricKeyWrapperCtx::UnwrapSeed with C5, C2 and kAllowKeyImporting
      -  WrapKeyMaterial shall return a CryptoErrorDomain::kUninitializedContext error
      -  SWS_CRYPT_02109
   *  -  [TS6]
      -  Set the key from [TS2] using C4 (SymmetricKeyWrapperCtx::SetKey)
      -  SetKey was succesfull
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123
   *  -  [TS7]
      -  Call SymmetricKeyWrapperCtx::UnwrapSeed with C11, C2 and kAllowKeyImporting
      -  WrapKeyMaterial shall return a CryptoErrorDomain::kUsageViolation error
      -  SWS_CRYPT_02109
   *  -  [TS8]
      -  Set the key from [TS3] using C3 (SymmetricKeyWrapperCtx::SetKey)
      -  SetKey was succesfull
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123
   *  -  [TS9]
      -  Call SymmetricKeyWrapperCtx::UnwrapSeed with C5, C2 and kAllowKeyImporting
      -  CryptoErrorDomain::KInvalidInputSize is returned
      -  SWS_CRYPT_02109
   *  -  [TS10]
      -  Call SymmetricKeyWrapperCtx::UnwrapSeed with data not aligned properly(e.g. size=42), C2 and kAllowKeyImporting
      -  CryptoErrorDomain::KInvalidInputSize is returned
      -  SWS_CRYPT_02109

**<QT-8 : SetKey Different Provider>**

| **<Objective>**
| Verify the error handling of SetKey if the key belongs to a different Provider.

| **<Summary>**
| Instantiate a SymmetricKeyWrapper and  set a known key that belongs to a different CryptoProvider.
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
      -  Instantiate the Crypto provider with C1 (LoadCryptoProvider(InstanceSpecifier))
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create SymmetricKeyWrapperCtx according to C2)
      -  Valid SymmetricKeyWrapperCtx returned
      -  SWS_CRYPT_40965, SWS_CRYPT_20743, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS3]
      -  Load crypto provider using InstanceSpecifier from C15
      -  Valid instance returned
      -
   *  -  [TS4]
      -  Generate a symmetric key using the crypto provider from C15, algId from C14 and kAllowKeyExporting
      -  Valid key returned
      -
   *  -  [TS5]
      -  Set the key from TS4 on the SymmetricKeyWrapperCtx from TS2 using kEncryptTransform
      -  SetKey shall return a CryptoErrc::kIncompatibleObject error
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123
   *  -  [TS6]
      -  Generate a symmetric key using the crypto provider from C15, algId from C14 and kAllowKeyImporting
      -  Valid key returned
      -
   *  -  [TS7]
      -  Set the key from TS6 on the SymmetricKeyWrapperCtx from TS2 using kDecryptTransform
      -  SetKey shall return a CryptoErrc::kIncompatibleObject error
      -  SWS_CRYPT_10019, SWS_CRYPT_02122, SWS_CRYPT_24018, SWS_CRYPT_02123
