Message Authentication Code (MAC)
==================================

.. test_spec:: MessageAuthenticationCode
	:id: TS_BT_MAC
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: PUB_MESSAGEAUTHNCODECTX, PUB_DIGESTSERVICE, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_20711, SWS_CRYPT_40962, SWS_CRYPT_20723, SWS_CRYPT_40970, SWS_CRYPT_01201, SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_01210, SWS_CRYPT_01211, SWS_CRYPT_20726, SWS_CRYPT_22100, SWS_CRYPT_22111, SWS_CRYPT_22112, SWS_CRYPT_22102, SWS_CRYPT_22120, SWS_CRYPT_29011, SWS_CRYPT_29013, SWS_CRYPT_29014, SWS_CRYPT_29015, SWS_CRYPT_22110, SWS_CRYPT_22113, SWS_CRYPT_22115, SWS_CRYPT_22116, SWS_CRYPT_22118, SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_EXT_00027, SWS_CRYPT_EXT_00028, SWS_CRYPT_EXT_00022, SWS_CRYPT_EXT_00023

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
|   C17) :ref:`KeyData-58`
|   C18) CryptoAlgId = "HMAC/SHA-256"
|   C19) (plain-text) ReadOnlyMemRegion = "4869205468657265"
|   C20) (expected HMAC) byte-vector = "b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7"
|   C21) offset = 0
|   C22) (expected MAC with offset) byte-vector = "bebf7e3b9d92fc49741779363cfe"
|   C23) (expected HMAC with offset) byte-vector = "4c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7"
|   C24) :ref:`KeyData-59`
|   C25) :ref:`KeyData-60`
|   C26) :ref:`KeyData-61`
|   C27) (plain-text) ReadOnlyMemRegion = "3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf43b1cd7f598ece23881b00e3ed0306887b0c785e27e8ad3f8223207104725dd4"
|   C28) (expected GMAC) byte-vector = "5f91d77123ef5eb9997913849b8dc1e9"
|   C29) (expected GMAC) byte-vector = 9e5e061d6ae24bbbbe859ad9486e99cf
|   C30) (plain-text) ReadOnlyMemRegion ="6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e51"
|   C31) (plain-text) ReadOnlyMemRegion ="30c81c46a35ce411e5fbc1191a0a52eff69f2445df4f9b17ad2b417be66c3710"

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
      -  Create MessageAuthnCodeCtx according to C5) -> CreateMessageAuthCodeCtx(C5)
      -  Valid MessageAuthnCodeCtx returned
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_01211, SWS_CRYPT_22100
   *  -  [TS3]
      -  Initialize the Ctx from TS2 with SymmetricKey from TS1 using CryptoTransform::kMacGenerate -> MessageAuthnCodeCtx::SetKey(TS1, CryptoTransform::kMacGenerate)
      -  No errors returned, MacCtx is initialized
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS4]
      -  Generate MAC on message C9) (hint: Start -> Update -> Finish)
      -  Valid byte-vector returned
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_22110, SWS_CRYPT_22113, SWS_CRYPT_22115
   *  -  [TS5]
      -  Compare the current mac with the expected one from C10 using the offset from C21 -> hint: use macCtx->GetDigestService()->Compare(C10, C21)
      -  Returned byte-vector matches C10)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116, SWS_CRYPT_22102, SWS_CRYPT_29011, SWS_CRYPT_29013
   *  -  [TS6]
      -  Compare the current mac with the expected one from C22 using an offset with value 2 -> hint: use macCtx->GetDigestService()->Compare(C22, 2)
      -  Returned byte-vector matches C22)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116, SWS_CRYPT_22102, SWS_CRYPT_29011, SWS_CRYPT_29013
   *  -  [TS7]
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
      -  SetKey MessageAuthnCodeCtx from [TS10] with the generated SymmetricKey from [TS11] and CryptoTransform::kMacGenerate
      -  SetKey is successful
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS13]
      -  Start MessageAuthnCodeCtx from [TS10] with IV according to C12)
      -  Start shall return kUnsupported error
      -  SWS_CRYPT_01201, SWS_CRYPT_22110
   *  -  [TS14]
      -  Start MessageAuthnCodeCtx from [TS10] with SecretSeed from [TS2]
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
      -  SWS_CRYPT_01204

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


