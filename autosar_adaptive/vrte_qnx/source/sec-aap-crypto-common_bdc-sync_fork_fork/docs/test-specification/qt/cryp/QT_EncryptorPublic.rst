EncryptorPublicCtx
==================================

.. test_spec:: EncryptorPublic
	:id: TS_BT_EncryptorPublic
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: PUB_ENCRYPTORPUBLIC, SB_EXE_CRYPTO_DAEMON,SB_LIB_ARA_CRYPTO, PUB_PUBLICKEY, SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099, SWS_CRYPT_40966, SWS_CRYPT_20750, SWS_CRYPT_21000, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21001, SWS_CRYPT_04204, SWS_CRYPT_02702, SWS_CRYPT_21010, SWS_CRYPT_02700, SWS_CRYPT_02704, SWS_CRYPT_21012, SWS_CRYPT_21002, SWS_CRYPT_21002, SWS_CRYPT_21011, SWS_CRYPT_22511, SWS_CRYPT_22701, SWS_CRYPT_03910

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class EncryptorPublicCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|   C2) StringView = "ENC/RSA-2048"
|   C3) :ref:`KeyData-46`
|   C4) :ref:`KeyData-47`
|   C5) ReadOnlyMemRegion empty ""
|   C6) ReadOnlyMemRegion plainText "73087c9aa1d35b7479206cdc99134a3c68d1ae501022079f4f8ac9b7bc22efcb5ce0aae67b990017a442fa6f9f968268ec823639eddfc3176302306092a864886f70d010915311604147b32a5505d7f7d7efc9af563c9d82c2970728029304f06092a864886f70d01091431421e400056002e0056004f00430047002e005700570045002e0056004c00560043002e0031003100320032003300330034003400350035003600360037003700380038308201bc06092a864886f70d010701a08201ad048201a930820"
|   C7) ReadOnlyMemRegion expectedCipherText "9526cd4e364249ee2a666cfecc41d5c25cfd1091f43474a04dd6497434f1800c679882e7d2144f83d575b3c1ba534694a19e6cf665535f8226d181cf61da2a48be83f7e65e838b6ff6adbfb7e2a60fd640703a873c0d81627b61f5e79317bf35ed8ff631c5fa264d7d6a2c9b3a0170e554d6282236c03ed85d08d7b3b0d33c8d85685e44ecccc579f0745c61f2f92f4402bdfe47f9e6e912e46444f7e7ee3a4298ca9409163c2f778de77c586573b4e296253db9a0c585ccc84a629302cf386258f3c5efd46d0dfb7a231e64417150cdbc3825b2f6ffadc88aecd04fdf2c0700d8c12b9235c986c7f2c86eace9d4aeec2c7b6b376e47faca0f338dc7d9255efc"
|   C8) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP"
|   C9) StringView = "RSA-2048"

**<QT-1 : EncryptorPublic - SetKey-Errors>**

| **<Objective>**
| Verify SetKey`s error handling.

| **<Summary>**
| Instantiate a EncryptorPublicCtx and initialize the context with a known key.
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
      -  Create a EncryptorPublicCtx according to C2) -> CryptoProvider->EncryptorPublicCtx(C2)
      -  Valid EncryptorPublicCtx returned
      -  SWS_CRYPT_40966, SWS_CRYPT_20750, SWS_CRYPT_21000, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21000, SWS_CRYPT_21001
   *  -  [TS3]
      -  Import and instantiate a PublicKey according to C3)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204
   *  -  [TS4]
      -  Initialize the EncryptorPublicCtx from TS2 with the key from TS3 -> EncryptorPublicCtxF::SetKey(TS3)
      -  The function shall return kUsageViolation
      -  SWS_CRYPT_02702, SWS_CRYPT_21010

**<QT-2 : EncryptorPublic - ProcessBlock-Errors>**

| **<Objective>**
| Verify ProcessBlock()`s error handling.

