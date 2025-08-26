VerifierPublic
==============

.. test_spec:: VerifierPublic
	:id: TS_BT_Verify
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON,SWS_CRYPT_00901, SWS_CRYPT_02400, SWS_CRYPT_02408, SWS_CRYPT_20756, SWS_CRYPT_20757, SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_01821, SWS_CRYPT_23515, SWS_CRYPT_24115, SWS_CRYPT_02417, SWS_CRYPT_02418, SWS_CRYPT_02419, SWS_CRYPT_24111, SWS_CRYPT_24112, SWS_CRYPT_24113, SWS_CRYPT_10850, SWS_CRYPT_01820, SWS_CRYPT_02414, SWS_CRYPT_24100, SWS_CRYPT_24114, SWS_CRYPT_24102, SWS_CRYPT_29001, SWS_CRYPT_23311

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class VerifierPublicCtx.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated

| **<Configuration>**
|  C1) :ref:`KeyData-5`
|  C2) :ref:`KeyData-9`
|  C3) :ref:`KeyData-10`
|  C4) :ref:`KeyData-11`
|  C5) CryptoAlgId = "RSASSA/PKCS1-v1_5,SHA-256,RSA-2048"
|  C6) CryptoAlgId = "RSASSA/PKCS1-v1_5,SHA-512,RSA-2048"
|  C7) CryptoAlgId = "SHA-512"
|  C8) CryptoAlgId = "SHA-256"
|  C9) ReadOnlyMemRegion = 0x00010203040506070809A0B0C0D0E0A1
|  C10) ReadOnlyMemRegion = 0x00010203040506070809A0B0C0D0E0F0
|  C11) ReadOnlyMemRegion = 0x0102;
|  C12) ReadOnlyMemRegion = 0x6918d6328ca0a8b64bbe81d91cdea519911b59fc2dbd53af76006fec4b18a320787135ce883b2b2edb26041bf86aa52c230b9620335b6e7f9ec08c7ed6b70823d819e9ab019e9929249f966fdb2069311a0ddc680ac468f514d4ed873b04a6beb0985b91a0cfd8ed51b09f9e6d06da739eaa939d5a00275901c4f8cf25076339
|  C13) ReadOnlyMemRegion = 0x794d0a45bc9fc6febb586e319dfa6924c888594802b9deb9668963fdb309bf02817960a7457106fc474f91601436e8954cbb6815350b2c51b53c968d2c48cc1799550d5d03b41f6e5a8c3c264d2e2fe0b5b8ff53fdcb9dd111c985cb488d7086e6548b4077ec00721c9cb500fe07a031c2030e8ad1dd0112c34ffd9091d77a187aac8661b298eee39eb615f9715c4c48a6762ede55a466ec7f3cdb6a937cfc80188a85d8f8d3a2a80b199ce5e6375af8f02f06d706a34d9cf38318903965db54aaa7d3fa7a7ee58034cd58c8435739c8906366e2ddba293f2fb2c15f07fa4951014471e7f677d3bdacffc4c68a906e08d68b39f9010746cbacd22980cee73e8d
| Note: test vectors from `here <https://csrc.nist.gov/CSRC/media/Projects/Cryptographic-Algorithm-Validation-Program/documents/dss/186-2rsatestvectors.zip>`_

**<QT_1: SetKey>**

| **<Objective>**
| Verify the error handling of SetKey.

| **<Summary>**
| Instantiate a VerifierPublicCtx and  set a known key.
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
      -  Create VerifierPublicCtx according to C5)
      -  Valid VerifierPublicCtx returned
      -  SWS_CRYPT_02400, SWS_CRYPT_20757, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_24100
   *  -  [TS2]
      -  Import and instantiate a PublicKey according to C3)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Set the PublicKey from TS2 on verifier context from TS1
      -  SetKey shall return kUsageViolation error
      -  SWS_CRYPT_01821, SWS_CRYPT_24115
   *  -  [TS4]
      -  Import and instantiate a PublicKey according to C4)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS5]
      -  Set the PublicKey from TS4 on verifier context from TS1
      -  SetKey succesful
      -  SWS_CRYPT_01821, SWS_CRYPT_24115
   *  -  [TS6]
      -  Import and instantiate a PublicKey according to C2) and set it
      -  SetKey shall return kIncompatibleObject error
      -  SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_01821, SWS_CRYPT_01821, SWS_CRYPT_24115
   *  -  [TS7]
      -  Create a new CryptoProvider(different than the one used before), generate a Private Key to get the Public Key and set this key for VerifierPublicCtx from TS1
      -  SetKey shall return kIncompatibleArguments error
      -  SWS_CRYPT_04204, SWS_CRYPT_20730, SWS_CRYPT_01821, SWS_CRYPT_01821, SWS_CRYPT_24115

**<QT_2: VerifyPrehashed(const HashFunctionCtx& hashFn, const Signature& signature, ReadOnlyMemRegion context)>**

