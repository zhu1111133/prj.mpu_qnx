SigEncodePrivateCtx
==================================

.. test_spec:: SigEncode
	:id: TS_BT_SigEncode
	:status: draft
	:links: TC_SecuredKeyImport
	:tests: SB_EXE_CRYPTO_DAEMON,SB_LIB_ARA_CRYPTO, SWS_CRYPT_02409, SWS_CRYPT_20754, SWS_CRYPT_23200, SWS_CRYPT_23201, SWS_CRYPT_01822, SWS_CRYPT_23211, SWS_CRYPT_02412, SWS_CRYPT_02420, SWS_CRYPT_23215, SWS_CRYPT_23210, SWS_CRYPT_23213, SWS_CRYPT_23214, SWS_CRYPT_23212
	
Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class SigEncodePrivateCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) InstanceSpecifier = "wolfssl"
|   C2) StringView = "SIG/RSA-2048"
|   C3) :ref:`KeyData-51`
|   C4) :ref:`KeyData-48`
|   C5) :ref:`KeyData-52` 
|   C6) ReadOnlyMemRegion message = ""
|   C7) ReadOnlyMemRegion empty = "" 
|   C8) ReadOnlyMemRegion expectedSignature =  ""
|   C9) std::size_t validSize = 240;

**<QT-1 : SigEncodePrivateCtx - SetKey-Errors>**

| **<Objective>**
| Verify SetKey`s error handling.

| **<Summary>**
| Instantiate a SigEncodePrivateCtx and initialize the context with a known key.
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
      -  Create a SigEncodePrivateCtx according to C2) -> CryptoProvider->CreateSigEncodePrivateCtx(C2)
      -  Valid SigEncodePrivateCtx returned
      -  SWS_CRYPT_02409, SWS_CRYPT_20754, SWS_CRYPT_23200, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_23201
   *  -  [TS3]
      -  Import and instantiate a PrivateKey according to C4)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204
   *  -  [TS4]
      -  Initialize the SigEncodePrivateCtx from TS2 with the key from TS3 -> SigEncodePrivateCtx::SetKey(TS3)
      -  The function shall return kUsageViolation
      -  SWS_CRYPT_01822, SWS_CRYPT_23211
   *  -  [TS5]
      -  Import and instantiate a PrivateKey according to C5)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204
   *  -  [TS6]
      -  Initialize the SigEncodePrivateCtx from TS2 with the key from TS5 -> SigEncodePrivateCtx::SetKey(TS5)
      -  The function shall return kIncompatibleObject
      -  SWS_CRYPT_01822, SWS_CRYPT_23211
      
**<QT-2 : SigEncodePrivateCtx - SignAndEncode-Errors>**

| **<Objective>**
| Verify SignAndEncode()`s error handling.

| **<Summary>**
| Instantiate a SigEncodePrivateCtx, set a known key and start a Sign&Encode operation.
| Verify if the generated errors by calling SignAndEncode() are correctly implemented.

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
      -  Create a SigEncodePrivateCtx according to C2) -> CryptoProvider->CreateSigEncodePrivateCtx(C2)
      -  Valid SigEncodePrivateCtx returned
      -  SWS_CRYPT_02409, SWS_CRYPT_20754, SWS_CRYPT_23200, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_232011
   *  -  [TS3]
      -  Call SignAndEncode() on the SigEncodePrivateCtx from TS2 using the message from C6
      -  The function shall return kUninitializedContex
      -  SWS_CRYPT_02420, SWS_CRYPT_23215
   *  -  [TS4]
      -  Import and instantiate a PrivateKey according to C3)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204
   *  -  [TS5]
      -  Initialize the SigEncodePrivateCtx from TS2 with the key from TS3 -> SigEncodePrivateCtx::SetKey(TS3)
      -  SigEncodePrivateCtx is initialized, no errors returned
      -  SWS_CRYPT_01822, SWS_CRYPT_23211
   *  -  [TS6]
      -  Call SignAndEncode() on the SigEncodePrivateCtx from TS2 using the message from C7
      -  The function shall return kInvalidInputSize
      -  SWS_CRYPT_02420, SWS_CRYPT_23215
      
**<QT-3 : SigEncodePrivateCtx - SignAndEncode-SimpleUseCase>**

| **<Objective>**
| Verify generation of message authentication codes.

| **<Summary>**
| Instantiate a SigEncodePrivateCtx, set a known key, sign the provided message and encode it into the generated signature according to the cofigured algId for this context.
| Verify correct execution against the expected signature.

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
      -  Create a SigEncodePrivateCtx according to C2) -> CryptoProvider->CreateSigEncodePrivateCtx(C2)
      -  Valid SigEncodePrivateCtx returned
      -  SWS_CRYPT_02409, SWS_CRYPT_20754, SWS_CRYPT_23200, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_23201
   *  -  [TS4]
      -  Import and instantiate a PrivateKey according to C3)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204
   *  -  [TS5]
      -  Initialize the SigEncodePrivateCtx from TS2 with the key from TS3 -> SigEncodePrivateCtx::SetKey(TS3)
      -  SigEncodePrivateCtx is initialized, no errors returned
      -  SWS_CRYPT_01822, SWS_CRYPT_23211
   *  -  [TS6]
      -  Call SignAndEncode() on the SigEncodePrivateCtx from TS2 using the message from C6
      -  Valid byte vector returned that contains the generated signature
      -  SWS_CRYPT_02412, SWS_CRYPT_02420, SWS_CRYPT_23215
   *  -  [TS7]
      -  Compare the encoded message from TS6 with the expected message from C8
      -  Message from TS6 must be equal with the expected message from C8
      -  
   *  -  [TS8]
      -  Call GetExtensionService() on the SigEncodePrivateCtx from TS2
      -  Valid unique pointer to the ExtensionService
      -  SWS_CRYPT_23210
   *  -  [TS9]
      -  Call GetMaxInputSize() on the SigEncodePrivateCtx from TS2
      -  The returned size must be equal with C9
      -  SWS_CRYPT_23213
   *  -  [TS10]
      -  Call GetMaxOutputSize() on the SigEncodePrivateCtx from TS2
      -  The returned size must be equal with C9
      -  SWS_CRYPT_23214
   *  -  [TS11]
      -  Call Reset() on the SigEncodePrivateCtx from TS2
      -  SigEncodePrivateCtx must be not initialized -> hint : SigEncodePrivateCtx::IsInitialized() == false
      -  SWS_CRYPT_23212
      
 
      
      
