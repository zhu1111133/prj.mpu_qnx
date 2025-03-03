Stream Cipher
=======================

.. test_spec:: StreamCipher
	:id: TS_BT_StreamCipher
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests:  PUB_STREAMCIPHERCTX, PUB_BLOCKSERVICE, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_20711, SWS_CRYPT_01651, SWS_CRYPT_01658, SWS_CRYPT_01659, SWS_CRYPT_01660, SWS_CRYPT_01661, SWS_CRYPT_01662, SWS_CRYPT_01653, SWS_CRYPT_01654, SWS_CRYPT_01655, SWS_CRYPT_01656, SWS_CRYPT_01657, SWS_CRYPT_23602, SWS_CRYPT_23620, SWS_CRYPT_23611, SWS_CRYPT_23612, SWS_CRYPT_29030, SWS_CRYPT_23613, SWS_CRYPT_23614, SWS_CRYPT_23616, SWS_CRYPT_23624, SWS_CRYPT_29031, SWS_CRYPT_23627, SWS_CRYPT_23626, SWS_CRYPT_29032, SWS_CRYPT_29033, SWS_CRYPT_29034, SWS_CRYPT_23621, SWS_CRYPT_23622, SWS_CRYPT_23618, SWS_CRYPT_23623, SWS_CRYPT_23625, SWS_CRYPT_40970, SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_40962, SWS_CRYPT_20723, SWS_CRYPT_EXT_00024, SWS_CRYPT_EXT_00029

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class StreamCipherCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) :ref:`KeyData-12`
|   C2) :ref:`KeyData-13`
|   C3) :ref:`KeyData-14`
|   C4) CryptoAlgId = "CBC/AES-128/PKCS7", AllowedUsageFlags = kAllowDataEncryption
|   C5) CryptoAlgId = "CTR/AES-128", AllowedUsageFlags = kAllowDataEncryption
|   C6) const std::int64_t offset = -0x1
|   C7) const std::int64_t offset = 0x0F
|   C8) const std::int64_t offset = 0x10
|   C9) ReadOnlyMemRegion iv = "0x7649ABAC8119B246CEE98E9B12E9197D"
|   C10) ReadOnlyMemRegion emptyMemRegion = {}
|   C11) StringView = "AES-256", AllowedUsageFlags = kAllowExactModeOnly
|   C12) AllowedUsageFlags = kAllowDataDecryption
|   C13) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|   C14) StringView = "AES-128"
|   C15) ReadOnlyMemRegion msg = "0xae2d8a571e03ac9c9eb76fac45af8e51"
|   C16) ReadOnlyMemRegion expectedCipher = "0x5086cb9b507219ee95db113a917678b2"
|   C17) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP"
|   C18) ReadOnlyMemRegion input = "6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e5130c81c46a35ce411e5fbc1191a0a52eff69f2445df4f9b17ad2b417be66c3710"
|   C19) ReadOnlyMemRegion ciphertext1 = "7649abac8119b246cee98e9b12e9197d"
|   C20) ReadOnlyMemRegion ciphertext2 = "5086cb9b507219ee95db113a917678b2"
|   C21) ReadOnlyMemRegion ciphertext3 = "73bed6b8e3c1743b7116e69e22229516"
|   C22) ReadOnlyMemRegion ciphertext4 = "3ff1caa1681fac09120eca307586e1a7"
|   C23) ReadOnlyMemRegion ciphertextPadding = "8cb82807230e1321d3fae00d18cc2012"
|   C24) ReadOnlyMemRegion IV = "000102030405060708090a0b0c0d0e0f"
|   C25) ReadWriteMemRegion emptyData = ""

| **<Common test step>**
|  CTS1) Load crypto provider using InstanceSpecifier from C13)

**<QT-1 : StreamCipherCtx SetKey>**

| **<Objective>**
| Verify the error handling of SetKey.

| **<Summary>**
| Instantiate a StreamCipherCtx and  set a known key.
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
      -  Create StreamCipherCtx with C5) using CryptoProvider from CTS1)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Import and instantiate a SymmetricKey according to C2)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Set the instantiated SymmetricKey from TS2 (with CryptoTransform::kEncrypt) on context created at TS1
      -  SetKey shall return kUsageViolation error
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS4]
      -  Import and instantiate a SymmetricKey according to C3)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS5]
      -  Set the instantiated SymmetricKey from TS4 (with CryptoTransform::kEncrypt) on context created at TS1
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623