**<QT-7 : HMAC generate>**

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
      -  Import and instantiate a SymmetricKey according to C17)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS2]
      -  Create MessageAuthnCodeCtx according to C18) -> CreateMessageAuthCodeCtx(C18)
      -  Valid MessageAuthnCodeCtx returned
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_01211, SWS_CRYPT_22100
   *  -  [TS3]
      -  Initialize the Ctx from TS2 with SymmetricKeyfrom TS1 using CryptoTransform::kMacGenerate -> MessageAuthnCodeCtx::SetKey(TS1, CryptoTransform::kMacGenerate)
      -  No errors returned, MacCtx is initialized
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS4]
      -  Generate MAC on message C19) (hint: Start -> Update -> Finish)
      -  Valid byte-vector returned
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_22110, SWS_CRYPT_22113, SWS_CRYPT_22115
   *  -  [TS5]
      -  Compare the current mac with the expected one from C20 using the offset from C21-> hint: use macCtx->GetDigestService()->Compare(C20, C21)
      -  Returned byte-vector matches C20)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116, SWS_CRYPT_22102, SWS_CRYPT_29011, SWS_CRYPT_29013
   *  -  [TS6]
      -  Call GetDigest() on the MacCtx from TS2 with offset=2 and compare the digest with expected one from c20(without the first 2 bytes)
      -  No errors and returned digests matches the expected one
      -
   *  -  [TS7]
      -  Call GetDigest() on the MacCtx from TS2 with offset bigger than digest size
      -  Empty digest(i.e. size=9) returned

   *  -  [TS9]
      -  Compare the current mac with the expected one from C23 using an offset with value 2 -> hint: use macCtx->GetDigestService()->Compare(C23, 2)
      -  Returned byte-vector matches C23)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116, SWS_CRYPT_22102, SWS_CRYPT_29011, SWS_CRYPT_29013
   *  -  [TS9]
      -  Call Reset() on the MacCtx from TS2
      -  No errors returned, macCtx->GetDigestService()->IsStarted(), IsFinished() must be false and the ctx is NOT initialized
      -  SWS_CRYPT_22120, SWS_CRYPT_29011, SWS_CRYPT_29014, SWS_CRYPT_29015

**<QT8: Verify and Generate: SetKey not called>**

| **<Objective>**
| Check that Verify and Generate fail if the key is not set.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx and call Verify() and Generate().
| Verify that the correct error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=C10.size() * 8, expectedMAC=C10, iv=nullopt
      -  kInvalidUsageOrder is returned
      -
   *  -  [TS3]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=C10.size() * 8, expectedMac=C10, iv=nullopt
      -  kInvalidUsageOrder is returned
      -

**<QT9: Verify: Key is missing kAllowVerification>**

| **<Objective>**
| Check that Verify fails if the key does not have the required usage flags.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx set a key incorrect usage flags and call Verify().
| Verify that the correct error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C24
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=C10.size() * 8, expectedMac=C10, iv=nullopt
      -  kUsageViolation is returned
      -

**<QT10: Generate: Key is missing kAllowSignature>**

| **<Objective>**
| Check that Generate fails if the key does not have the required usage flags.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx set a key incorrect usage flags and call Generate().
| Verify that the correct error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C25
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=C10.size() * 8, iv=nullopt
      -  kUsageViolation is returned
      -

**<QT11: Verify and Generate: Wrong transform>**

| **<Objective>**
| Check that Verify and Generate fail if the wrong transform is set.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx.
| Set a key with kMacGenerate and call Verify.
| Verify that the correct error is returned.
| Set a key with kMacVerify and call Generate.
| Verify that the correct error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C26
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1 using CryptoTransform::kMacGenerate
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=C10.size() * 8, expectedMac=C10, iv=nullopt
      -  kUsageViolation is returned
      -
   *  -  [TS5]
      -  Repeat TS3 but use CryptoTransform::kMacVerify
      -  No errors
      -
   *  -  [TS6]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=C10.size() * 8, iv=nullopt
      -  kUsageViolation is returned
      -

