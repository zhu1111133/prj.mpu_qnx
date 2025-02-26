SignPreHashed with HashFunctionCtx
==================================

.. test_spec:: SignatureGenerationWithHashCtx
	:id: TS_BT_SignPreHashedWithHashCtx
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON,SWS_CRYPT_00901, SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_01820, SWS_CRYPT_23515, SWS_CRYPT_02415, SWS_CRYPT_23511

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated

| **<Configuration>**
|   C1) :ref:`KeyData-5`
|   C2) :ref:`KeyData-31`
|   C3) CryptoAlgId = "RSASSA/PKCS1-v1_5,SHA-256,RSA-2048"
|   C4) CryptoAlgId = "EDDSA/ED25519"
|   C5) CryptoAlgId = "SHA-256"
|   C6) ReadOnlyMemRegion Msg = 0x f866ae4a8c37ce71c0e047ecdf0b6bd07f8b11adbd92f363ca245536a7cbe8242c8ded754f1b9d95a34bc91f1fc8be3a21086b28b27fc61c0c136b4c5acf8648bedbf48a98aca54e067845a4a7ed1bc3a52231a0f2ceb5bfd1b89f49996e9460b53a0aaff052ae45f04f02a3ffe04b1312c0aa3c03e589f422fb3855ec10d813
|   C7) Expected Signature = 0x bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f603d81e376dac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad9e624cbb24f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf0d0fd1cddb4a3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d256684600381770b77629d1a7e8f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72ee019a4f99a816d142c155fe91c93c38f928fb1558e3743d545ec3cf8ff4b8
|   C8) Expected Signature = 0x 98a70222f0b8121aa9d30f813d683f809e462b469c7ff87639499bb94e6dae4131f85042463c2a355a2003d062adf5aaa10b8c61e636062aaad11c2a26083406
|   C9) ReadOnlyMemRegion msg = 0x 616263
|   C10) CryptoAlgId = "SHA-1"
|   C11) CryptoAlgId = "SHA-512"

**<QT-1 : SignerPrivateCtx SignPreHased(HashFunctionCtx)-ErrorHandling>**

| **<Objective>**
| Verify the error handling of SignPreHased(HashFunctionCtx).

| **<Summary>**
| Instantiate a SignerPrivateCtx and sign the message.
| Verify if the generated errors by calling SignPreHashed(HashFunctionCtx) are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create SignerPrivateCtx according to C3)
      -  Valid SignerPrivateCtx returned
      -  SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Create HasFunctionCtx using C10) -> Start(),Update(C6) and Finish() are called
      -  Valid HashFunctionCtx that contains a digest value ready for sign returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS3]
      -  Sign the digest from step2 -> SignerPrivate::SignPreHashed(HashFunctionCtx)
      -  kUnitializedContext returned
      -  SWS_CRYPT_02415, SWS_CRYPT_23511
   *  -  [TS4]
      -  Import and instantiate a PrivateKey according to C1)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS5]
      -  Initialize SignerPrivateCtx from TS1 with the key from step 4
      -  SignerPrivateCtx is initlialized
      -  SWS_CRYPT_01820, SWS_CRYPT_23515
   *  -  [TS6]
      -  Using HasFunctionCtx from step 2 call -> Start(),Update(C6) -> but Finish() NOT CALLED
      -  Update was successfull
      -  n/a
   *  -  [TS7]
      -  Create a signature  using SignerPrivateCtx from TS5 and HashFunctionCtx from TS2-> SignPreHashed(HashFunctionCtx)
      -  kProcessingNotFinished returned
      -  SWS_CRYPT_02415, SWS_CRYPT_23511
   *  -  [TS8]
      -  Call Finish() on the hashFuncCtx from step 2
      -  Valid Finish result returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS9]
      -  Sign the digest from TS8 -> SingerPrivateCtx::SignPreHashed(HasFunctionCtx)
      -  kInvalidArgument is returned
      -  SWS_CRYPT_02415, SWS_CRYPT_23511

**<QT-2 : SignerPrivateCtx SignPreHashed()-RSASSA_PKCS1_v1_5>**

| **<Objective>**
| Sign a provided digest value stored in the hash-function context.

| **<Summary>**
| Instantiate a SignerPrivateCtx, set a known key and generate a signature on a known message.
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
      -  Create SignerPrivateCtx according to C3)
      -  Valid SignerPrivateCtx returned
      -  SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Import and instantiate a PrivateKey according to C1)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Initialize SignerPrivateCtx from TS1 with the key from step 2
      -  SignerPrivateCtx is initlialized
      -  SWS_CRYPT_01820, SWS_CRYPT_23515
   *  -  [TS4]
      -  Create HasFunctionCtx using C5) -> Start(),Update(C6) and Finish() are called
      -  Valid HashFunctionCtx that contains a digest value ready for sign returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS5]
      -  Sign the digest from step4 -> SignerPrivate::SignPreHashed(HashFunctionCtx)
      -  Valid unique smart pointer to serialized signature
      -  SWS_CRYPT_02415, SWS_CRYPT_23511
   *  -  [TS6]
      -  Export signature from TS5(hint: ExportPublicly()) and compare it with the signature from C7)
      -  The compared signatures are equal
      -  n/a

**<QT-3 : SignerPrivateCtx SignPreHased()-ED25519>**

| **<Objective>**
| Sign a provided digest value stored in the hash-function context.

| **<Summary>**
| Instantiate a SignerPrivateCtx, set a known key and generate a signature on a known message.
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
      -  Create SignerPrivateCtx according to C4)
      -  Valid SignerPrivateCtx returned
      -  SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Import and instantiate a PrivateKey according to C2)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Initialize SignerPrivateCtx from TS1 with the key from step 2
      -  SignerPrivateCtx is initlialized
      -  SWS_CRYPT_01820, SWS_CRYPT_23515
   *  -  [TS4]
      -  Create HasFunctionCtx using C11) -> Start(),Update(C9) and Finish() are called
      -  Valid HashFunctionCtx that contains a digest value ready for sign returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS5]
      -  Sign the digest from step4 -> SignerPrivate::SignPreHashed(HashFunctionCtx)
      -  Valid unique smart pointer to serialized signature
      -  SWS_CRYPT_02415, SWS_CRYPT_23511
   *  -  [TS6]
      -  Export signature from TS5(hint: ExportPublicly()) and compare it with the signature from C8)
      -  The compared signatures are equal
      -  n/a
