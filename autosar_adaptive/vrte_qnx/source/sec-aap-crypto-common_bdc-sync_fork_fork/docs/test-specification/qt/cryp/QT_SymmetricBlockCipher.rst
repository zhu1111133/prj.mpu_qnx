SymmetricBlockCipher
================

.. test_spec:: SymmetricBlockCipher
	:id: TS_BT_SymmetricBlockCipher
	:status: accepted
	:tests: PUB_SYMMETRICBLOCKCIPHERCTX, PUB_CRYPTOSERVICE, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_40963, SWS_CRYPT_20742, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_01502, SWS_CRYPT_23710, SWS_CRYPT_01508, SWS_CRYPT_23711, SWS_CRYPT_01501, SWS_CRYPT_01503, SWS_CRYPT_23716, SWS_CRYPT_01504, SWS_CRYPT_23715, SWS_CRYPT_29020, SWS_CRYPT_01506, SWS_CRYPT_23700, SWS_CRYPT_23702, SWS_CRYPT_29024

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class SymmetricBlockCipherCtx.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated
| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated

| **<Configuration>**
|	C1) StringView = “ECB/AES-128/PKCS7”
|	C2) StringView = “RSASSA/PSS,RSA-2048”
|	C3) :ref:`KeyData-15`
|	C4) :ref:`KeyData-16`
|	C5) ReadOnlyMemReagion plainText14 = 6bc1bee22e409f96e93d7e117393
|	C6) ReadOnlyMemReagion expectedCipherText14 (ECB_AES_128)  = 8632bd6d896273030a54b95f94ec7f80
|	C7) ReadOnlyMemReagion plainText16 = 6bc1bee22e409f96e93d7e117393172a
|	C8) ReadOnlyMemReagion expectedCipherText16 (ECB_AES_128)  = 3ad77bb40d7a3660a89ecaf32466ef97
|	C9) ReadOnlyMemReagion plainText48 = 6bc1bee22e409f96e93d7e117393172aaffb8632bd6d896273030a54b95f94ec7f801ce64b3bbcfa3958fb743fb3d116
|	C10) ReadOnlyMemReagion expectedCipherText48 (ECB_AES_128)  = 3ad77bb40d7a3660a89ecaf32466ef97ac2e0411e44aa333f1f191049f57c0a865d458b2657be599a5a2f774ec184446
|	C11) StringView keyId = “AES-128”
|	C12) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP"
|	C13) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"

| **<Common test step>**
|  CTS1) Load crypto provider using InstanceSpecifier from C13)

**<QT-1 : SymmetricBlockCipherCtx - SetKey>**

| **<Objective>**
| Verify the error handling of SetKey().

| **<Summary>**
| Instantiate a SymmetricBlockCipherCtx and set a known key.
| Verify if SymmetricBlockCipherCtx is correctly generated and if the thrown errors by calling SetKey() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create SymmetricBlockCipherCtx according to C2) using the CryptoProvider from CTS1
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40963], [SWS_CRYPT_20742], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_23700]
   *  -  [TS2]
      -  Create SymmetricBlockCipherCtx according to C1) using the CryptoProvider from CTS1
      -  Valid SymmetricBlockCipher returned
      -  [SWS_CRYPT_40963], [SWS_CRYPT_20742], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C3) using the CryptoProvider from CTS1
      -  Valid SymmetricKey returned
      -  [SWS_CRYPT_04204], [SWS_CRYPT_20730]
   *  -  [TS4]
      -  Import and instantiate a SymmetricKey according to C4) using the CryptoProvider from CTS1
      -  Valid SymmetricKey returned
      -  [SWS_CRYPT_04204], [SWS_CRYPT_20730]
   *  -  [TS5]
      -  Initialize SymmetricBlockCipherCtx from TS2 using the key from step 4 and CryptoTransform::kEncrypt -> SymmetricBlockCipher::SetKey(TS4, CryptoTransform::kEncrypt)
      -  kUsageViolation returned
      -  [SWS_CRYPT_01502], [SWS_CRYPT_23710]  
   *  -  [TS6]
      -  Initialize SymmetricBlockCipherCtx from TS2 using the key from step 3 and CryptoTransform::kEncrypt -> SymmetricBlockCipher::SetKey(TS3, CryptoTransform::kEncrypt)
      -  SymmetricBlockCipherCtx is initialized
      -  [SWS_CRYPT_01502], [SWS_CRYPT_23710]

**<QT-2 : SymmetricBlockCipher - GetTransformation>**

| **<Objective>**
| Verify error handling of GetTransformation().