**<QT-2 : StreamCipherCtx Seek>**

| **<Objective>**
| Verify the error handling of Seek.

| **<Summary>**
| Instantiate a StreamCipherCtx and  set a known key.
| Verify if the generated errors by calling Seek() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create StreamCipherCtx with C4) using CryptoProvider from CTS)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Set the instantiated SymmetricKey from TS2 (with CryptoTransform::kEncrypt) on the stream context from TS1
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS4]
      -  Call Seek() on the stream context from TS1 with the offset from C8)
      -  Seek() shall return kUnsupported
      -  SWS_CRYPT_01653, SWS_CRYPT_23613
   *  -  [TS5]
      -  Create StreamCipherCtx with C5) using CryptoProvider from CTS)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS6]
      -  Import and instantiate a SymmetricKey according to C3)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS7]
      -  Set the instantiated SymmetricKey from TS6 (with CryptoTransform::kEncrypt) on stream context from TS1
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS8]
      -  Call Seek() on the stream context from TS5 with the offset from C8)
      -  Seek() shall return kProcessingNotStarted
      -  SWS_CRYPT_01653, SWS_CRYPT_23613
   *  -  [TS9]
      -  Call Start() on the stream context from TS5 with C9)
      -  Start() succesful
      -  SWS_CRYPT_01654, SWS_CRYPT_23625
   *  -  [TS10]
      -  Call Seek() on the stream context from TS5 with the offset from C6)
      -  Seek() shall return kBelowBoundary
      -  SWS_CRYPT_01653, SWS_CRYPT_23613
   *  -  [TS11]
      -  Call Seek() on the stream context from TS5 with the offset from C7)
      -  Seek() shall return kInvalidArgument
      -  SWS_CRYPT_01653, SWS_CRYPT_23613
   *  -  [TS12]
      -  Call Seek() on the stream context from TS5 with the offset from C8)
      -  Seek() succesful
      -  SWS_CRYPT_01653, SWS_CRYPT_23613

**<QT-3 : StreamCipherCtx Start>**

| **<Objective>**
| Verify the error handling of Start.

| **<Summary>**
| Instantiate a StreamCipherCtx and  set a known key.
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
      -  Create StreamCipherCtx with C4) using CryptoProvider from CTS)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Import and instantiate a SymmetricKey according to C3)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Set the instantiated SymmetricKey from TS2 (with CryptoTransform::kEncrypt) on context from TS1
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS4]
      -  Call Start() on the stream context from TS1 with C9)
      -  Start() shall return kUnsupported
      -  SWS_CRYPT_01654, SWS_CRYPT_23625
   *  -  [TS5]
      -  Create StreamCipherCtx with C5) using CryptoProvider from CTS)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS6]
      -  Import and instantiate a SymmetricKey according to C2)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS7]
      -  Call Start() on the stream context from TS5 with C9)
      -  Start() shall return kUninitializedContext
      -  SWS_CRYPT_01654, SWS_CRYPT_23625
   *  -  [TS8]
      -  Set the instantiated SymmetricKey from TS6 (with CryptoTransform::kDecrypt) on context from TS5
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS9]
      -  Call Start() on the stream context from TS5 with C10)
      -  Start() shall return kInvalidInputSize
      -  SWS_CRYPT_01654, SWS_CRYPT_23625
   *  -  [TS10]
      -  Generate SecretSeed according to C11)
      -  Valid SecretSeed returned
      -  SWS_CRYPT_40962, SWS_CRYPT_20723
   *  -  [TS11]
      -  Create StreamCipherCtx according to C5)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS12]
      -  Call Start() on the stream context from TS11 with generated SecretSeed from [TS10]
      -  Start() shall return kUninitializedContext
      -  SWS_CRYPT_01654, SWS_CRYPT_23626
   *  -  [TS13]
      -  Set the instantiated SymmetricKey from TS6 (with CryptoTransform::kDecrypt) on context from TS11
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS14]
      -  Call Start() on the stream context from TS11 with generated SecretSeed from [TS10]
      -  Start() shall return kInvalidInputSize
      -  SWS_CRYPT_01654, SWS_CRYPT_23626
   *  -  [TS15]
      -  Generate SecretSeed according to C14)
      -  Valid SecretSeed returned
      -  SWS_CRYPT_40962, SWS_CRYPT_20723
   *  -  [TS16]
      -  Call Start() on the stream context from TS11 with generated SecretSeed from [TS15]
      -  Start() shall return kUsageViolation
      -  SWS_CRYPT_01654, SWS_CRYPT_23626
   *  -  [TS17]
      -  Call Start() on the stream context that don't support IV with generated SecretSeed from [TS15]
      -  Start() shall return kUnsupported
      -  SWS_CRYPT_01654, SWS_CRYPT_23626
   *  -  [TS18]
      -  Call Start() on the stream context from TS11 with C9)
      -  Start() succesful
      -  SWS_CRYPT_01654, SWS_CRYPT_23625
   *  -  [TS19]
      -  Generate SecretSeed according to C14) and kAllowDataDecryption as AllowedUsageFlags
      -  Valid SecretSeed returned
      -  SWS_CRYPT_40962, SWS_CRYPT_20723
   *  -  [TS20]
      -  Call Start() on the stream context from TS11 with generated SecretSeed from [TS19]
      -  Start() succesful
      -  SWS_CRYPT_01654, SWS_CRYPT_23626