**<QT12: Verify: Expected MAC doesn't match truncation length>**

| **<Objective>**
| Check that Verify fails if the expected MAC doesn't match truncation length.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Verify() with unmatched truncationLength and expectedMAC.
| Verify that the correct error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C25
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=C10.size() * 8 + 16, expectedMac=C10, iv=nullopt
      -  kIncompatibleArguments is returned
      -

**<QT13: Generate: Output doesn't have enough capacity for truncation length>**

| **<Objective>**
| Check that Generate fails if the output doesn't have enough capacity for truncation length.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Generate() with unmatched truncationLength and output.
| Verify that the correct error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C24
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=output.size() * 8 + 16, output, iv=nullopt
      -  kInsufficientCapacity is returned
      -

**<QT11: Verify and Generate: IV errors>**

| **<Objective>**
| Check that Verify and Generate fail if an IV is expected but is not provided and also if the IV has invalid size.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx with and algId which expects and IV.
| Set a key with kMacVerify.
| Call Verify without an IV and verify that the correct error is returned.
| Call Verify with an IV with invalid size and verify that the correct error is returned.
| Set a key with kMacGenerate.
| Call Generate without an IV and verify that the correct error is returned.
| Call Generate with an IV with invalid size and verify that the correct error is returned.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C6
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C2
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1 using CryptoTransform::kMacVerify
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn={}, truncationLength=0, expectedMac={}, iv=nullopt
      -  kMissingArgument is returned
      -
   *  -  [TS5]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn={}, truncationLength=0, expectedMac={}, iv=first 8 bytes of C12
      -  kMissingArgument is returned
      -
   *  -  [TS6]
      -  Repeat TS3 but use CryptoTransform::kMacVerify
      -  No errors
      -
   *  -  [TS7]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn={}, truncationLength=0, out={}, iv=nullopt
      -  kMissingArgument is returned
      -
   *  -  [TS7]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn={}, truncationLength=0, out={}, iv=first 8 bytes of C12
      -  kMissingArgument is returned
      -

**<QT15: Verify: Truncation length is zero>**

| **<Objective>**
| Check that Verify behaves as expected when truncation length is 0.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Verify() with truncationLength=0.
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C25
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=0, expectedMac=C10, iv=nullopt
      -  Check that Verify returns false
      -

**<QT16: Generate: Truncation length is zero>**

| **<Objective>**
| Check that Generate behaves as expected when truncation length is 0.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Generate() with truncationLength=0.
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C24
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=0, out={}, iv=nullopt
      -  Check that Generate returns 0
      -

**<QT17: Verify: CMAC full>**

| **<Objective>**
| Check that Verify behaves as expected when verifying the full MAC for CMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Verify() with truncationLength=size of expectedMAC.
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C25
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=C10.size() * 8, expectedMac=C10, iv=nullopt
      -  Check that Verify returns true
      -

**<QT18: Generate: CMAC full>**

| **<Objective>**
| Check that Generate behaves as expected when generating the full MAC for CMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Generate() with truncationLength=size of expectedMAC.
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C24
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=C10.size() * 8, out, iv=nullopt
      -  Check that the MAC generated in out matches C10
      -

**<QT19: Verify: CMAC truncated with full bytes>**

| **<Objective>**
| Check that Verify behaves as expected when verifying truncated MAC with full bytes for CMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Verify() with truncationLength < size of expectedMAC so that the last byte is full(e.g. 24).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C25
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=24, expectedMac=fist 3 bytes of C10, iv=nullopt
      -  Check that Verify returns true
      -

**<QT20: Generate: CMAC truncated with full bytes>**

| **<Objective>**
| Check that Generate behaves as expected when generating truncated MAC with full bytes for CMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Generate() with truncationLength < size of expectedMAC so that the last byte is full(e.g. 24).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C24
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=24, out, iv=nullopt
      -  Check that the MAC generated in out matches the first 3 bytes of C10
      -

**<QT21: Verify: CMAC truncated with partial last byte>**

