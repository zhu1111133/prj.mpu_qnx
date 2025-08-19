Context creation and Crypto Object generation APIs
==================================================

.. test_spec:: CryptoProviderContextCreationAPIs
	:id: TS_BT_CryptoProviderContextCreationAPIs
	:status: accepted
	:tests: PUB_CRYPTOPROVIDER, PUB_LOADCRYPTOPROVIDER, PUB_CRYPTOPRIMITIVEID, PUB_PUBLICKEY, PUB_PRIVATEKEY, PUB_SYMMETRICKEY, PUB_SECRETSEED, PUB_SIGNATURE, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON,SWS_CRYPT_00901, SWS_CRYPT_00004, SWS_CRYPT_00005, SWS_CRYPT_00006, SWS_CRYPT_00007, SWS_CRYPT_00009, SWS_CRYPT_00500, SWS_CRYPT_20741, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_22901, SWS_CRYPT_00506, SWS_CRYPT_00601, SWS_CRYPT_20748, SWS_CRYPT_21501, SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_21101, SWS_CRYPT_40960, SWS_CRYPT_20761, SWS_CRYPT_23301, SWS_CRYPT_01200, SWS_CRYPT_20746, SWS_CRYPT_22101, SWS_CRYPT_20742, SWS_CRYPT_23701, SWS_CRYPT_40964, SWS_CRYPT_20744, SWS_CRYPT_23601, SWS_CRYPT_01806, SWS_CRYPT_20745, SWS_CRYPT_20101, SWS_CRYPT_40965, SWS_CRYPT_20743, SWS_CRYPT_24001, SWS_CRYPT_02400, SWS_CRYPT_20757, SWS_CRYPT_24101, SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_23501, SWS_CRYPT_40966, SWS_CRYPT_20750, SWS_CRYPT_21001, SWS_CRYPT_40967, SWS_CRYPT_20752, SWS_CRYPT_21801, SWS_CRYPT_40968, SWS_CRYPT_20753, SWS_CRYPT_21401, SWS_CRYPT_40961, SWS_CRYPT_20760, SWS_CRYPT_23301, SWS_CRYPT_40969, SWS_CRYPT_20758, SWS_CRYPT_21301, SWS_CRYPT_03300, SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_23801, SWS_CRYPT_20722, SWS_CRYPT_22501, SWS_CRYPT_00007, SWS_CRYPT_20723, SWS_CRYPT_23001,  SWS_CRYPT_40963, SWS_CRYPT_10300, SWS_CRYPT_10301, SWS_CRYPT_03905, SWS_CRYPT_13000, SWS_CRYPT_13001, SWS_CRYPT_13002, SWS_CRYPT_13003, SWS_CRYPT_20700, SWS_CRYPT_22500, SWS_CRYPT_23000, SWS_CRYPT_20600, SWS_CRYPT_40958, SWS_CRYPT_20500, SWS_CRYPT_20400, SWS_CRYPT_23300, SWS_CRYPT_10303, SWS_CRYPT_20710, SWS_CRYPT_20411, SWS_CRYPT_23002, SWS_CRYPT_20402, SWS_CRYPT_20712, SWS_CRYPT_20654, SWS_CRYPT_03904, SWS_CRYPT_03906, SWS_CRYPT_20652, SWS_CRYPT_20651, SWS_CRYPT_20513, SWS_CRYPT_20502, SWS_CRYPT_20501, SWS_CRYPT_23802, SWS_CRYPT_EXT_00017, SWS_CRYPT_EXT_00018

Qualification tests in this test specification verify the functional requirements for the context creation APIs and crypto object generation APIs from
the implementation of the virtual class CryptoProvider.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated

