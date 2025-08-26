Sign
====

.. test_spec:: SignatureGeneration
	:id: TS_BT_Sign
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: PUB_SIGNERPRIVATECTX, PUB_SIGNATURESERVICE, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON,SWS_CRYPT_00901, SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_40970, SWS_CRYPT_20711,SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_01820, SWS_CRYPT_23515, SWS_CRYPT_02416, SWS_CRYPT_23512, SWS_CRYPT_10800, SWS_CRYPT_10850, SWS_CRYPT_10810, SWS_CRYPT_02413, SWS_CRYPT_23302, SWS_CRYPT_23500, SWS_CRYPT_23510, SWS_CRYPT_29000

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class SignerPrivateCtx.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated

| **<Configuration>**
|	C1) :ref:`KeyData-5`
|	C2) :ref:`KeyData-6`
|	C3) :ref:`KeyData-7`
|	C4) :ref:`KeyData-8`
|	C5) ReadOnlyMemRegion msg = 0x f866ae4a8c37ce71c0e047ecdf0b6bd07f8b11adbd92f363ca245536a7cbe8242c8ded754f1b9d95a34bc91f1fc8be3a21086b28b27fc61c0c136b4c5acf8648bedbf48a98aca54e067845a4a7ed1bc3a52231a0f2ceb5bfd1b89f49996e9460b53a0aaff052ae45f04f02a3ffe04b1312c0aa3c03e589f422fb3855ec10d813
|	C6) Expected Signature = 0x bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f603d81e376dac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad9e624cbb24f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf0d0fd1cddb4a3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d256684600381770b77629d1a7e8f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72ee019a4f99a816d142c155fe91c93c38f928fb1558e3743d545ec3cf8ff4b8
|	C7) CryptoAlgId = "EDDSA/ED25519"
|	C8) CryptoAlgId = "RSASSA/PKCS1-v1_5,SHA-256,RSA-2048"
|	C9) ReadOnlyMemRegion = 0x 72
|	C10) Expected Signature = 0x 92a009a9f0d4cab8720e820b5f642540a2b27b5416503f8fb3762223ebdb69da085ac1e43e15996e458f3613d0f11d8c387b2eaeb4302aeeb00d291612bb0c00

**<QT-1 : SignerPrivateCtx generate>**

| **<Objective>**
| Verify generation of SignerPrivateCtx.

| **<Summary>**
| Instantiate a SignerPrivateCtx and set a known key.
| Verify if SignerPrivateCtx is correctly generated and if the thrown errors by calling SetKey() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create SignerPrivateCtx with invalid AlgId, e.g. 12345
      -  kUnknownIdentifier returned
      -  SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Create SignerPrivateCtx according to C8)
      -  Valid SignerPrivateCtx returned
      -  SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_23302, SWS_CRYPT_23500 
   *  -  [TS3]
      -  Import and instantiate a PrivateKey according to C2)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_10800, SWS_CRYPT_10850, SWS_CRYPT_10810
   *  -  [TS4]
      -  Initialize SignerPrivateCtx from TS2 using the key from step 3
      -  kIncompatibleArguments returned
      -  SWS_CRYPT_01820, SWS_CRYPT_23515
   *  -  [TS5]
      -  Import and instantiate a PrivateKey according to C3)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS6]
      -  Initialize SignerPrivateCtx from TS2 using the key from step 5
      -  kUsageViolation is returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS7]
      -  Create a new CryptoProvider(different than the one used before), generate a Private key and set the Private Key for VerifierPublicCtx from TS1
      -  SetKey shall return kIncompatibleArguments error
      -  SWS_CRYPT_01820, SWS_CRYPT_23515

**<QT-2 : SignerPrivateCtx Sign-ErrorHandling>**

| **<Objective>**
| Verify the error handling of Sign.

| **<Summary>**
| Instantiate a SignerPrivateCtx and sign the message.
| Verify if the generated errors by calling Sign() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS1]
      -  Create SignerPrivateCtx according to C8)
      -  Valid SignerPrivateCtx returned
      -  SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_23302, SWS_CRYPT_23500 
   *  -  [TS2]
      -  Create a Signature using C5) -> SingerPrivateCtx::Sign(C5)
      -  kUnitializedContext returned
      -  SWS_CRYPT_02416, SWS_CRYPT_23512
   *  -  [TS3]
      -  Import and instantiate a PrivateKey according to C1)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS4]
      -  Initialize SignerPrivateCtx from TS1 using the key from step 3
      -  SignerPrivateCtx is initlialized
      -  SWS_CRYPT_01820, SWS_CRYPT_23515
   *  -  [TS5]
      -  Call SingerPrivateCtx::Sign() with empty ReadOnlyMemRegion
      -  kInvalidInputSize returned
      -  SWS_CRYPT_02416, SWS_CRYPT_23512

**<QT-3 : SignerPrivateCtx Sign-RSASSA_PKCS1_v1_5>**

| **<Objective>**
| Verify generation of signature.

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
      -  Note
   *  -  [TS1]
      -  Create SignerPrivateCtx according to C8)
      -  Valid SignerPrivateCtx returned
      -  SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_23302, SWS_CRYPT_23500 
   *  -  [TS2]
      -  Import and instantiate a PrivateKey according to C1)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Initialize SignerPrivateCtx from TS1 using the key from step 2
      -  SignerPrivateCtx is initlialized
      -  SWS_CRYPT_01820, SWS_CRYPT_23515
   *  -  [TS4]
      -  Create a Signature using C5) -> SingerPrivateCtx::Sign(C5)
      -  Unique smart pointer to serialized signature returned
      -  SWS_CRYPT_02416, SWS_CRYPT_23512
   *  -  [TS5]
      -  Compare the signature from step4 with the signature from C6)
      -  The compared signatures are equal
      -  n/a
   *  -  [TS6]
      -  Call GetSignatureService()
      -  Valid unique pointer to the SignatureService
      -  SWS_CRYPT_23510, SWS_CRYPT_29000

**<QT-4 : SignerPrivateCtx Sign-ED25519>**

| **<Objective>**
| Verify generation of signature.

| **<Summary>**
| Instantiate a SignerPrivateCtx, set a known key and, generate a signature on a known message.
| Verify correct execution against the expected signature.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS1]
      -  Create SignerPrivateCtx according to C7)
      -  Valid SignerPrivateCtx returned
      -  SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_23302, SWS_CRYPT_23500  
   *  -  [TS2]
      -  Import and instantiate a PrivateKey according to C4)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Initialize SignerPrivateCtx from TS1 using the key from step 2
      -  SignerPrivateCtx is initlialized
      -  SWS_CRYPT_01820, SWS_CRYPT_23515
   *  -  [TS4]
      -  Create a Signature using C9) -> SingerPrivateCtx::Sign(C9)
      -  Unique smart pointer to serialized signature returned
      -  SWS_CRYPT_02416, SWS_CRYPT_23512
   *  -  [TS5]
      -  Compare the signature from step4 with the signature from C10
      -  The compared signatures are equal
      -  n/a
