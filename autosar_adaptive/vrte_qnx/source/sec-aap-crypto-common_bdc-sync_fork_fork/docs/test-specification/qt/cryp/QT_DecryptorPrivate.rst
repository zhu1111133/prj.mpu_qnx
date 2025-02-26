DecryptorPrivate
================

.. test_spec:: DecryptorPrivate
  	:id: TS_BT_DecryptorPrivate
  	:status: accepted
   	:links: TC_SecuredKeyImport
   	:tests: PUB_DECRYPTORPRIVATECTX, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_13102, SWS_CRYPT_20099, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_02700, SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_20800, SWS_CRYPT_02701, SWS_CRYPT_20751, SWS_CRYPT_02703, SWS_CRYPT_02705, SWS_CRYPT_02726, SWS_CRYPT_20810, SWS_CRYPT_20812, SWS_CRYPT_02706, SWS_CRYPT_20801, SWS_CRYPT_20802, SWS_CRYPT_20811, SWS_CRYPT_20401, SWS_CRYPT_40962, SWS_CRYPT_03910

Qualification tests in this test specification verify all functional requirements for the
implementation of the virtual class DecryptorPrivateCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated


| **<Configuration>**
|    C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|    C2) StringView decryptAlgId = "DEC/RSA-2048/PKCS1-v1_5"
|    C3) StringView wrongAlgId = "WRONG"
|    C4) StringView localRng = "RNG/LOCAL"
|    C5) :ref:`KeyData-48`
|    C6) :ref:`KeyData-49`
|    C7) ReadOnlyMemRegion memRegion(cipherText) = "00C208427286694544C0D09F23B27A2627B9402ECD2502A4DE2FF75E4432B7F69506031A60624F5252E0A4791FC962CF9EAAF2EF3E3AC5556C22AC6D7B6A625DDF53B6B53FE4581A278284420E443511F584982D263924144B03BDFDB6CD1A5D3BD60C44B3A9F7469D052C116CF418133B2EAEFB723BD7653F8ED299FCA749AE6A69544A227B959514E95C89E0AEEA5A262AE88B03F4FA2C4B51F9C704311253A4FF60AD28DA6E81445771CAD78DD8C2A5334F681F9D184289F468B34AED421AE173C296F47110192A4397B9A2A9414526FE3ECD76A0D2EAD473E77F43BF3F47F94E18D0A2119F24778130988DF42CF04E3BF6208E7BDBC6C79394C90B43C1E7"
|    C8) ReadOnlyMemRegion emptyMemRegion = {}
|    C9) ReadOnlyMemRegion expectedOutput(plainText)  = "73087c9aa1d35b7479206cdc99134a3c68d1ae501022079f4f8ac9b7bc22efcb5ce0aae67b990017a442fa6f9f968268ec823639eddfc3176302306092a864886f70d010915311604147b32a5505d7f7d7efc9af563c9d82c2970728029304f06092a864886f70d01091431421e400056002e0056004f00430047002e005700570045002e0056004c00560043002e0031003100320032003300330034003400350035003600360037003700380038308201bc06092a864886f70d010701a08201ad048201a930820"
|    C10) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP"
|    C11) StringView = "RSA-2048"

**QT-1 : DecryptorPrivateCtx SetKey**

| **<Objective>**
| Verify the error handling of SetKey.

| **<Summary>**
| Instantiate a DecryptorPrivateCtx and set a known key.
| Verify the implementation of errors and correct behaviour by calling SetKey().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  - Test Step
      - Description
      - Pass Criteria
      - Requirement tested
   *  - [TS1]
      - Instantiate the Crypto provider with C1 (LoadCryptoProvider)
      - Valid instance returned
      - [SWS_CRYPT_00005], [SWS_CRYPT_00006], [SWS_CRYPT_00009], [SWS_CRYPT_20099]
   *  - [TS2]
      - Create DecryptorPrivateCtx according to C3) use CryptoProvider->ConvertToAlgId(C3) -> cryptoProvider->CreateDecryptorPrivateCtx(C3)
      - kUnknownIdentifier returned
      - [SWS_CRYPT_02700], [SWS_CRYPT_02701], [SWS_CRYPT_20751],  [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_20800], [SWS_CRYPT_20801], [SWS_CRYPT_20401]
   *  - [TS3]
      - Create DecryptorPrivateCtx according to C4) use CryptoProvider->ConvertToAlgId(C4) -> cryptoProvider->CreateDecryptorPrivateCtx(C4)
      - kInvalidArgument returned
      - [SWS_CRYPT_02700], [SWS_CRYPT_02701], [SWS_CRYPT_20751],  [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_20800]
   *  - [TS4]
      - Create DecryptorPrivateCtx according to C2)
      - Valid DecryptorPrivateCtx returned
      - [SWS_CRYPT_02700], [SWS_CRYPT_02701], [SWS_CRYPT_20751],  [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_20800]
   *  - [TS5]
      - Import and instantiate a PrivateKey according to C6)
      - Valid PrivateKey returned
      - [SWS_CRYPT_04204], [SWS_CRYPT_20730]
   *  - [TS6]
      - Set the instantiated PrivateKey from TS3 on context created at TS2
      - SetKey shall return kUsageViolation error
      - [SWS_CRYPT_02703], [SWS_CRYPT_20810]
   *  - [TS7]
      - Import and instantiate a PrivateKey according to C5)
      - Valid PrivateKey returned
      - [SWS_CRYPT_04204], [SWS_CRYPT_20730]
   *  - [TS8]
      - Set the instantiated PrivateKey from TS5 on context created at TS2
      - SetKey successful
      - [SWS_CRYPT_02703], [SWS_CRYPT_20810]