| **<Configuration>**
|	C1) StringView wrongAlgId = "WRONG"
|	C2) StringView localRng = "RNG/LOCAL"
|	C3) StringView globalRng = "RNG/GLOBAL"
|	C4) StringView kdfAlgId = "PBKDF2,SHA-1"
|	C5) StringView hashFuncAlgId = "SHA-1"
|	C6) StringView macAlgId = "GMAC/AES-128"
|	C7) StringView blockCipherAlgId = "ECB/AES-128/PKCS7"
|	C8) StringView streamCipherAlgId = "CTR/AES-128"
|	C9) StringView authCipherlgId = "GCM/AES-128"
|	C10) StringView keyWrapperAlgId = "KEYWRAP/AES-128"
|	C11) StringView verifierAlgId = "RSASSA/PSS,RSA-2048"
|	C12) StringView signerPrivateAlgId = "RSASSA/PSS,SHA-1,RSA-2048"
|	C13) StringView sigEncodeAlgId = "SIG/RSA-2048"
|	C14) StringView msgRecoveryAlgId = "REC/RSA-2048"
|	C15) StringView encryptorAlgId = "ENC/RSA-2048"
|	C16) StringView keyEncapsulatorAlgId = "KEM/RSA-2048"
|	C17) StringView signatureAlgId = "RSASSA/PSS,RSA-2048"
|	C18) ReadOnlyMemRegion signatureData {256 bytes length random message}
|	C19) ReadOnlyMemRegion digest = "0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x00, 0x01,0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x00, 0x01, 0x02, 0x03"
|	C20) ReadOnlyMemRegion invalidDigest = "0x00, 0x01, 0x02, 0x03, 0x04"
|	C21) StringView keyAlgId = "RSA-2048"
|	C22) StringView incompatibleKeyAlgId = "ED25519"
|	C23) StringView shaAlgId = "SHA-512"
|	C24) StringView keyAgreementAlgId = "ECDH-256"
|	C25) StringView aesKeyAlgId = "AES-128"
|  	C26) StringView curveKeyAlgId = "CURVE25519"
|  	C27) InstanceSpecifier = “wolfssl”
|	C28) InstanceSpecifier = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP"
|	C29) ara::core::Optional<ReadOnlyMemRegion> = ara::core::nullopt

**<QT-1 : CryptoProvider - CreateRandomGeneratorCtx>**

| **<Objective>**
| Verify the error handling of CreateRandomGeneratorCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a RandomGeneratorCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateRandomGeneratorCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00004], [SWS_CRYPT_00005], [SWS_CRYPT_00006], [SWS_CRYPT_00009], [SWS_CRYPT_20700], [SWS_CRYPT_20710]
   *  -  [TS2]
      -  Create RandomNumberGenerator using a big random value like 123456789 -> cryptoProvider->CreateRandomGeneratorCtx(123456789)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_00500], [SWS_CRYPT_20741], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create RandomNumberGenerator according to C4)  use CryptoProvider->ConvertToAlgId(C4) -> cryptoProvider->CreateRandomGeneratorCtx(C4)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_00500], [SWS_CRYPT_20741], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create RandomNumberGenerator according to C2) -> cryptoProvider->CreateRandomGeneratorCtx()
      -  Valid RandonGeneratorCtx returned
      -  [SWS_CRYPT_00500], [SWS_CRYPT_20741], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_22901]
   *  -  [TS5]
      -  Create RandomNumberGenerator according to C3) -> cryptoProvider->CreateRandomGeneratorCtx(C3)
      -  Valid RandonGeneratorCtx returned -> GLOBAL
      -  [SWS_CRYPT_00500], [SWS_CRYPT_20741], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_22901], [SWS_CRYPT_00506]

**<QT-2 : CryptoProvider - CreateKeyDerivationFunctionCtx>**

| **<Objective>**
| Verify the error handling of CreateKeyDerivationFunctionCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a KeyDerivationFunctionCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateKeyDerivationFunctionCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27), then test equality between C1) and kAlgIdUndefined | kAlgIdAny | kAlgIdDefault | kAlgIdNone. Also do this for C2)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00004], [SWS_CRYPT_00005], [SWS_CRYPT_00006],[SWS_CRYPT_00009], [SWS_CRYPT_13000], [SWS_CRYPT_13001], [SWS_CRYPT_13002], [SWS_CRYPT_13003]
   *  -  [TS2]
      -  Create CreateKeyDerivationFunctionCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateKeyDerivationFunctionCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_00601], [SWS_CRYPT_20748], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create CreateKeyDerivationFunctionCtx according to C2) use CryptoProvider->ConvertToAlgId(C2)-> cryptoProvider->CreateKeyDerivationFunctionCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_00601], [SWS_CRYPT_20748], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create CreateKeyDerivationFunctionCtx according to C4) use CryptoProvider->ConvertToAlgId(C4) -> cryptoProvider->CreateKeyDerivationFunctionCtx(C4)
      -  Valid KeyDerivationFunctionCtx returned
      -  [SWS_CRYPT_00601], [SWS_CRYPT_20748], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_21501], [SWS_CRYPT_20400]

