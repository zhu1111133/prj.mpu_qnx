MsgRecoveryPublic
==================

.. test_spec:: MsgRecoveryPublic
	:id: TS_BT_MsgRecoveryPublic
	:status: draft
	:links: TC_SecuredKeyImport
	:tests:  SWS_CRYPT_02411, SWS_CRYPT_01823, SWS_CRYPT_02421, SWS_CRYPT_20755, SWS_CRYPT_02410, SWS_CRYPT_02422, SWS_CRYPT_22214, SWS_CRYPT_22213, SWS_CRYPT_22210, SWS_CRYPT_22200, SWS_CRYPT_22212, SWS_CRYPT_22216,SWS_CRYPT_22211, SWS_CRYPT_22201

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class MsgRecoveryPublicCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|   C2) CryptoAlgId = "REC/RSA-2048"
|   C3) :ref:`KeyData-20`
|   C4) :ref:`KeyData-46`
|   C5) :ref:`KeyData-50`
|   C6) ReadOnlyMemRegion emptyMemRegion = {}
|   C7) ReadOnlyMemRegion sigEncodeOutput = "7026823aea6442453de3f7f8ee79939097097b5b77b676a9a07eed987ea74bb3e9e1872ca83d496b7ef21b93a86d174bc941cb67a310704478c3c62ce71fb9a52f2ac00260a267eb30275e346cae436b2907f2b547d21431eaf505e83c7241c4b21f157753be9a2e1b481fa477bff5b0987541af231a2a879822d63d5afcc0bc6c2011608877598795bfdcbcb16016c972e9dc657f75af5ebd87f38ede29ba95a9072b829d770f04a24b6f5e6b16446b0f693027fa948816db1b1847d10f3a1929d0bb5574b68570c75a42ef40a3a742f5f28bd5de7faa3af11f1a4a2148a2f4ff9c49ee4d6330095c943ab602586a628522c4fe5954dbd202270db7908458e4"
|   C8) ReadOnlyMemRegion msg = "7bac2b252db447af09b67a55a4e955840ae1d6731075d9eb2a9375783ed553ff"
|   C9) const uint8_t msgErr[256]{0}

**<QT-1 : MsgRecoveryPublicCtx VerifyErrors>**

| **<Objective>**
| Verify the error handling of SetKey and the outputs of GetExtensionService(), GetMaxInputSize(), GetMaxOutputSize().

| **<Summary>**
| Instantiate a MsgRecoveryPublicCtx and  set a known key.
| Call GetExtensionService(), GetMaxInputSize(), GetMaxOutputSize().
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
      -  Create MsgRecoveryPublicCtx with C2) using CryptoProvider from TS1
      -  Valid MsgRecoveryPublicCtx returned
      -  SWS_CRYPT_02410, SWS_CRYPT_20755, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS3]
      -  Call GetExtensionService() on the context created at TS2
      -  Valid instance returned
      -  SWS_CRYPT_22210
   *  -  [TS4]
      -  Call GetMaxInputSize() on the context created at TS2
      -  GetMaxInputSize() should return RSA_KEY_SIZE_256 - AES_BLOCK_SIZE_16 (240)
      -  SWS_CRYPT_22213
   *  -  [TS5]
      -  Call GetMaxOutputSize() on the context created at TS2
      -  GetMaxOutputSize() should return RSA_KEY_SIZE_256 - AES_BLOCK_SIZE_16 (240)
      -  SWS_CRYPT_22214
   *  -  [TS6]
      -  Import and instantiate a PublicKey according to C3)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS7]
      -  Set the instantiated PublicKey from TS6 on context created at TS2
      -  SetKey shall return kIncompatibleObject error
      -  SWS_CRYPT_01823, SWS_CRYPT_22211
   *  -  [TS8]
      -  Import and instantiate a PublicKey according to C4)
      -  SetKey shall return kUsageViolation error
      -  SWS_CRYPT_01823, SWS_CRYPT_20730
   *  -  [TS9]
      -  Import and instantiate a PublicKey according to C5) on context created at TS1
      -  SetKey successful
      -  SWS_CRYPT_01823, SWS_CRYPT_22211
   *  -  [TS10]
      -  Call Reset() on the context from TS2
      -  The context now isn`t initialized hint -> use MsgRecoveryPublicCtx::IsInitialized()
      -  SWS_CRYPT_22212

**<QT-5 : MsgRecoveryPublicCtx DecodeAndVerify>**

| **<Objective>**
| Verify the error handling of DecodeAndVerify.

| **<Summary>**
| Instantiate a MsgRecoveryPublicCtx and  set a known key, then call DecodeAndVerify().
| Decode the message from the provided signature and return the message only after successful verification.
| Verify if the generated errors by calling DecodeAndVerify() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate the Crypto provider with C1) (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create MsgRecoveryPublicCtx with C2) using CryptoProvider from TS1
      -  Valid MsgRecoveryPublicCtx returned
      -  SWS_CRYPT_02410, SWS_CRYPT_20755, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS3]
      -  Call DecodeAndVerify() with C6)
      -  DecodeAndVerify() shall return kUninitializedContext
      -  SWS_CRYPT_02422
   *  -  [TS4]
      -  Import and instantiate a PublicKey according to C5)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS5]
      -  Set the PublicKey from TS4 on verifier context from TS1
      -  SetKey succesful
      -  SWS_CRYPT_01823, SWS_CRYPT_22211
   *  -  [TS6]
      -  Call DecodeAndVerify() with C6)
      -  DecodeAndVerify() shall return kInvalidInputSize
      -  SWS_CRYPT_02422, SWS_CRYPT_22216
   *  -  [TS7]
      -  Call DecodeAndVerify() with C9)
      -  DecodeAndVerify() shall return kAuthTagNotValid
      -  SWS_CRYPT_02422, SWS_CRYPT_22216
   *  -  [TS8]
      -  Call DecodeAndVerify() with C7)
      -  DecodeAndVerify() successful, should return the message decoded, that should be equal with C8).
      -  SWS_CRYPT_02422, SWS_CRYPT_22216