**<QT-2 : DecryptorPrivateCtx - ProcessBlock>**

| **<Objective>**
| Verify error handling of ProcessBlock().

| **<Summary>**
| Instantiate a DecryptorPrivateCtx, set a known key, call ProcessBlock() on the provided ReadOnlyMemRegion to make the decryption operation and return the result.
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
      -  Instantiate the Crypto provider with C1 (LoadCryptoProvider)
      -  Valid instance returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00006], [SWS_CRYPT_00009], [SWS_CRYPT_20099]
   *  -  [TS2]
      -  Create DecryptorPrivateCtx according to C2)
      -  Valid DecryptorPrivateCtx returned
      -  [SWS_CRYPT_02700], [SWS_CRYPT_02701], [SWS_CRYPT_20751],  [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_20800]
   *  -  [TS3]
      -  Call ProcessBlock() using ReadOnlyMemRegion from C7) -> DecryptorPrivateCtx::ProcessBlock(C7)
      -  kUnitializedContext returned
      -  [SWS_CRYPT_02705], [SWS_CRYPT_02706], [SWS_CRYPT_02726], [SWS_CRYPT_20812]
   *  -  [TS4]
      -  Import and instantiate a PrivateKey according to C5)
      -  Valid PrivateKey returned
      -  [SWS_CRYPT_04204], [SWS_CRYPT_20730]
   *  -  [TS5]
      -  Initialize DecryptorPrivateCtx from TS2 using the key from TS4
      -  DecryptorPrivateCtx is initialized
      -  [SWS_CRYPT_02703], [SWS_CRYPT_20810]
   *  -  [TS6]
      -  Call ProcessBlock() using ReadOnlyMemRegion from C8) and suppressPadding = false -> DecryptorPrivateCtx::ProcessBlock(C8, false)
      -  kInvalidInputSize returned
      -  [SWS_CRYPT_02705], [SWS_CRYPT_02706], [SWS_CRYPT_02726], [SWS_CRYPT_20812]
   *  -  [TS7]
      -  Call ProcessBlock() using the ReadOnlyMemRegion from C7 -> DecryptorPrivateCtx::ProcessBlock(C7)
      -  ProcessBlock() called successfully.
      -  [SWS_CRYPT_02705], [SWS_CRYPT_02706], [SWS_CRYPT_02726], [SWS_CRYPT_20812]
   *  -  [TS8]
      -  Compare the output from TS7 with the expected output from C9)
      -  Result matches C9)
      -
   *  -  [TS9]
      -  Call GetCryptoService() on the context from TS2
      -  Valid unique pointer to the CryptoService instance returned
      -  [SWS_CRYPT_20802]
   *  -  [TS10]
      -  Call Reset() on the context from TS2
      -  The context now isn`t initialized hint -> use DecryptorPublicCtx::IsInitialized()
      -  [SWS_CRYPT_20811]

**<QT-3 : SetKey Different Provider>**

| **<Objective>**
| Verify the error handling of SetKey if the key belongs to a different Provider.

| **<Summary>**
| Instantiate a DecryptorPrivateCtx and  set a known key that belongs to a different CryptoProvider.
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
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00006], [SWS_CRYPT_00009], [SWS_CRYPT_20099]
   *  -  [TS2]   
      -  Instantiate the Crypto provider with C10 (LoadCryptoProvider)
      -  Valid instance returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00006], [SWS_CRYPT_00009], [SWS_CRYPT_20099]
   *  -  [TS3]
      -  Create a DecryptorPrivateCtx with algId C2 using crypto provider from TS1
      -  Valid DecryptorPrivateCtx returned
      -  [SWS_CRYPT_02700], [SWS_CRYPT_02701], [SWS_CRYPT_20751],  [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_20800]
   *  -  [TS4]
      -  Using crypto provider from TS2 generate a private key with algId C11 and kAllowDataDecryption
      -  Valid key returned
      -  [SWS_CRYPT_13102], [SWS_CRYPT_40962]
   *  -  [TS5]
      -  Call SetKey on the DecryptorPrivateCtx from TS3 using the key from TS4
      -  kIncompatibleObject returned
      -  [SWS_CRYPT_02703], [SWS_CRYPT_20810]