**<QT-3 : CryptoProvider - CreateHashFunctionCtx>**

| **<Objective>**
| Verify the error handling of CreateHashFunctionCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a CreateHashFunctionCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateHashFunctionCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create CreateHashFunctionCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateHashFunctionCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_00901], [SWS_CRYPT_20747], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create CreateHashFunctionCtx according to C2) use CryptoProvider->ConvertToAlgId(C2)-> cryptoProvider->CreateHashFunctionCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_00901], [SWS_CRYPT_20747], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create CreateHashFunctionCtx according to C5) use CryptoProvider->ConvertToAlgId(C5) -> cryptoProvider->CreateHashFunctionCtx(C5)
      -  Valid HashFunctionCtx returned
      -  [SWS_CRYPT_00901], [SWS_CRYPT_20747], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_21101], SWS_CRYPT_20400

**<QT-4 : CryptoProvider - CreateHashDigest>**

| **<Objective>**
| Verify the error handling of CreateHashDigest().

| **<Summary>**
| Instantiate a CryptoProvider and create a HashDigest.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateHashDigest() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create CreateHashDigest according to C1) and C19 use CryptoProvider->ConvertToAlgId(C1)-> cryptoProvider->CreateHashDigest(C1,C19)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_40960], [SWS_CRYPT_20761], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create CreateHashDigest according to C2) and C19 use CryptoProvider->ConvertToAlgId(C2)-> cryptoProvider->CreateHashDigest(C2, C19)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40960], [SWS_CRYPT_20761], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create CreateHashDigest according to C5) and C20 use CryptoProvider->ConvertToAlgId(C5) -> cryptoProvider->CreateHashDigest(C5, C20)
      -  kInvalidInputSize returned
      -  [SWS_CRYPT_40960], [SWS_CRYPT_20761], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS5]
      -  Create CreateHashDigest according to C5) and C19 -> cryptoProvider->CreateHashDigest(C5, C19)
      -  Valid Signature returned
      -  [SWS_CRYPT_40960], [SWS_CRYPT_20761], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_23301]

**<QT-5 : CryptoProvider - CreateMessageAuthnCodeCtx>**

| **<Objective>**
| Verify the error handling of CreateMessageAuthCodeCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a MessageAuthnCodeCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateMessageAuthnCodeCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create CreateMessageAuthCodeCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateMessageAuthCodeCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_01200], [SWS_CRYPT_20746],  [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create CreateMessageAuthCodeCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateMessageAuthCodeCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_01200], [SWS_CRYPT_20746],  [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create CreateMessageAuthCodeCtx according to C6) use CryptoProvider->ConvertToAlgId(C6) -> cryptoProvider->CreateMessageAuthCodeCtx(C6)
      -  Valid MessageAuthnCodeCtx returned
      -  [SWS_CRYPT_01200], [SWS_CRYPT_20746],  [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_22101], SWS_CRYPT_20400

**<QT-6 : CryptoProvider - CreateSymmetricBlockCipherCtx>**

| **<Objective>**
| Verify the error handling of CreateSymmetricBlockCipherCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a SymmetricBlockCipherCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateSymmetricBlockCipherCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a SymmetricBlockCipherCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateSymmetricBlockCipherCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_01200], [SWS_CRYPT_20742], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create a SymmetricBlockCipherCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateSymmetricBlockCipherCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_01200], [SWS_CRYPT_20742], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create a SymmetricBlockCipherCtx according to C7) use CryptoProvider->ConvertToAlgId(C7) -> cryptoProvider->CreateSymmetricBlockCipherCtx(C7)
      -  Valid SymmetricBlockCipherCtx returned
      -  [SWS_CRYPT_01200], [SWS_CRYPT_20742], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_23701]