| **<Objective>**
| Check that Verify behaves as expected when verifying truncated MAC with partial last byte for CMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Verify() with truncationLength < size of expectedMAC so that the last byte is not full(e.g. 28).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C25
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=28, expectedMac=first 4 bytes of C10, iv=nullopt
      -  Check that Verify returns true
      -

**<QT22: Generate: CMAC truncated with partial last byte>**

| **<Objective>**
| Check that Generate behaves as expected when generating truncated MAC with partial last byte for CMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Generate() with truncationLength < size of expectedMAC so that the last byte is not full(e.g. 28).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C5
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C24
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C9, truncationLength=28, out, iv=nullopt
      -  Check that the MAC generated in out matches the first 4 bytes of C10
      -

**<QT23: Verify: HMAC full>**

| **<Objective>**
| Check that Verify behaves as expected when verifying the full MAC for HMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Verify() with truncationLength=size of expectedMAC.
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C18
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C17
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C19, truncationLength=C20.size() * 8, expectedMac=C20, iv=nullopt
      -  Check that Verify returns true
      -

**<QT24: Generate: HMAC full>**

| **<Objective>**
| Check that Generate behaves as expected when generating the full MAC for HMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Generate() with truncationLength=size of expectedMAC.
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C18
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C17
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C19, truncationLength=C20.size() * 8, out, iv=nullopt
      -  Check that the MAC generated in out matches C20
      -

**<QT25: Verify: HMAC truncated with full bytes>**

| **<Objective>**
| Check that Verify behaves as expected when verifying truncated MAC with full bytes for HMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Verify() with truncationLength < size of expectedMAC so that the last byte is full(e.g. 24).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C18
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C17
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C19, truncationLength=24, expectedMac=fist 3 bytes of C20, iv=nullopt
      -  Check that Verify returns true
      -

**<QT26: Generate: HMAC truncated with full bytes>**

| **<Objective>**
| Check that Generate behaves as expected when generating truncated MAC with full bytes for HMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Generate() with truncationLength < size of expectedMAC so that the last byte is full(e.g. 24).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C18
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C17
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C19, truncationLength=24, out, iv=nullopt
      -  Check that the MAC generated in out matches the first 3 bytes of C20
      -

**<QT27: Verify: HMAC truncated with partial last byte>**

| **<Objective>**
| Check that Verify behaves as expected when verifying truncated MAC with partial last byte for HMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Verify() with truncationLength < size of expectedMAC so that the last byte is not full(e.g. 28).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C18
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C17
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C19, truncationLength=28, expectedMac=first 4 bytes of C20, iv=nullopt
      -  Check that Verify returns true
      -

**<QT28: Generate: HMAC truncated with partial last byte>**

| **<Objective>**
| Check that Generate behaves as expected when generating truncated MAC with partial last byte for HMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Generate() with truncationLength < size of expectedMAC so that the last byte is not full(e.g. 28).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C18
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C17
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C19, truncationLength=28, out, iv=nullopt
      -  Check that the MAC generated in out matches the first 4 bytes of C20
      -

**<QT29: Verify: GMAC full>**

| **<Objective>**
| Check that Verify behaves as expected when verifying the full MAC for GMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Verify() with truncationLength=size of expectedMAC.
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C6
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C2
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C27, truncationLength=C28.size() * 8, expectedMac=C28, iv=C12
      -  Check that Verify returns true
      -

**<QT30: Generate: GMAC full>**

| **<Objective>**
| Check that Generate behaves as expected when generating the full MAC for GMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Generate() with truncationLength=size of expectedMAC.
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C6
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C2
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C27, truncationLength=C28.size() * 8, out, iv=C12
      -  Check that the MAC generated in out matches C28
      -

**<QT31: Verify: GMAC truncated with full bytes>**

| **<Objective>**
| Check that Verify behaves as expected when verifying truncated MAC with full bytes for GMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Verify() with truncationLength < size of expectedMAC so that the last byte is full(e.g. 24).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C6
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C2
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C27, truncationLength=24, expectedMac=fist 3 bytes of C28, iv=C12
      -  Check that Verify returns true
      -