| **<Summary>**
| Instantiate a SymmetricBlockCipherCtx and get the CryptoTransform htat was provided in the last valid call to SetKey().
| Verify if the generated errors by calling GetTransformation() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create SymmetricBlockCipherCtx according to C1) using the CryptoProvider from CTS1
      -  Valid SymmetricBlockCipher returned
      -  [SWS_CRYPT_40963], [SWS_CRYPT_20742], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS2]
      -  Get the current CryptoTansform -> SymmetricBlockCipherCtx::GetTransformation()
      -  kUnitializedContext returned
      -  [SWS_CRYPT_01508], [SWS_CRYPT_23711]
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C3) using the CryptoProvider from CTS1
      -  Valid SymmetricKey returned
      -  [SWS_CRYPT_04204], [SWS_CRYPT_20730]
   *  -  [TS4]
      -  Initialize SymmetricBlockCipherCtx from TS1 using the key from step 3 and CryptoTransform::kDecrypt -> SymmetricBlockCipherCtx::SetKey(TS3, CryptoTransform::kDecrypt)
      -  SymmetricBlockCipherCtx is initialized
      -  [SWS_CRYPT_01502], [SWS_CRYPT_23710]
   *  -  [TS5]
      -  Get the current CryptoTansform -> SymmetricBlockCipherCtx::GetTransformation()
      -  Current CryptoTransform should be CryptoTransform::kDecrypt
      -  [SWS_CRYPT_01508], [SWS_CRYPT_23711], [SWS_CRYPT_01501]
   *  -  [TS6]
      -  Call again SetKey() with the key from step 3 and CryptoTransform::kEncrypt
      -  SymmetricBlockCipherCtx is initialized
      -  [SWS_CRYPT_01502], [SWS_CRYPT_23710]
   *  -  [TS7]
      -  Get the current CryptoTansform -> SymmetricBlockCipherCtx::GetTransformation()
      -  Current CryptoTransform should be CryptoTransform::kEncrypt
      -  [SWS_CRYPT_01508], [SWS_CRYPT_23711], [SWS_CRYPT_01501]

**<QT-3 : SymmetricBlockCipher - GetCryptoService>**

| **<Objective>**
| Verify GetCryptoService().

| **<Summary>**
| Instantiate a SymmetricBlockCipherCtx and get the ara::crypto::cryp::CryptoService associated with this context.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create SymmetricBlockCipherCtx according to C1) using the CryptoProvider from CTS1
      -  Valid SymmetricBlockCipher returned
      -  [SWS_CRYPT_40963], [SWS_CRYPT_20742], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS2]
      -  Call GetCryptoService() -> SymmetricBlockCipherCtx::GetCryptoService
      -  Valid unique pointer to the ara::crypto::cryp::CryptoService associated with this context returned
      -  SWS_CRYPT_01506, SWS_CRYPT_23702, SWS_CRYPT_29020, SWS_CRYPT_29024

**<QT-4 : SymmetricBlockCipher - ProcessBlock>**

| **<Objective>**
| Verify error handling of ProcessBlock().

| **<Summary>**
| Instantiate a SymmetricBlockCipherCtx, apply the configured transformation (encryption or decryption) to the provided ReadOnlyMemRegion and return the result.
| Verify if the generated errors by calling ProcessBlock() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create SymmetricBlockCipherCtx according to C1) using the CryptoProvider from CTS1
      -  Valid SymmetricBlockCipher returned
      -  [SWS_CRYPT_40963], [SWS_CRYPT_20742], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS2]
      -  Call ProcessBlock() using ReadOnlyMemRegion from C5 -> SymmetricBlockCipherCtx::ProcessBlock(C5)
      -  kUnitializedContext returned
      -  [SWS_CRYPT_01503], [SWS_CRYPT_23716]
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C3) using the CryptoProvider from CTS1
      -  Valid SymmetricKey returned
      -  [SWS_CRYPT_04204], [SWS_CRYPT_20730]
   *  -  [TS4]
      -  Initialize SymmetricBlockCipherCtx from TS1 using the key from step 3 and CryptoTransform::kEncrypt -> SymmetricBlockCipherCtx::SetKey(TS3, CryptoTransform::kEncrypt)
      -  SymmetricBlockCipher is initialized
      -  [SWS_CRYPT_01502], [SWS_CRYPT_23710]
   *  -  [TS5]
      -  Call ProcessBlock() using ReadOnlyMemRegion from C5 and suppressPadding = true -> SymmetricBlockCipher::ProcessBlock(C5, true)
      -  kInvalidInputSize returned
      -  [SWS_CRYPT_01503], [SWS_CRYPT_23716]
   *  -  [TS6]
      -  Call ProcessBlock() using ReadOnlyMemRegion from C9 and suppressPadding = false -> SymmetricBlockCipherCtx::ProcessBlock(C9, false)
      -  kInvalidInputSize returned
      -  [SWS_CRYPT_01503], [SWS_CRYPT_23716]
   *  -  [TS7]
      -  Call ProcessBlock() using the ReadOnlyMemRegion from C7 -> SymmetricBlockCipherCtx::ProcessBlock(C7)
      -  ProcessBlock() called successfully and the result should be equal with the ecrypted text from C8) (without padding)
      -  [SWS_CRYPT_01503], [SWS_CRYPT_23716]
   *  -  [TS8]
      -  Call ProcessBlock() using the ReadOnlyMemRegion from C5 -> SymmetricBlockCipherCtx::ProcessBlock(C5)
      -  ProcessBlock() called successfully and the result should be equal with the ecrypted text from C6) (with padding)
      -  [SWS_CRYPT_01503], [SWS_CRYPT_23716]
   *  -  [TS9]
      -  Call SetKey() again this time with CryptoTransform::kDecrypt -> SymmetricBlockCipherCtx::SetKey(TS3, CryptoTransform::kDecrypt)
      -  SymmetricBlockCipher is initialized
      -  [SWS_CRYPT_01502], [SWS_CRYPT_23710]
   *  -  [TS10]
      -  Call ProcessBlock() using the ReadOnlyMemRegion from C8 -> SymmetricBlockCipher::ProcessBlock(C8)
      -  ProcessBlock() called successfully and the result should be equal with the plain text from C7)
      -  [SWS_CRYPT_01503], [SWS_CRYPT_23716]