**<QT-7 : CryptoProvider - CreateStreamCipherCtx>**

| **<Objective>**
| Verify the error handling of CreateStreamCipherCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a StreamCipherCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateStreamCipherCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create CreateStreamCipherCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateStreamCipherCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_40964], [SWS_CRYPT_20744], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create CreateStreamCipherCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateStreamCipherCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40964], [SWS_CRYPT_20744], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create CreateStreamCipherCtx according to C8) use CryptoProvider->ConvertToAlgId(C8) -> cryptoProvider->CreateStreamCipherCtx(C8)
      -  Valid StreamCipherCtx returned
      - [SWS_CRYPT_40964], [SWS_CRYPT_20744], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_23601], SWS_CRYPT_20400

**<QT-8 : CryptoProvider - CreateAuthCipherCtx>**

| **<Objective>**
| Verify the error handling of CreateAuthCipherCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a AuthCipherCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateAuthCipherCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create CreateAuthCipherCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateAuthCipherCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_01806], [SWS_CRYPT_20745], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create CreateAuthCipherCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateAuthCipherCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_01806], [SWS_CRYPT_20745], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create CreateAuthCipherCtx according to C9) use CryptoProvider->ConvertToAlgId(C9) -> cryptoProvider->CreateAuthCipherCtx(C9)
      -  Valid AuthCipherCtx returned
      -  [SWS_CRYPT_01806], [SWS_CRYPT_20745], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_20101], SWS_CRYPT_20400

**<QT-9 : CryptoProvider - CreateSymmetricKeyWrapperCtx>**

| **<Objective>**
| Verify the error handling of CreateSymmetricKeyWrapperCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a SymmetricKeyWrapperCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateSymmetricKeyWrapperCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a SymmetricKeyWrapperCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateSymmetricKeyWrapperCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_40965], [SWS_CRYPT_20743], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create a SymmetricKeyWrapperCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateSymmetricKeyWrapperCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40965], [SWS_CRYPT_20743], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create a SymmetricKeyWrapperCtx according to C10) use CryptoProvider->ConvertToAlgId(C10) -> cryptoProvider->CreateSymmetricKeyWrapperCtx(C10)
      -  Valid SymmetricKeyWrapperCtx returned
      -  [SWS_CRYPT_40965], [SWS_CRYPT_20743], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_24001], SWS_CRYPT_20400

**<QT-10 : CryptoProvider - CreateVerifierPublicCtx>**

| **<Objective>**
| Verify the error handling of CreateVerifierPublicCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a VerifierPublicCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateVerifierPublicCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a VerifierPublicCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateVerifierPublicCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_02400], [SWS_CRYPT_20757], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create a VerifierPublicCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateVerifierPublicCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_02400], [SWS_CRYPT_20757], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create a VerifierPublicCtx according to C11) use CryptoProvider->ConvertToAlgId(C11) -> cryptoProvider->CreateVerifierPublicCtx(C11)
      -  Valid VerifierPublicCtx returned
      - [SWS_CRYPT_02400], [SWS_CRYPT_20757], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_24101], SWS_CRYPT_20400

**<QT-11 : CryptoProvider - CreateSignerPrivateCtx>**

| **<Objective>**
| Verify the error handling of CreateSignerPrivateCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a SignerPrivateCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateSignerPrivateCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a SignerPrivateCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateSignerPrivateCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_02408], [SWS_CRYPT_20756], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create a SignerPrivateCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateSignerPrivateCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_02408], [SWS_CRYPT_20756], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create a SignerPrivateCtx according to C12) use CryptoProvider->ConvertToAlgId(C12) -> cryptoProvider->CreateSignerPrivateCtx(C12)
      -  Valid SignerPrivateCtx returned
      -  [SWS_CRYPT_02408], [SWS_CRYPT_20756], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_23501], SWS_CRYPT_20400

**<QT-12 : CryptoProvider - CreateSigEncodePrivateCtx>**