**<QT-4 : StreamCipherCtx ProcessBlocks>**

| **<Objective>**
| Generate an Encryption using ProcessBlocks().

| **<Summary>**
| Instantiate a StreamCipherCtx encrypt the provided plaintext data and return the ciphertext.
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
      -  Create StreamCipherCtx with C4) using CryptoProvider from CTS)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Call GetTransformation() on the stream context from TS1
      -  GetTransformation() shall return kUninitializedContext
      -  SWS_CRYPT_01660, SWS_CRYPT_23624
   *  -  [TS4]
      -  Set the instantiated SymmetricKey from TS2 (with CryptoTransform::kEncrypt) on context from TS1
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS5]
      -  Get the current CryptoTansform -> StreamCipherCtx::GetTransformation()
      -  Current CryptoTransform should be CryptoTransform::kEncrypt
      -  SWS_CRYPT_01660, SWS_CRYPT_23624
   *  -  [TS6]
      -  Call ProcessBlocks() on the stream context from TS1 with C9)
      -  ProcessBlocks() shall return kProcessingNotStarted
      -  SWS_CRYPT_01655, SWS_CRYPT_23614
   *  -  [TS7]
      -  Call Start() on the stream context from [TS1] with C9)
      -  Start() succesful
      -  SWS_CRYPT_01654, SWS_CRYPT_23625
   *  -  [TS8]
      -  Call ProcessBlocks() on the stream context from [TS1] with C10)
      -  ProcessBlocks() shall return kInvalidInputSize
      -  SWS_CRYPT_01655, SWS_CRYPT_23614
   *  -  [TS9]
      -  Call ProcessBlocks() on the stream context from TS1 with C15)
      -  ProcessBlocks() succesful
      -  SWS_CRYPT_01655, SWS_CRYPT_23614
   *  -  [TS10]
      -  Compare the result from TS9 with the expected ciphertext from C16
      -  Ciphertext from TS7 must be equal with ciphertext from C16
      -
   *  -  [TS11]
      -  Import and instantiate a SymmetricKey according to C2)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS12]
      -  Set the instantiated SymmetricKey from TS11 (with CryptoTransform::kDecrypt) on context from TS1
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS13]
      -  Get the current CryptoTansform -> StreamCipherCtx::GetTransformation()
      -  Current CryptoTransform should be CryptoTransform::kDecrypt
      -  SWS_CRYPT_01660, SWS_CRYPT_23624
   *  -  [TS14]
      -  Call Start() on the stream context from [TS1] with C9)
      -  Start() succesful
      -  SWS_CRYPT_01654, SWS_CRYPT_23625
   *  -  [TS15]
      -  Call ProcessBlocks() on the stream context from [TS1] with C16)
      -  ProcessBlocks() succesful
      -  SWS_CRYPT_01655, SWS_CRYPT_23614
   *  -  [TS16]
      -  Compare the result from TS15 with the message from C15
      -  Ciphertext from TS15 must be equal with C15
      -
   *  -  [TS17]
      -  Call ProcessBytes() on the stream context from TS1 with C9)
      -  ProcessBytes() succesful
      -  SWS_CRYPT_01656, SWS_CRYPT_23616
   *  -  [TS18]
      -  Call ProcessBlocks() on the stream context from TS1 with C9)
      -  ProcessBlocks() shall return kInvalidUsageOrder
      -  SWS_CRYPT_01655, SWS_CRYPT_23614
   *  -  [TS19]
      -  Call Reset() on the stream context from TS1
      -  StreamCtx from TS1 is NOT initialized
      -  SWS_CRYPT_23627
   *  -  [TS20]
      -  Call EstimateMaxInputSize() on the stream context from TS1 using the size of C15 -> C15.size()
      -  EstimateMaxInputSize must return 16
      -  SWS_CRYPT_23621
   *  -  [TS21]
      -  Call EstimateRequiredCapacity() on the stream context from TS1 using the size of C15 -> C15.size()
      -  EstimateRequiredCapacity must return 16
      -  SWS_CRYPT_23622

