Message Authentication Code (MAC)
==================================

.. test_spec:: MessageAuthenticationCode
	:id: TS_BT_MAC
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON,SWS_CRYPT_00901, SWS_CRYPT_01202, SWS_CRYPT_01201, SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_01208, SWS_CRYPT_01209, SWS_CRYPT_01210, SWS_CRYPT_01211, SWS_CRYPT_01213, SWS_CRYPT_20726, SWS_CRYPT_22100, SWS_CRYPT_22111, SWS_CRYPT_22112, SWS_CRYPT_22102, SWS_CRYPT_22120, SWS_CRYPT_29011, SWS_CRYPT_29013, SWS_CRYPT_29014, SWS_CRYPT_29015

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class MessageAuthnCodeCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) :ref:`KeyData-1`
|   C2) :ref:`KeyData-2`
|   C3) :ref:`KeyData-3`
|   C4) :ref:`KeyData-4`
|   C5) CryptoAlgId = "CMAC/AES-128"
|   C6) CryptoAlgId = "GMAC/AES-128"
|   C7) CryptoAlgId = "GMAC/AES-256"
|   C8) AllowedUsageFlags = kAllowDataEncryption
|   C9) (plain-text) ReadOnlyMemRegion = "6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e5130c81c46a35ce411e5fbc1191a0a52eff69f2445df4f9b17ad2b417be66c3710
|   C10) (expected MAC) byte-vector = 51f0bebf7e3b9d92fc49741779363cfe
|   C11) IN = 1
|   C12) IV = 0x CAFEBABEFACEDBADDECAF888
|   C13) AllowedUsageFlags = kAllowSignature
|   C14) ReadOnlyMemRegion invalidIV = {0x0000};
|   C15) CryptoAlgId = "AES-256"
|   C16) CryptoAlgId = "AES-128"


**<QT-1 : MAC generate>**

| **<Objective>**
| Verify generation of message authentication codes.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a known key and, generate a MAC on a known message.
| Verify correct execution against the expected message authentication code.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS2]
      -  Create MessageAuthnCodeCtx according to C5), and set the instantiated SymmetricKey from TS1 with CryptoTransform::kMacGenerate
      -  Valid MessageAuthnCodeCtx returned and SetKey successful
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_01211, SWS_CRYPT_22118, SWS_CRYPT_22100
   *  -  [TS3]
      -  Initialize the Ctx from TS2 with the key from TS1 -> MessageAuthnCodeCtx::SetKey(TS1)
      -  No errors returned, MacCtx is initialized
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS4]
      -  Generate MAC on message C9) (hint: Start -> Update -> Finish)
      -  Valid byte-vector returned
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_22110, SWS_CRYPT_22113, SWS_CRYPT_22115
   *  -  [TS5]
      -  Compare the current mac with the expected one from C10 -> hint: use macCtx->GetDigestService()->Compare(C10)
      -  Returned byte-vector matches C10)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116, SWS_CRYPT_22102, SWS_CRYPT_29011, SWS_CRYPT_29013
   *  -  [TS6]
      -  Call Reset() on the MacCtx from TS2
      -  No errors returned, macCtx->GetDigestService()->IsStarted(), IsFinished() must be false and the ctx is NOT initialized
      -  SWS_CRYPT_22120, SWS_CRYPT_29011, SWS_CRYPT_29014, SWS_CRYPT_29015

**<QT-2 : MAC Start>**

| **<Objective>**
| Verify the error handling of Start.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx and start hash value calculation.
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
      -  Import and instantiate a SymmetricKey according to C2)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_20726
   *  -  [TS2]
      -  Generate SecretSeed according to C15) and C13)
      -  Valid SecretSeed returned
      -  SWS_CRYPT_40962, SWS_CRYPT_20723, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS3]
      -  Create MessageAuthnCodeCtx according to C6)
      -  Valid MessageAuthnCodeCtx returned
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_22100
   *  -  [TS4]
      -  Start MessageAuthnCodeCtx from [TS3] with IV according to C12)
      -  Start shall return kUninitializedContext
      -  SWS_CRYPT_01201, SWS_CRYPT_22110
   *  -  [TS5]
      -  Start MessageAuthnCodeCtx from [TS3] with generated SecretSeed from [TS2]
      -  Start shall return kUninitializedContext
      -  SWS_CRYPT_01203, SWS_CRYPT_22111
   *  -  [TS6]
      -  SetKey MessageAuthnCodeCtx from [TS3] with the generated SymmetricKey from [TS1] and CryptoTransform::kMacGenerate
      -  SetKey is successful
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS7]
      -  Start MessageAuthnCodeCtx from [TS3] with unsupported IV from C14
      -  Start shall return kInvalidInputSize
      -  SWS_CRYPT_01201, SWS_CRYPT_22110
   *  -  [TS8]
      -  Generate SecretSeed according to C16) and AllowedUsageFlags from C8
      -  Valid SecretSeed returned
      -  SWS_CRYPT_40962, SWS_CRYPT_20723, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS9]
      -  Start MessageAuthnCodeCtx from [TS3] with SecretSeed from [TS8]
      -  Start shall return kUsageViolation
      -  SWS_CRYPT_01203, SWS_CRYPT_22111
   *  -  [TS10]
      -  Create MessageAuthnCodeCtx according to C5)
      -  Valid MessageAuthnCodeCtx returned
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_22100
   *  -  [TS11]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS12]
      -  SetKey MessageAuthnCodeCtx from [TS11] with the generated SymmetricKey from [TS12] and CryptoTransform::kMacGenerate
      -  SetKey is successful
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS13]
      -  Start MessageAuthnCodeCtx from [TS11] with IV according to C12)
      -  Start shall return kUnsupported error
      -  SWS_CRYPT_01201, SWS_CRYPT_22110
   *  -  [TS14]
      -  Start MessageAuthnCodeCtx from [TS11] with SecretSeed from [TS2]
      -  Start shall return kUnsupported error
      -  SWS_CRYPT_01203, SWS_CRYPT_22111