**<QT-5 : SymmetricBlockCipher - ProcessBlocks>**

| **<Objective>**
| Verify error handling of ProcessBlocks().

| **<Summary>**
| Instantiate a SymmetricBlockCipherCtx, apply the configured transformation (encryption or decryption) to the provided ReadOnlyMemRegion and return the result.
| Verify if the generated errors by calling ProcessBlocks() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create SymmetricBlockCipherCtx according to C1) using the CryptoProvider from CTS1
      -  Valid SymmetricBlockCipher returned
      -  [SWS_CRYPT_40963], [SWS_CRYPT_20742], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS2]
      -  Call ProcessBlocks() using ReadOnlyMemRegion from C5 -> SymmetricBlockCipherCtx::ProcessBlocks(C5)
      -  kUnitializedContext returned
      -  [SWS_CRYPT_01504], [SWS_CRYPT_23715]
   *  -  [TS3]
      -  Import and instantiate a SymmetricKey according to C3) using the CryptoProvider from CTS1
      -  Valid SymmetricKey returned
      -  [SWS_CRYPT_04204], [SWS_CRYPT_20730]
   *  -  [TS4]
      -  Initialize SymmetricBlockCipherCtx from TS1 using the key from step 3 and CryptoTransform::kDecrypt -> SymmetricBlockCipher::SetKey(TS3, CryptoTransform::kEncrypt)
      -  SymmetricBlockCipher is initialized
      -  [SWS_CRYPT_01502], [SWS_CRYPT_23710]
   *  -  [TS5]
      -  Call ProcessBlocks() using an invalid ReadOnlyMemRegion from C5 -> SymmetricBlockCipher::ProcessBlocks(C5)
      -  kInvalidInputSize returned
      -  [SWS_CRYPT_01504], [SWS_CRYPT_23715]
   *  -  [TS6]
      -  Call ProcessBlocks() ReadOnlyMemRegion from C9 -> SymmetricBlockCipherCtx::ProcessBlocks(C9)
      -  ProcessBlocks() called successfully and the result should be equal with the ecrypted  text from C10)
      -  [SWS_CRYPT_01504], [SWS_CRYPT_23715]
   *  -  [TS7]
      -  Call SetKey() again this time with CryptoTransform::kDecrypt -> SymmetricBlockCipherCtx::SetKey(TS3, CryptoTransform::kDecrypt)
      -  SymmetricBlockCipher is initialized
      -  [SWS_CRYPT_01502], [SWS_CRYPT_23710]
   *  -  [TS8]
      -  Call ProcessBlocks() using the ReadOnlyMemRegion from C10 -> SymmetricBlockCipherCtx::ProcessBlocks(C10)
      -  ProcessBlocks() called successfully and the result should be equal with the plain text from C9)
      -  [SWS_CRYPT_01504], [SWS_CRYPT_23715]
      
**<QT-6 : SetKey Different Provider>**

| **<Objective>**
| Verify the error handling of SetKey().

| **<Summary>**
| Instantiate a SymmetricBlockCipherCtx and set a known key that belongs to a different CryptoProvider.
| Verify if SymmetricBlockCipherCtx is correctly generated and if the thrown errors by calling SetKey() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create SymmetricBlockCipherCtx according to C1) using the CryptoProvider from CTS1
      -  Valid SymmetricBlockCipher returned
      -  [SWS_CRYPT_40963], [SWS_CRYPT_20742], [SWS_CRYPT_40970], [SWS_CRYPT_20711] 
   *  -  [TS2]
      -  Load crypto provider using InstanceSpecifier from C12
      -  Valid instance returned
      -
   *  -  [TS3]
      -  Generate a symmetric key using the crypto provider from TS2, C11 and kAllowDataEncryption
      -  Valid key returned
      -
   *  -  [TS4]
      -  Set the key from TS3 and CryptoTransform::kEncrypt on the BlockCipherCtx from TS1 -> SymmetricBlockCipher::SetKey(TS8, CryptoTransform::kEncrypt)
      -  SetKey shall return a CryptoErrc::kIncompatibleObject error
      -  [SWS_CRYPT_01502], [SWS_CRYPT_23710]