**<QT-5: StreamCipherCtx ProcessBytes and FinishBytes>**

| **<Objective>**
| Generate an Encryption using ProcessBytes() and FinishBytes().

| **<Summary>**
| Instantiate a StreamCipherCtx encrypt the provided plaintext data and return the ciphertext.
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
      -  Create StreamCipherCtx with C4) using CryptoProvider from CTS1)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Set the instantiated SymmetricKey from TS2 (with CryptoTransform::kEncrypt) on context from TS1
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS4]
      -  Call ProcessBytes() on the stream context from TS1 using C18)
      -  ProcessBytes() shall return kProcessingNotStarted
      -  SWS_CRYPT_01656, SWS_CRYPT_23616
   *  -  [TS5]
      -  Call Start() on the stream context from TS1 using C24)
      -  Start() succesful
      -  SWS_CRYPT_01654, SWS_CRYPT_23625
   *  -  [TS6]
      -  Call ProcessBytes() on the stream context from TS1 using the first 4 bytes of C18) -> ProcessBytes({input.data(), 4})
      -  Valid ara::core::Vector<ara::core::Byte returned with size 0 and CountBytesInCache of the StreamCipherContex is set to 4.
      -  SWS_CRYPT_01656, SWS_CRYPT_23616
   *  -  [TS7]
      -  Call ProcessBytes() on the stream context from TS1 using the remaing 12 bytes from the 1st block of C18) -> ProcessBytes({input.data()+4, 12})
      -  Valid ara::core::Vector<ara::core::Byte returned with size 16 and CountBytesInCache of the StreamCipherContex is set to 0.
      -  SWS_CRYPT_01656, SWS_CRYPT_23616
   *  -  [TS8]
      -  Compare the result from TS7 with C19
      -  Ciphertext from TS7 must be equal with C19
      -
   *  -  [TS9]
      -  Call ProcessBytes() on the streamContext from TS1 using the next 28 bytes starting from the 2nd block of C18) -> ProcessBytes({input.data()+16, 28}) -> 2nd block starts from 16
      -  Valid ara::core::Vector<ara::core::Byte returned with size 16 and CountBytesInCache of the StreamCipherContex is set to 12.
      -  SWS_CRYPT_01656, SWS_CRYPT_23616
   *  -  [TS10]
      -  Compare the result from TS9 with C20
      -  Ciphertext from TS9 must be equal with C20
      -
   *  -  [TS11]
      -  Call FinishBytes() on the streamContext from TS1 using the next remaining 4 bytes of the 3rd block and the entire 4th block from C18) -> ProcessBytes({input.data()+44, 20})
      -  Valid ara::core::Vector<ara::core::Byte returned with size 48 and CountBytesInCache of the StreamCipherContex is set to 0.
      -  SWS_CRYPT_01657, SWS_CRYPT_23618
   *  -  [TS12]
      -  Compare the first 16 from TS11 with C21
      -  First 16 of TS11 must be equal with C21
      -
   *  -  [TS13]
      -  Compare the next 16 bytes of TS11 starting of 16 with C22
      -  Next 16 starting from 16 of TS11 must be equal with C22
      -
   *  -  [TS14]
      -  Compare the next 16 bytes starting from 32 of TS11 with C23
      -  Next 16 starting from 32 of TS11 must be equal with C23
      -
                        -