| **<Objective>**
| Verify the error handling of CreateSigEncodePrivateCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a SigEncodePrivateCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateSigEncodePrivateCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a SigEncodePrivateCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateSigEncodePrivateCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_02409], [SWS_CRYPT_20754], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create a SigEncodePrivateCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateSigEncodePrivateCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_02409], [SWS_CRYPT_20754], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create a SigEncodePrivateCtx according to C13) use CryptoProvider->ConvertToAlgId(C13) -> cryptoProvider->CreateSigEncodePrivateCtx(C13)
      -  kUnsupported returned (For the moment) -> DONT FORGET TO ADD SWS_CRYPT_02409, SWS_CRYPT_23201 and SWS_CRYPT_20754 into the ":tests:" field when a correct implementation will be available
      -  [SWS_CRYPT_02409], [SWS_CRYPT_20754], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_20400], [SWS_CRYPT_23201]

**<QT-13 : CryptoProvider - CreateMsgRecoveryPublicCtx>**

| **<Objective>**
| Verify the error handling of CreateMsgRecoveryPublicCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a MsgRecoveryPublicCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateMsgRecoveryPublicCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a MsgRecoveryPublicCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateMsgRecoveryPublicCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_02410], [SWS_CRYPT_20755], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create a MsgRecoveryPublicCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateMsgRecoveryPublicCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_02410], [SWS_CRYPT_20755], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create a MsgRecoveryPublicCtx according to C14) use CryptoProvider->ConvertToAlgId(C14) -> cryptoProvider->CreateMsgRecoveryPublicCtx(C14)
      -  kUnsupported returned (For the moment) -> DONT FORGET TO ADD SWS_CRYPT_02410, SWS_CRYPT_22201 and SWS_CRYPT_20755 into the ":tests:" field when a correct implementation will be available
      -  [SWS_CRYPT_02410], [SWS_CRYPT_20755], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_22201], SWS_CRYPT_20400

**<QT-14 : CryptoProvider - CreateEncryptorPublicCtx>**

| **<Objective>**
| Verify the error handling of CreateEncryptorPublicCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a EncryptorPublicCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateEncryptorPublicCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a EncryptorPublicCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateEncryptorPublicCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_40966], [SWS_CRYPT_20750], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create a EncryptorPublicCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateEncryptorPublicCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40966], [SWS_CRYPT_20750], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create a EncryptorPublicCtx according to C15) use CryptoProvider->ConvertToAlgId(C15) -> cryptoProvider->CreateEncryptorPublicCtx(C15)
      -  Valid EncryptorPublicCtx returned
      -  [SWS_CRYPT_40966], [SWS_CRYPT_20750], [SWS_CRYPT_40970], [SWS_CRYPT_20711],  [SWS_CRYPT_21001], SWS_CRYPT_20400

**<QT-15 : CryptoProvider - CreateKeyEncapsulatorPublicCtx>**

| **<Objective>**
| Verify the error handling of CreateKeyEncapsulatorPublicCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a KeyEncapsulatorPublicCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateKeyEncapsulatorPrivateCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a KeyEncapsulatorPublicCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateKeyEncapsulatorPrivateCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_40967], [SWS_CRYPT_20752], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create a KeyEncapsulatorPublicCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateKeyEncapsulatorPrivateCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40967], [SWS_CRYPT_20752], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create a KeyEncapsulatorPublicCtx according to C16) use CryptoProvider->ConvertToAlgId(C16) -> cryptoProvider->CreateKeyEncapsulatorPrivateCtx(C16)
      -  Valid KeyEncapsulatorPublicCtx returned
      -  [SWS_CRYPT_40967], [SWS_CRYPT_20752], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_21801], SWS_CRYPT_20400

**<QT-16 : CryptoProvider - CreateKeyDecapsulatorPrivateCtx>**