**<QT32: Generate: GMAC truncated with full bytes>**

| **<Objective>**
| Check that Generate behaves as expected when generating truncated MAC with full bytes for GMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Generate() with truncationLength < size of expectedMAC so that the last byte is full(e.g. 24).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C6
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C2
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C27, truncationLength=24, out, iv=C12
      -  Check that the MAC generated in out matches the first 3 bytes of C28
      -

**<QT33: Verify: GMAC truncated with partial last byte>**

| **<Objective>**
| Check that Verify behaves as expected when verifying truncated MAC with partial last byte for GMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Verify() with truncationLength < size of expectedMAC so that the last byte is not full(e.g. 28).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C6
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C2
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Verify on MessageAuthenticationCodeCtx from TS1 using dataIn=C27, truncationLength=28, expectedMac=first 4 bytes of C28, iv=C12
      -  Check that Verify returns true
      -

**<QT34: Generate: GMAC truncated with partial last byte>**

| **<Objective>**
| Check that Generate behaves as expected when generating truncated MAC with partial last byte for GMAC algorithm.

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a key and call Generate() with truncationLength < size of expectedMAC so that the last byte is not full(e.g. 28).
| Verify that the correct behavior happens.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create MessageAuthenticationCodeCtx using C6
      -  Valid instance returned
      -
   *  -  [TS2]
      -  Import key defined in C2
      -  Valid instance returned
      -
   *  -  [TS3]
      -  SetKey() created at TS2 on context created at TS1
      -  No errors
      -
   *  -  [TS4]
      -  Call Generate on MessageAuthenticationCodeCtx from TS1 using dataIn=C27, truncationLength=28, out, iv=C12
      -  Check that the MAC generated in out matches the first 4 bytes of C28
      -

**<QT-35 : CMAC Start-Restart>**

| **<Objective>**
| Verify generation of message authentication codes after Start-Restart of MAC

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a known key and, generate a MAC on a known message.
| Verify correct execution against the expected message authentication code.
| Generate again a MAC and compare to the expected MAC.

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
      -  Create MessageAuthnCodeCtx according to C5) -> CreateMessageAuthCodeCtx(C5)
      -  Valid MessageAuthnCodeCtx returned
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_01211, SWS_CRYPT_22100
   *  -  [TS3]
      -  Initialize the Ctx from TS2 with SymmetricKey from TS1 using CryptoTransform::kMacGenerate -> MessageAuthnCodeCtx::SetKey(TS1, CryptoTransform::kMacGenerate)
      -  No errors returned, MacCtx is initialized
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS4]
      -  Start and Update MAC on message C9) but don't Finish the MAC calculation(hint: Start -> Update)
      -
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_22110, SWS_CRYPT_22113
   *  -  [TS5]
      -  Generate MAC on message C9) (hint: Start -> Update -> Finish)
      -  Valid byte-vector returned
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_22110, SWS_CRYPT_22113, SWS_CRYPT_22115
   *  -  [TS6]
      -  Compare the current mac with the expected one from C10 using the offset from C21 -> hint: use macCtx->GetDigestService()->Compare(C10, C21)
      -  Returned byte-vector matches C10)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116, SWS_CRYPT_22102, SWS_CRYPT_29011, SWS_CRYPT_29013
   *  -  [TS7]
      -  Generate again the MAC on message C9) (hint: Start -> Update -> Finish)
      -  Valid byte-vector returned
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_22110, SWS_CRYPT_22113, SWS_CRYPT_22115
   *  -  [TS8]
      -  Compare the current mac with the expected one from C10 using the offset from C21 -> hint: use macCtx->GetDigestService()->Compare(C10, C21)
      -  Returned byte-vector matches C10)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116, SWS_CRYPT_22102, SWS_CRYPT_29011, SWS_CRYPT_29013

**<QT-36 : HMAC Start-Restart>**