**<QT-6 : StreamCipherCtx FinishBytes-ErrorHandling>**

| **<Objective>**
| Verify the error handling of FinishBytes.

| **<Summary>**
| Instantiate a StreamCipherCtx and  set a known key.
| Verify if the generated errors by calling FinishBytes() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create StreamCipherCtx with C4) using CryptoProvider from CTS)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Set the instantiated SymmetricKey from TS2 (with CryptoTransform::kEncrypt) on context from TS1
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS4]
      -  Call FinishBytes() on the stream context from TS1 with C9)
      -  FinishBytes() shall return kProcessingNotStarted
      -  SWS_CRYPT_01657, SWS_CRYPT_23618

**<QT-7 : StreamCipherCtx GetBlockService>**

| **<Objective>**
| Verify GetBlockService().

| **<Summary>**
| Instantiate a StreamCipherCtx and get the ara::crypto::cryp::BlockService associated with this context.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create StreamCipherCtx with C4) using CryptoProvider from CTS)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Call GetBlockService() on the stream context from TS1
      -  Valid unique pointer to the ara::crypto::cryp::BlockService associated with this context returned
      -  SWS_CRYPT_01651, SWS_CRYPT_23602, SWS_CRYPT_29030, SWS_CRYPT_29031
   *  -  [TS3]
      -  Call GetIvSize() on the BlockService from TS2     -
      -  IvSize returned must return 16
      -  SWS_CRYPT_29032
   *  -  [TS4]
      -  Call GetBlockSize() on the BlockService from TS2
      -  BlockSize returned must return 16
      -  SWS_CRYPT_29033
   *  -  [TS5]
      -  Call IsValidIvSize() on the BlockService from TS2 using 16 as a parameter
      -  IsValidIvSize must return TRUE
      -  SWS_CRYPT_29034

**<QT-8 : StreamCipherCtx CountBytesInCache>**

| **<Objective>**
| Verify CountBytesInCache().

| **<Summary>**
| Instantiate a StreamCipherCtx and call CountBytesInCache on the context.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create StreamCipherCtx with C5) using CryptoProvider from CTS)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Call CountBytesInCache() on the stream context from TS1
      -  CountBytesInCache() shall return the number of input data bytes currently held in the context cache.
      -  SWS_CRYPT_01658, SWS_CRYPT_23620

**<QT-9 : StreamCipherCtx IsBytewiseMode>**

| **<Objective>**
| Verify IsBytewiseMode().

| **<Summary>**
| Instantiate a StreamCipherCtx and call IsBytewiseMode on the context.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create StreamCipherCtx with C5) using CryptoProvider from CTS)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Call IsBytewiseMode() on the stream context from TS1
      -  IsBytewiseMode() shall return true (as it is setted in BlockServiceImpl::init).
      -  SWS_CRYPT_01661, SWS_CRYPT_23611

**<QT-10 : StreamCipherCtx IsSeekableMode>**

| **<Objective>**
| Verify IsSeekableMode().

| **<Summary>**
| Instantiate a StreamCipherCtx and call IsSeekableMode on the context.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create StreamCipherCtx with C4) using CryptoProvider from CTS)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Call IsSeekableMode() on the stream context from TS1
      -  IsSeekableMode() shall return false.
      -  SWS_CRYPT_01662, SWS_CRYPT_23612
   *  -  [TS3]
      -  Create StreamCipherCtx with C5) using CryptoProvider from CTS)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS4]
      -  Call IsSeekableMode() on the stream context from TS3
      -  IsSeekableMode() shall return true.
      -  SWS_CRYPT_01662, SWS_CRYPT_23612

**<QT-11 : SetKey Different Provider>**

| **<Objective>**
| Verify the error handling of SetKey if the key belongs to a different Provider.

| **<Summary>**
| Instantiate a StreamCipherCtx and  set a known key that belongs to a different CryptoProvider.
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
      -  Create StreamCipherCtx with C5) using CryptoProvider from CTS1)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Load crypto provider using InstanceSpecifier from C17
      -  Valid instance returned
      -
   *  -  [TS3]
      -  Generate a symmetric key using the crypto provider from TS2, C14 and kAllowDataEncryption
      -  Valid key returned
      -
   *  -  [TS4]
      -  Set the key from TS3 on the StreamCipherCtx from TS1
      -  SetKey shall return a CryptoErrc::kIncompatibleObject error
      -  SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_01659, SWS_CRYPT_23623