| **<Objective>**
| Verify the error handling of CreateKeyDecapsulatorPrivateCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a KeyDecapsulatorPrivateCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateKeyDecapsulatorPrivateCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a KeyDecapsulatorPrivateCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateKeyDecapsulatorPrivateCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_40968], [SWS_CRYPT_20753], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create a KeyDecapsulatorPrivateCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateKeyDecapsulatorPrivateCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40968], [SWS_CRYPT_20753], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS4]
      -  Create a KeyDecapsulatorPrivateCtx according to C16) use CryptoProvider->ConvertToAlgId(C16) -> cryptoProvider->CreateKeyDecapsulatorPrivateCtx(C16)
      -  Valid KeyDecapsulatorPrivateCtx returned
      -  [SWS_CRYPT_40968], [SWS_CRYPT_20753], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_21401], SWS_CRYPT_20400

**<QT-17 : CryptoProvider - CreateSignature>**

| **<Objective>**
| Verify the error handling of CreateSignature().

| **<Summary>**
| Instantiate a CryptoProvider and create a Signature.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateSignature() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Generate a PrivateKey with C21) and kAllowSignature use CryptoProvider->ConvertToAlgId(C21) -> cryptoProvider->GeneratePrivateKey(C21, kAllowSignature)
      -  Valid PrivateKey returned
      -  [SWS_CRYPT_40962]
   *  -  [TS3]
      -  Generate PrivateKey with C22) and kAllowSignature use CryptoProvider->ConvertToAlgId(C22) -> cryptoProvider->GeneratePrivateKey(C22, kAllowSignature)
      -  Valid PrivateKey returned
      -  [SWS_CRYPT_40962]
   *  -  [TS4]
      -  Create a Signature using the key from TS2 and C1, C18, C5 -> cryptoProvider->CreateSignature(C1, C18, TS2, C5)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_40961], [SWS_CRYPT_20760], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS5]
      -  Create a Signature using the key from TS2 and C3, C18, C5 -> cryptoProvider->CreateSignature(C3,C18,TS2, C5) => Invalid singAlgId
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40961], [SWS_CRYPT_20760], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS6]
      -  Create a Signature using the key from TS2 and C17, C18, C3 -> cryptoProvider->CreateSignature(C17,C18,TS2, C3)  => Invalid shaAlgId
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40961], [SWS_CRYPT_20760], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS7]
      -  Create a Signature using the key from TS2 and C17, C20, C5 -> cryptoProvider->CreateSignature(C17,C20,TS2, C5)
      -  kInvalidInputSize returned
      -  [SWS_CRYPT_40961], [SWS_CRYPT_20760], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS8]
      -  Create a Signature using the key from TS2 and C17, C18, C23 -> cryptoProvider->CreateSignature(C17,C18,TS2, C23) => incompatible SHA algId
      -  kIncompatibleArguments returned
      -  [SWS_CRYPT_40963], [SWS_CRYPT_20742], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS9]
      -  Create a Signature using the key from TS3 and C17, C18, C5 -> cryptoProvider->CreateSignature(C17,C18,TS3, C5) => incompatible Key AlgId
      -  kIncompatibleArguments returned
      -  [SWS_CRYPT_40961], [SWS_CRYPT_20760], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS10]
      -  Create a Signature using the key from TS2 and C17, C18, C5 -> cryptoProvider->CreateSignature(C17,C18,TS2, C5)
      -  Valid Signature returned
      -  [SWS_CRYPT_40961], [SWS_CRYPT_20760], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_23301] , [SWS_CRYPT_23300]

**<QT-18 : CryptoProvider - CreateKeyAgreementPrivateCtx>**

| **<Objective>**
| Verify the error handling of CreateKeyAgreementPrivateCtx().

| **<Summary>**
| Instantiate a CryptoProvider and create a KeyAgreementPrivateCtx.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling CreateKeyAgreementPrivateCtx() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a KeyAgreementPrivateCtx according to C1) use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->CreateKeyAgreementPrivateCtx(C1)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_40969], [SWS_CRYPT_20758], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create a KeyAgreementPrivateCtx according to C2) use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->CreateKeyAgreementPrivateCtx(C2)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40969], [SWS_CRYPT_20758], [SWS_CRYPT_40970], [SWS_CRYPT_20711], SWS_CRYPT_20400
   *  -  [TS4]
      -  Create a KeyAgreementPrivateCtx according to C24) use CryptoProvider->ConvertToAlgId(C24) -> cryptoProvider->CreateKeyAgreementPrivateCtx(24)
      -  Valid KeyAgreementPrivateCtx returned
      -  [SWS_CRYPT_40969], [SWS_CRYPT_20758], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_21301]
   *  -  [TS5]
      -  Generate a PrivateKey according to C26 and kAllowDataEncryption -> use CryptoProvider->ConvertToAlgId(C26) -> cryptoProvider->GeneratePrivateKey(26, kAllowDataEncryption)
      -  Valid PrivateKeyReturned returned
      -  [SWS_CRYPT_03300], [SWS_CRYPT_40970], [SWS_CRYPT_20711]