| **<Objective>**
| Verify generation of message authentication codes after Start-Restart of MAC

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a known key and, generate a MAC on a known message.
| Verify correct execution against the expected message authentication code.
| Generate again a MAC and compare to the expected MAC.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Import and instantiate a SymmetricKey according to C17)
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS2]
      -  Create MessageAuthnCodeCtx according to C18) -> CreateMessageAuthCodeCtx(C18)
      -  Valid MessageAuthnCodeCtx returned
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_01211, SWS_CRYPT_22100
   *  -  [TS3]
      -  Initialize the Ctx from TS2 with SymmetricKey from TS1 using CryptoTransform::kMacGenerate -> MessageAuthnCodeCtx::SetKey(TS1, CryptoTransform::kMacGenerate)
      -  No errors returned, MacCtx is initialized
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS4]
      -  Start and Update MAC on message C19) but don't Finish the MAC calculation(hint: Start -> Update)
      -
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_22110, SWS_CRYPT_22113
   *  -  [TS5]
      -  Generate MAC on message C19) (hint: Start -> Update -> Finish)
      -  Valid byte-vector returned
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_22110, SWS_CRYPT_22113, SWS_CRYPT_22115
   *  -  [TS6]
      -  Compare the current mac with the expected one from C20 using the offset from C21 -> hint: use macCtx->GetDigestService()->Compare(C20, C21)
      -  Returned byte-vector matches C20)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116, SWS_CRYPT_22102, SWS_CRYPT_29011, SWS_CRYPT_29013
   *  -  [TS7]
      -  Generate again the MAC on message C19) (hint: Start -> Update -> Finish)
      -  Valid byte-vector returned
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_22110, SWS_CRYPT_22113, SWS_CRYPT_22115
   *  -  [TS8]
      -  Compare the current mac with the expected one from C20 using the offset from C21 -> hint: use macCtx->GetDigestService()->Compare(C20, C21)
      -  Returned byte-vector matches C20)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116, SWS_CRYPT_22102, SWS_CRYPT_29011, SWS_CRYPT_29013

**<QT-37 : GMAC Restart/Updates>**

| **<Objective>**
| Verify generation of message authentication codes after Start-Restart and two Updates of MAC

| **<Summary>**
| Instantiate a MessageAuthnCodeCtx, set a known key and, generate a MAC on a known message.
| Verify correct execution against the expected message authentication code.
| Generate again a MAC but input message split in two Updates and compare to the expected MAC.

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
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS2]
      -  Create MessageAuthnCodeCtx according to C6) -> CreateMessageAuthCodeCtx(C6)
      -  Valid MessageAuthnCodeCtx returned
      -  SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_01211, SWS_CRYPT_22100
   *  -  [TS3]
      -  Initialize the Ctx from TS2 with SymmetricKey from TS1 using CryptoTransform::kMacGenerate -> MessageAuthnCodeCtx::SetKey(TS1, CryptoTransform::kMacGenerate)
      -  No errors returned, MacCtx is initialized
      -  SWS_CRYPT_01211, SWS_CRYPT_22118
   *  -  [TS4]
      -  Generate MAC on message C9) (hint: Start -> Update -> Finish)
      -  Valid byte-vector returned
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_22110, SWS_CRYPT_22113, SWS_CRYPT_22115
   *  -  [TS5]
      -  Compare the current mac with the expected one from C29 using the offset from C21 -> hint: use macCtx->GetDigestService()->Compare(C29, C21)
      -  Returned byte-vector matches C29)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116, SWS_CRYPT_22102, SWS_CRYPT_29011, SWS_CRYPT_29013
   *  -  [TS6]
      -  Generate again the MAC but with two Updates on messages C30 and C31) (hint: Start -> Update -> Update -> Finish)
      -  Valid byte-vector returned
      -  SWS_CRYPT_01203, SWS_CRYPT_01204, SWS_CRYPT_01207, SWS_CRYPT_22110, SWS_CRYPT_22113, SWS_CRYPT_22115
   *  -  [TS7]
      -  Compare the current mac with the expected one from C29 using the offset from C21 -> hint: use macCtx->GetDigestService()->Compare(C20, C21)
      -  Returned byte-vector matches byte-vector returned from TS5)
      -  SWS_CRYPT_01210, SWS_CRYPT_22116, SWS_CRYPT_22102, SWS_CRYPT_29011, SWS_CRYPT_29013