**<QT-12 : StreamCipherCtx - ProcessSingleShotEncDec-kEncrypt>**

| **<Objective>**
| Encrypt a message provided using a SymmetricKey and the optionally provided initialization vector iv. Write the processed data into the output buffer and return the number of Bytes written.

| **<Summary>**
| On validated data execute AES-CBC with the single shot sequence (SetKey + ProcessSingleShot).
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
      -  Create StreamCipherCtx with C4) using CryptoProvider from CTS1)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Declare a ReadWriteMemRegion with capacity other than multiple of 16
      -  Valid ReadWriteMemRegion
      -
   *  -  [TS3]
      -  Call ProcessSingleShot with the plain text from C15), the ReadWriteMemRegion from TS2, and ara::core::optional -> StreamCipherCtx::ProcessSingleShot(C15, TS2, ara::core::optional)
      -  ProcessSingleShot should return kInvalidUsageOrder
      -  SWS_CRYPT_EXT_00029, SWS_CRYPT_EXT_00024
   *  -  [TS4]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS5]
      -  Set the instantiated SymmetricKey from TS4 (with CryptoTransform::kDecrypt) on context created at TS1
      -  SetKey should return kUsageViolation
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS6]
      -  Call ProcessSingleShot with the plain text from C15), the ReadWriteMemRegion from TS2, and ara::core::optional -> StreamCipherCtx::ProcessSingleShot(C15, TS2, ara::core::optional)
      -  ProcessSingleShot should return kUsageViolation
      -  SWS_CRYPT_EXT_00029, SWS_CRYPT_EXT_00024
   *  -  [TS7]
      -  Set the instantiated SymmetricKey from TS2 (with CryptoTransform::kEncrypt) on context created at TS1
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS8]
      -  Call ProcessSingleShot with the plain text from C15), the ReadWriteMemRegion from TS2, and ara::core::optional -> StreamCipherCtx::ProcessSingleShot(C15, TS2, ara::core::optional)
      -  ProcessSingleShot should return kMissingArgument
      -  SWS_CRYPT_EXT_00029, SWS_CRYPT_EXT_00024
   *  -  [TS9]
      -  Call ProcessSingleShot with the plain text from C15), the ReadWriteMemRegion from TS2, and TS2 as IV) -> StreamCipherCtx::ProcessSingleShot(C15, TS2, TS2)
      -  ProcessSingleShot should return kInvalidInputSize
      -  SWS_CRYPT_EXT_00029, SWS_CRYPT_EXT_00024
   *  -  [TS10]
      -  Call ProcessSingleShot with the plain text from C15), the ReadWriteMemRegion from TS2, and ara::core::optional -> StreamCipherCtx::ProcessSingleShot(C15, TS2, ara::core::optional)
      -  ProcessSingleShot should return kInsufficientCapacity
      -  SWS_CRYPT_EXT_00029, SWS_CRYPT_EXT_00024
   *  -  [TS11]
      -  Declare a ReadWriteMemRegion using C25 -> ReadWriteMemRegion = C25
      -  Valid ReadWriteMemRegion
      -
   *  -  [TS12]
      -  Call ProcessSingleShot with an empty plain text, the ReadWriteMemRegion from TS11, and IV from C9) -> StreamCipherCtx::ProcessSingleShot({}, TS11, C9)
      -  No errors, the provided plaintext is encrypted and overwritten on the ReadWriteMemRegion from TS11.
      -  SWS_CRYPT_EXT_00029
   *  -  [TS13]
      -  Call ProcessSingleShot with the plain text from C15), the ReadWriteMemRegion from TS11, and IV from C9) -> StreamCipherCtx::ProcessSingleShot(C15, TS11, C9)
      -  No errors, the provided plaintext is encrypted and overwritten on the ReadWriteMemRegion from TS7.
      -  SWS_CRYPT_EXT_00029
   *  -  [TS9]
      -  Compare the ciphertext from TS11 with the expected ciphertext from C16
      -  Ciphertext from TS11 must be equal with ciphertext from C16
      -