| **<Objective>**
| Pre-hashed verification with HashFunctionCtx reference and signature object.

| **<Summary>**
| Instantiate a VerifierPublicCtx and set a known key.
| Instantiate a HashFunctionCtx and hash a known message and then sign it and verify the signature.
| Verify if the generated errors by calling VerifyPrehashed() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VerifierPublicCtx according to C5)
      -  Valid VerifierPublicCtx
      -  SWS_CRYPT_02400, SWS_CRYPT_20757, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Import and instantiate a PublicKey according to C4)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Set the PublicKey from TS2 on verifier context from TS1
      -  SetKey succesful
      -  SWS_CRYPT_01821, SWS_CRYPT_24115
   *  -  [TS4]
      -  Create HashFunctionCtx using C8)
      -  Valid HashFunctionCtx returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS5]
      -  Using the hash context created at TS4, hash the message from C12)(hint: Start(), Update(msg), Finish())
      -  Context updated succesful and finished succesful
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS6]
      -  CreateSignature() using signAlgId from C5), value fom C13), restrictedObj from TS2 and hashAlgId from C8)
      -  Valid signature object returned
      -
   *  -  [TS7]
      -  Call GetHashAlgId on the Signature object from TS6
      -  GetHashAlgId must return SHA-256 AlgId
      -  SWS_CRYPT_23311
   *  -  [TS8]
      -  Using the verifier from TS1 and the hash context from TS4, verify the signature from TS6(i.e. VerifyPreHashed(hashFnCtx,signature)
      -  No errors, TRUE returned
      -  SWS_CRYPT_02417, SWS_CRYPT_24113

**<QT_3: VerifyPrehashed(const HashFunctionCtx& hashFn, ReadOnlyMemRegion signature, ReadOnlyMemRegion context)>**

| **<Objective>**
| Pre-hashed verification errors for the version with signature BLOB.

| **<Summary>**
| Instantiate a VerifierPublicCtx and set a known key.
| Instantiate a HashFunctionCtx and call VerifyPrehashed with the hash context and signature.
| Verify if the generated errors by calling VerifyPrehashed() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Import and instantiate a PublicKey according to C4)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS2]
      -  Create VerifierPublicCtx according to C5)
      -  No errors and valid VerifierPublicCtx returned
      -  SWS_CRYPT_02400, SWS_CRYPT_20757, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS3]
      -  Create a context for HashFunctionCtx according to C8)
      -  Valid HashFunctionCtx returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS4]
      -  Call VerifyPrehashed on the verifier context from TS2 with hash context from TS3 and signature from C10)
      -  VerifyPrehashed shall return kProcessingNotFinished error
      -  SWS_CRYPT_02417, SWS_CRYPT_24114
   *  -  [TS6]
      -  Call functions Start, Update with C9) and Finish() on the hash context from TS3
      -  Context updated succesful and finished succesful
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS7]
      -  Repeat TS4
      -  VerifyPrehashed shall return kUninitializedContext error
      -  SWS_CRYPT_02417, SWS_CRYPT_24114
   *  -  [TS8]
      -  Set the PublicKey from TS1 on verifier context from TS2
      -  SetKey succesful
      -  SWS_CRYPT_01821, SWS_CRYPT_24115
   *  -  [TS9]
      -  Repeat TS3 but use C7)
      -  Valid HashFunctionCtx returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS10]
      -  Repeat TS6 for hash context from TS9
      -  Context updated succesful and finished succesful
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS11]
      -  Repeat TS4 but use hash context from TS9
      -  VerifyPrehashed shall return kInvalidArgument error
      -
   *  -  [TS12]
      -  Call functions Start, Update with C12 and Finish() on the hash context from TS3
      -  Context updated succesful and finished succesful
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS13]
      -  Repeat TS4 with hash context from TS3 and signature from C13
      -  No errors, TRUE returned
      -

**<QT_4: VerifyPrehashed(CryptoAlgId hashAlgId, ReadOnlyMemRegion hashValue, const Signature& signature, ReadOnlyMemRegion context)>**

| **<Objective>**
| Pre-hashed verification errors for the version with signature object.