**<QT-3 : MAC Update>**

| **<Objective>**
| Verify the error handling of Update.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx and update the digest calculation context.
| Verify if the generated errors by calling Update() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthnCodeCtx according to C5)
      -  Valid MessageAuthnCodeCtx returned
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_22100
   *  -  [TS2]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_20726
   *  -  [TS3]
      -  Update MessageAuthnCodeCtx from [TS1] using symmetric key from [TS2]
      -  Update shall return kProcessingNotStarted
      -  SWS_CRYPT_01204, SWS_CRYPT_22112
   *  -  [TS4]
      -  Update MessageAuthnCodeCtx from [TS1] using C9)
      -  Update shall return kProcessingNotStarted
      -  SWS_CRYPT_01204, SWS_CRYPT_22113
   *  -  [TS5]
      -  Update MessageAuthnCodeCtx from [TS1] using C11)
      -  Update shall return kProcessingNotStarted
      -  SWS_CRYPT_01204, SWS_CRYPT_22114

**<QT-4 : MAC Finish>**

| **<Objective>**
| Verify the error handling of Finish.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a known key and finalize the hash value calculation.
| Verify if the generated errors by calling Finish() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthnCodeCtx according to C5)
      -  Valid MessageAuthnCodeCtx returned
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_22100
   *  -  [TS2]
      -  Import and instantiate a SymmetricKey according to C1)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_20726
   *  -  [TS3]
      -  Finish MessageAuthnCodeCtx from [TS1]
      -  Finish shall return kProcessingNotStarted
      -  SWS_CRYPT_01207, SWS_CRYPT_22115
   *  -  [TS4]
      -  SetKey MessageAuthnCodeCtx from [TS1] with the generated SymmetricKey from [TS2] and CryptoTransform::kMacGenerate
      -  SetKey is successful
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS5]
      -  Start MessageAuthnCodeCtx from [TS1]
      -  Start is successful
      -  SWS_CRYPT_01201, SWS_CRYPT_22110
   *  -  [TS6]
      -  Finish MessageAuthnCodeCtx from [TS1]
      -  Finish shall return kUsageViolation as Update has not been called successfully after last Start
      - SWS_CRYPT_01207, SWS_CRYPT_22115

**<QT-5 : MAC GetDigest>**

| **<Objective>**
| Verify the error handling of GetDigest.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a known key and withdraw the hashed output.
| Verify if the generated errors by calling GetDigest() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthnCodeCtx according to C5)
      -  Valid MessageAuthnCodeCtx returned
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_22100
   *  -  [TS2]
      -  GetDigest MessageAuthnCodeCtx from [TS1]
      -  GetDigest shall return kProcessingNotFinished
      -  SWS_CRYPT_01210, SWS_CRYPT_22116

**<QT-6 : MAC SetKey>**

| **<Objective>**
| Verify the error handling of SetKey.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx and set a known key.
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
      -  Create MessageAuthnCodeCtx according to C5)
      -  Valid MessageAuthnCodeCtx returned
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_22100
   *  -  [TS2]
      -  Import and instantiate a SymmetricKey according to C3)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_20726
   *  -  [TS3]
      -  SetKey MessageAuthnCodeCtx from [TS1] with the generated SymmetricKey from [TS2] and CryptoTransform::kMacGenerate
      -  SetKey shall return kIncompatibleObject
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS4]
      -  Import and instantiate a SymmetricKey according to C4)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS5]
      -  SetKey MessageAuthnCodeCtx from [TS1] with the generated SymmetricKey from [TS4] and CryptoTransform::kMacGenerate
      -  SetKey shall return kUsageViolation
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