| **<Summary>**
| Instantiate a EncryptorPublicCtx and start the execution of an ecryption operation.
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
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS2]
      -  Create a EncryptorPublicCtx according to C2) -> CryptoProvider->EncryptorPublicCtx(C2)
      -  Valid EncryptorPublicCtx returned
      -  SWS_CRYPT_40966, SWS_CRYPT_20750, SWS_CRYPT_21000, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21000, SWS_CRYPT_21001
   *  -  [TS3]
      -  Call ProcessBlock() on the contex from TS2 using C6 -> EncryptorPublicCtx::ProcessBlock(C6)
      -  The function shall return kUninitializedContext
      -  SWS_CRYPT_02704, SWS_CRYPT_21012
   *  -  [TS4]
      -  Import and instantiate a PublicKey according to C4)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204
   *  -  [TS5]
      -  Initialize the EncryptorPublicCtx from TS2 with the key from TS4 -> EncryptorPublicCtx::SetKey(TS4)
      -  EncryptorPublicCtx is initialized
      -  SWS_CRYPT_02702, SWS_CRYPT_21010
   *  -  [TS6]
      -  Call ProcessBlock() on the contex from TS2 using C5 -> EncryptorPublicCtx::ProcessBlock(C5)
      -  The function shall return kinvalidInputSize
      -  SWS_CRYPT_02704, SWS_CRYPT_21012

**<QT-3 : EncryptorPublic - ProcessBlock-Encrypt>**

| **<Objective>**
| Verify ProcessBlock`s execution and the generation of the ciphertext.

| **<Summary>**
| Instantiate a EncryptorPublicCtx set a known PublicKey and start an ecryption operation.
| Verify correct execution against the expected ciphertext.

.. list-table:: SWS_CRYPT_21012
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
      -  Create a EncryptorPublicCtx according to C2) -> CryptoProvider->EncryptorPublicCtx(C2)
      -  Valid EncryptorPublicCtx returned
      -  SWS_CRYPT_40966, SWS_CRYPT_20750, SWS_CRYPT_21000, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21000, SWS_CRYPT_21001
   *  -  [TS4]
      -  Import and instantiate a PublicKey according to C4)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204
   *  -  [TS5]
      -  Initialize the EncryptorPublicCtx from TS2 with the key from TS4 -> EncryptorPublicCtx::SetKey(TS4)
      -  EncryptorPublicCtx is initialized
      -  SWS_CRYPT_02702, SWS_CRYPT_21010
   *  -  [TS6]
      -  Call ProcessBlock() on the contex from TS2 using C6 -> EncryptorPublicCtx::ProcessBlock(C6)
      -  No errors, valid ciphertext returned that matches the ciphertext from C7
      -  SWS_CRYPT_02700, SWS_CRYPT_02704, SWS_CRYPT_21012
   *  -  [TS7]
      -  Call GetCryptoService() on the contex from TS2
      -  Valid unique pointer to the CryptoService instance returned
      -  SWS_CRYPT_21002
   *  -  [TS8]
      -  Call Reset() on the contex from TS2
      -  The context now isn`t initialized hint -> use EncryptorPublicCtx::IsInitialized()
      -  SWS_CRYPT_21011

**<QT-4 : SetKey Different Provider>**

| **<Objective>**
| Verify the error handling of SetKey if the key belongs to a different Provider.

| **<Summary>**
| Instantiate a EncryptorPublicCtx and  set a known key that belongs to a different CryptoProvider.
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
      -  Instantiate the Crypto provider with C8 (LoadCryptoProvider)
      -  Valid instance returned
      -  SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00009, SWS_CRYPT_20099
   *  -  [TS3]
      -  Create a EncryptorPublicCtx according to C2) -> CryptoProvider->EncryptorPublicCtx(C2)
      -  Valid EncryptorPublicCtx returned
      -  SWS_CRYPT_40966, SWS_CRYPT_20750, SWS_CRYPT_21000, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21000, SWS_CRYPT_21001
   *  -  [TS4]
      -  Using crypto provider from TS2 generate a private key with algId C9 and kAllowDataEncryption -> and get its public key -> crypto::cryp::PrivateKey.GetPublicKey()
      -  Valid public key returned
      -  SWS_CRYPT_22511, SWS_CRYPT_22701
   *  -  [TS5]
      -  Call SetKey on the EncryptorPublicCtx from TS3 using the public key  from TS4 
      -  kIncompatibleObject returned
      -  SWS_CRYPT_02702, SWS_CRYPT_21010