**<QT-19 : CryptoProvider - GenerateSymmetricKey()>**

| **<Objective>**
| Verify the error handling of GenerateSymmetricKey().

| **<Summary>**
| Instantiate a CryptoProvider and create a SymmetricKey.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling GenerateSymmetricKey() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a SymmetricKey according to C1) and kAllowDataDecryption -> use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->GenerateSymmetricKey(C1, kAllowDataDecryption)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_40962], [SWS_CRYPT_20721], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_10300], [SWS_CRYPT_10301]
   *  -  [TS3]
      -  Create a SymmetricKey according to C2) and kAllowDataDecryption -> use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->GenerateSymmetricKey(C2, kAllowDataDecryption)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40962], [SWS_CRYPT_20721], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_10300], [SWS_CRYPT_10301]
   *  -  [TS4]
      -  Create a SymmetricKey according to C25) and kAllowDataDecryption -> use CryptoProvider->ConvertToAlgId(C25) -> cryptoProvider->GenerateSymmetricKey(25, kAllowDataDecryption)
      -  Valid SymmetricKey returned
      -  [SWS_CRYPT_40962], [SWS_CRYPT_20721], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_23801], [SWS_CRYPT_23802], [SWS_CRYPT_20500], [SWS_CRYPT_10300], [SWS_CRYPT_10301]

**<QT-20 : CryptoProvider - GeneratePrivateKey()>**

| **<Objective>**
| Verify the error handling of GeneratePrivateKey().

| **<Summary>**
| Instantiate a CryptoProvider and create a PrivateKey.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling GeneratePrivateKey() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a PrivateKey according to C1) and kAllowDataEncryption -> use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->GeneratePrivateKey(C1, kAllowDataEncryption)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_40962], [SWS_CRYPT_20722], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_20502], [SWS_CRYPT_20501]
   *  -  [TS3]
      -  Create a PrivateKey according to C2) and kAllowDataEncryption -> use CryptoProvider->ConvertToAlgId(C2) -> cryptoProvider->GeneratePrivateKey(C2, kAllowDataEncryption)
      -  kInvalidArgument returned
      -  [SWS_CRYPT_40962], [SWS_CRYPT_20722], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_20502], [SWS_CRYPT_20501]
   *  -  [TS4]
      -  Create a PrivateKey according to C21) and kAllowDataEncryption -> use CryptoProvider->ConvertToAlgId(C21)  -> cryptoProvider->GeneratePrivateKey(23, kAllowDataEncryption)
      -  Valid PrivateKey returned
      -  [SWS_CRYPT_40962], [SWS_CRYPT_20722], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_22501], [SWS_CRYPT_00007], [SWS_CRYPT_22500], [SWS_CRYPT_20500], [SWS_CRYPT_10303]
   *  -  [TS5]
      -  Call IsExportable() on the PrivateKey from TS4
      -  False returned
      -  [SWS_CRYPT_40958], [SWS_CRYPT_20513]

**<QT-21 : CryptoProvider - GenerateSeed()>**

| **<Objective>**
| Verify the error handling of GenerateSeed().