**<QT-13 : StreamCipherCtx - ProcessSingleShotEncDec-kDecrypt>**

| **<Objective>**
| Decrypt a cipher text using a SymmetricKey and the optionally provided initialization vector iv. Write the decrypted data into the output buffer and return the number of Bytes written.

| **<Summary>**
| On validated data execute AES-CBC with the single shot sequence (SetKey + ProcessSingleShot).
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
      -  Create StreamCipherCtx with C4) using CryptoProvider from CTS1)
      -  Valid StreamCipherCtx returned
      -  SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Declare a ReadWriteMemRegion with capacity other than multiple of 16
      -  Valid ReadWriteMemRegion
      -
   *  -  [TS3]
      -  Call ProcessSingleShot with the plain text from C16), the ReadWriteMemRegion from TS2, and ara::core::optional -> StreamCipherCtx::ProcessSingleShot(C16, TS2, ara::core::optional)
      -  ProcessSingleShot should return kInvalidUsageOrder
      -  SWS_CRYPT_EXT_00029, SWS_CRYPT_EXT_00024
   *  -  [TS4]
      -  Import and instantiate a SymmetricKey according to C2)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS5]
      -  Set the instantiated SymmetricKey from TS4 (with CryptoTransform::kEncrypt) on context created at TS1
      -  SetKey should return kUsageViolation
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS6]
      -  Call ProcessSingleShot with the plain text from C16), the ReadWriteMemRegion from TS2, and ara::core::optional -> StreamCipherCtx::ProcessSingleShot(C16, TS2, ara::core::optional)
      -  ProcessSingleShot should return kUsageViolation
      -  SWS_CRYPT_EXT_00029, SWS_CRYPT_EXT_00024
   *  -  [TS7]
      -  Set the instantiated SymmetricKey from TS2 (with CryptoTransform::kDecrypt) on context created at TS1
      -  SetKey successful
      -  SWS_CRYPT_01659, SWS_CRYPT_23623
   *  -  [TS8]
      -  Call ProcessSingleShot with the plain text from C16), the ReadWriteMemRegion from TS2, and ara::core::optional -> StreamCipherCtx::ProcessSingleShot(C16, TS2, ara::core::optional)
      -  ProcessSingleShot should return kMissingArgument
      -  SWS_CRYPT_EXT_00029, SWS_CRYPT_EXT_00024
   *  -  [TS9]
      -  Call ProcessSingleShot with the plain text from C16), the ReadWriteMemRegion from TS2, and TS2 as IV) -> StreamCipherCtx::ProcessSingleShot(C16, TS2, TS2)
      -  ProcessSingleShot should return kInvalidInputSize
      -  SWS_CRYPT_EXT_00029, SWS_CRYPT_EXT_00024
   *  -  [TS10]
      -  Call ProcessSingleShot with the plain text from C16), the ReadWriteMemRegion from TS2, and ara::core::optional -> StreamCipherCtx::ProcessSingleShot(C16, TS2, ara::core::optional)
      -  ProcessSingleShot should return kInsufficientCapacity
      -  SWS_CRYPT_EXT_00029, SWS_CRYPT_EXT_00024
   *  -  [TS11]
      -  Declare a ReadWriteMemRegion using C25 -> ReadWriteMemRegion = C25
      -  Valid ReadWriteMemRegion
      -
   *  -  [TS12]
      -  Call ProcessSingleShot with an empty plain text, the ReadWriteMemRegion from TS11, and IV from C9) -> StreamCipherCtx::ProcessSingleShot({}, TS11, C9)
      -  No errors, the provided plaintext is encrypted and overwritten on the ReadWriteMemRegion from TS11.
      -  SWS_CRYPT_EXT_00029
   *  -  [TS13]
      -  Call ProcessSingleShot with the plain text from C16), the ReadWriteMemRegion from TS11, and IV from C9) -> StreamCipherCtx::ProcessSingleShot(C16, TS11, C9)
      -  No errors, the provided plaintext is encrypted and overwritten on the ReadWriteMemRegion from TS7.
      -  SWS_CRYPT_EXT_00029
   *  -  [TS14]
      -  Compare the ciphertext from TS11 with the expected ciphertext from C15
      -  Ciphertext from TS11 must be equal with ciphertext from C15
      -  