| **<Summary>**
| Instantiate a VerifierPublicCtx and a HashFunctionCtx. Then call VerifyPreHased.
| Verify if the generated errors by calling VerifyPrehashed() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VerifierPublicCtx according to C5)
      -  Valid VerifierPublicCtx
      -  SWS_CRYPT_02400, SWS_CRYPT_20757, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS2]
      -  Import and instantiate a PublicKey according to C4)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Create HashFunctionCtx using C8) -> Start(),Update(C9) and Finish() are called
      -  Valid HashFunctionCtx that contains a digest value ready for sign returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS4]
      -  Use verifier from TS1 and call VerifyPrehashed with hash context from TS3 and signature from C13)
      -  VerifyPrehashed shall return kUninitializedContext error
      -  SWS_CRYPT_02417, SWS_CRYPT_24111
   *  -  [TS5]
      -  Set the PublicKey from TS2 on verifier context from TS1
      -  SetKey succesful
      -  SWS_CRYPT_01821, SWS_CRYPT_24115
   *  -  [TS6]
      -  Repeat TS4
      -  VerifyPrehashed shall return kInvalidInputSize error
      -  SWS_CRYPT_02417, SWS_CRYPT_24111
   *  -  [TS7]
      -  Call Start() and Update() with C9)(don't call Finish()) on the hash context from TS3
      -  Context updated succesful
      -  SWS_CRYPT_00901, SWS_CRYPT_00919, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS8]
      -  Repeat TS4
      -  VerifyPrehashed shall return kProcessingNotFinished error
      -  SWS_CRYPT_02417, SWS_CRYPT_24111
   *  -  [TS9]
      -  Call Finish() and GetDigest() on the hash context from TS6 and save the returned digest
      -  Valid hash value returned
      -  SWS_CRYPT_00901, SWS_CRYPT_00907, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS10]
      -  CreateSignature() using signAlgId from C5), value fom C13), restrictedObj from TS2 and hashAlgId from C8)
      -  Valid signature object returned
      -
   *  -  [TS11]
      -  Call VerifyPrehashed with hashAlgId from C7), hash value from TS9 and signature from TS10
      -  VerifyPrehashed shall return kInvalidArgument error
      -  SWS_CRYPT_02417, SWS_CRYPT_24111
   *  -  [TS12]
      -  Repeat TS1 but use C6), SetKey() from TS2 on new verifier ctx, then call VerifyPrehashed with hashAlgId from C7), hash value from TS9, signature from TS10
      -  VerifyPrehashed shall return kIncompatibleObject error
      -  SWS_CRYPT_02417, SWS_CRYPT_24111
   *  -  [TS13]
      -  Use verifier from TS1 and call VerifyPrehashed with hash algId from C8, hash value from TS9 and signature from TS10
      -  No errors, TRUE returned
      -  SWS_CRYPT_02417, SWS_CRYPT_24111
   *  -  [TS14]
      -  Import and instantiate a PublicKey according to C3)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS15]
      -  CreateSignature() using signAlgId from C5), value fom C13), restrictedObj from TS14 and hashAlgId from C8)
      -  Valid signature object returned
      -
   *  -  [TS16]
      -  Use verifier from TS1 and call VerifyPrehashed with hash algId from C8, hash value from TS9 and signature from TS15
      -  VerifyPrehashed shall return kBadObjectReference error
      -  SWS_CRYPT_02417, SWS_CRYPT_24111

**<QT_5: Error handling for Verify()>**

| **<Objective>**
| Verify the error handling of verify.

| **<Summary>**
| Instantiate a VerifierPublicCtx and set a known key.
| Verify if the generated errors by calling Verify() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Import and instantiate a PublicKey according to C4)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS2]
      -  Create VerifierPublicCtx according to C5)
      -  Valid VerifierPublicCtx returned
      -  SWS_CRYPT_02400, SWS_CRYPT_20757, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS3]
      -  Call Verify with C9) and C10)
      -  Verify shall return kUninitializedContext error
      -  SWS_CRYPT_02419, SWS_CRYPT_24112
   *  -  [TS4]
      -  Initialize VerifierPublicCtx from TS2 using the key from TS1
      -  VerifierPublicCtx is initlialized
      -  SWS_CRYPT_01821, SWS_CRYPT_24115
   *  -  [TS5]
      -  Call Verify with C9) and C11) as parameters
      -  Verify shall return kInvalidInputSize error
      -  SWS_CRYPT_02419, SWS_CRYPT_24112

**<QT_6: Verify()>**

| **<Objective>**
| Verify the signature generated.

| **<Summary>**
| Instantiate a VerifierPublicCtx and set a known key, then verify the signature.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Import and instantiate a PrivateKey according to C1)
      -  Valid PrivateKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS2]
      -  Import and instantiate a PublicKey according to C4)
      -  Valid PublicKey returned
      -  SWS_CRYPT_04204, SWS_CRYPT_20730
   *  -  [TS3]
      -  Create VerifierPublicCtx according to C5)
      -  Valid VerifierPublicCtx returned
      -  SWS_CRYPT_02400, SWS_CRYPT_20757, SWS_CRYPT_40970, SWS_CRYPT_20711
   *  -  [TS4]
      -  Initialize VerifierPublicCtx from TS3 using the key from TS2
      -  VerifierPublicCtx is initlialized
      -  SWS_CRYPT_01821, SWS_CRYPT_24115
   *  -  [TS5]
      -  Call Verify with C12) and signature value from C13 on verifier from TS3
      -  No errors, TRUE returned
      -  SWS_CRYPT_02419, SWS_CRYPT_24112
   *  -  [TS6]
      -  Call GetSignatureService on the Verifier from TS3
      -  Valid unique ptr to the SignatureService associated to this context returned
      -  SWS_CRYPT_24102, SWS_CRYPT_29001