| **<Summary>**
| Instantiate a CryptoProvider and create a PrivateKey.
| Verify if CryptoProvider is correctly instantieted and the thrown errors by calling GenerateSeed() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create a SecretSeed according to C1)  -> use CryptoProvider->ConvertToAlgId(C1) -> cryptoProvider->GenerateSeed(C1, kAllowSignature)
      -  kUnknownIdentifier returned
      -  [SWS_CRYPT_40962], [SWS_CRYPT_20723], [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create a SecretSeed according to C21) and kAllowSignature  -> use CryptoProvider->ConvertToAlgId(C21) -> cryptoProvider->GenerateSeed(C21, kAllowSignature)
      -  Valid SecretSeed returned
      -  [SWS_CRYPT_40962], [SWS_CRYPT_20723], [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_23001], [SWS_CRYPT_23000], [SWS_CRYPT_23002]

**<QT-22 : CryptoPrimitiveId>**

| **<Objective>**
| Verify the correct behavior of CryptoPrimitiveId.

| **<Summary>**
| Create and retrive information using CryptoPrimitiveId.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create an AlgId using C9 -> call CryptoProvider->ConvertToAlgId(C9)
      -  Valid AlgId returned
      -  [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Create an AuthCipherCtx using the CryptoProvider from TS1 and AlgId from TS2 -> CryptoProvider->CreateAuthCipherCtx(TS2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745
   *  -  [TS4]
      -  Call AuthCipherCtx::GetCryptoPrimitiveId on the AuthCipherCtx from TS3
      -  Valid unique pointer to a CryptoPrimitiveId
      -  SWS_CRYPT_03904, SWS_CRYPT_20411, SWS_CRYPT_20600
   *  -  [TS5]
      -  Call GetPrimitiveId() on the CryptoPrimitiveId from TS4
      -  Valid AlgId returned
      -  SWS_CRYPT_03906, SWS_CRYPT_20652
   *  -  [TS6]
      -  Compare the AlgId from TS5 with the AlgId from TS2
      -  AlgId from TS5 must be equal with the algId from TS2
      -
   *  -  [TS7]
      -  Call GetPrimitiveName() on the CryptoPrimitiveId from TS4
      -  Valid StringView returned
      -  SWS_CRYPT_03905 ,SWS_CRYPT_20651
   *  -  [TS8]
      -  Compare the StringView from TS7 with the StringView from C9
      -  The StringView from TS7 must be equal with the StringView from C9
      -
   *  -  [TS9]
      -  Call MyProvider() on the AuthCipherCtx from TS3
      -  Valid CryptoProvider returned
      -  SWS_CRYPT_20654
   *  -  [TS10]
      -  Create an AuthCipherCtx using the CryptoProvider from TS9 and AlgId from TS2 -> CryptoProvider->CreateAuthCipherCtx(TS2)
      -  Valid AuthCipherCtx returned
      -  SWS_CRYPT_01806, SWS_CRYPT_20745

**<QT-23 : ConvertToAlgName>**

| **<Objective>**
| Convert a CryptoAlgId into a String .

| **<Summary>**
| Create AlgId and convert it into its related string name.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Create an AlgId using C23 -> call CryptoProvider->ConvertToAlgId(C23)
      -  Valid AlgId returned
      -  [SWS_CRYPT_40970], [SWS_CRYPT_20711], [SWS_CRYPT_20402]
   *  -  [TS3]
      -  Call ConvertToAlgName on the CryptoProvider from TS1 using the AlgId from TS2
      -  Valid String return that must be equal with "SHA-512"
      -  SWS_CRYPT_20712

 **<QT-24 : GetProviderID>**

| **<Objective>**
| Retrieve the crypto provider ID

| **<Summary>**
| Use GetProviderId to get a valid response from wolfssl provider and an error message from dummy CP

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C27)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Retrieve the crypto provider ID by calling GetProviderID() using C29 and an empty ara::core::ReadWriteMemRegion
      -  ASCII representation of "WOLFSSL" returned in the output buffer
      -  [SWS_CRYPT_EXT_00018], [SWS_CRYPT_EXT_00017]
   *  -  [TS3]
      -  Create a CryptoProvider -> LoadCryptoProvider(C28)
      -  Valid instance of CryptoProvider returned
      -  
   *  -  [TS4]
      -  Retrieve the crypto provider ID by calling GetProviderID() using C29 and an empty ara::core::ReadWriteMemRegion
      -  kUnsupported is returned 
      -  [SWS_CRYPT_EXT_00018], [SWS_CRYPT_EXT_00017]
