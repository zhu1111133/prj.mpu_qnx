Verifier
========

.. test_spec:: SctDaemonCrypVerifier
    :id: TS_SCT_DAEMON_CRYPT_VERIFIER_PUBLIC
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the VerifierPublicCtx interfaces.

| **<Common test steps>**

|  CTS1) Add EXPECT_CALL for ksp.GetCryptoObjectData to return a valid key

|  CTS2) Add EXPECT_CALL for ksp.GetCryptoObjectContentProps to return a valid CryptoMaterialContentPropertiesType (Hint : contentProps.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER)

| **<Configuration>**

| C1) Public Key for Verify

.. code-block::

   3082010a0282010100a911245a2cfb33d8ee375df9439f74e669c03a8d9acad25bd27acf3cd8bea7eb9dbe4701
   55c7c72782c94861f7b573cd325639fb070e9ba6e621991aefa45106182e4d264be7068035595d7549052989b3
   e7fd04cabc94012c1278a0ef8672b1a51dd1a9e276816ba497dea24b4febe3dd8e977707bcd230ca6fb6f8a8bf
   f9e6ba24fbadcd93f00126b19b396a38e6ef86d18fef945b9154c1963fb488c7025953511f86d05638bfe05649
   3730bc6778446e59cd3c5c3acf07a0a3a64943793652f10e3292aa7a6d25a03181cc6f6ba0658d909e59ce2a02
   bacc9766fd8c4fbd4ed9c23a866844b8a794d49e505f9f944870a71aadbe5338039825c2dff81af3020301000

| C2) Message

.. code-block::

   6918d6328ca0a8b64bbe81d91cdea519911b59fc2dbd53af76006fec4b18a320787135ce883b2b2edb26041bf86aa5
   2c230b9620335b6e7f9ec08c7ed6b70823d819e9ab019e9929249f966fdb2069311a0ddc680ac468f514d4ed873b04
   a6beb0985b91a0cfd8ed51b09f9e6d06da739eaa939d5a00275901c4f8cf25076339

| C3) Expected Signature

.. code-block::

   794d0a45bc9fc6febb586e319dfa6924c888594802b9deb9668963fdb309bf02817960a7457106fc474f91601436e8
   954cbb6815350b2c51b53c968d2c48cc1799550d5d03b41f6e5a8c3c264d2e2fe0b5b8ff53fdcb9dd111c985cb488d
   7086e6548b4077ec00721c9cb500fe07a031c2030e8ad1dd0112c34ffd9091d77a187aac8661b298eee39eb615f971
   5c4c48a6762ede55a466ec7f3cdb6a937cfc80188a85d8f8d3a2a80b199ce5e6375af8f02f06d706a34d9cf3831890
   3965db54aaa7d3fa7a7ee58034cd58c8435739c8906366e2ddba293f2fb2c15f07fa4951014471e7f677d3bdacffc4
   c68a906e08d68b39f9010746cbacd22980cee73e8d

| C4) Expected Signature for VerifyPreHashed

.. code-block::

   bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f603d81e
   376dac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad9e
   624cbb24f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf
   0d0fd1cddb4a3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d25668460038
   1770b77629d1a7e8f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72
   ee019a4f99a816d142c155fe91c93c38f928fb1558e3743d545ec3cf8ff4b8

| C5) Hash

.. code-block::

   863924e3e7a695f450cd3b9dd8c0382b1200a21d9d31a0d1a298ed2a36030b87

| C6) Public Key for VerifyPreHashed

.. code-block::

   3082010a0282010100e0b14b99cd61cd3db9c2076668841324fa3174f33ce66ffd514394d34178d29a49493276
   b6777233e7d46a3e68bc7ca7e899e901d54f6dee0749c3e48ddf68685867ee2ae66df88eb563f6db137a9f6b17
   5a112e0eda8368e88e45efe1ce14bc6016d52639627066af1872c72f60b9161c1d237eeb34b0f841b3f0896f9f
   e0e16b0f74352d101292cc464a7e7861bbeb86f6df6151cb265417c66c565ed8974bd8fc984d5ddfd4eb91a3d5
   234ce1b5467f3ade375f802ec07293f1236efa3068bc91b158551c875c5dc0a9d6fa321bf9421f08deac910e35
   c1c28549ee8eed8330cf70595ff70b94b49907e27698a9d911f7ac0706afcb1a4a39feb38b0a8049020301000

**<SCT1_UnsupportedRequest>**

| **<Objective>**
| Verify if unsupported request is handled properly.

| **<Summary>**
| Pass a unsupported request.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::AesCtrSetIV
      -  Return code == IPCReturnCode::DAEMON_UNKNOWN_REQ

**<SCT2_Verify>**

| **<Objective>**
| Signature verification against an expected message.

| **<Summary>**
| Set a key, pass a signature and a message as input and verify if the received result is valid.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Follow CTS2 -> add an EXPECT_CALL that returns a valid ContentPropertiesType
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::SetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS3]
      -  Copy to the input buffer(Hint -> inOut_1) the message from C2 and set the size according to C2 -> Hint inOutSz_1 = C2.size()
      -
   *  -  [TS4]
      -  Copy to the input buffer(Hint -> inOut_2) the signature from C3 and set the size according to C3 -> Hint inOutSz_2 = C3.size()
      -
   *  -  [TS5]
      -  Set flag_1 from CryptoDataType -> shm.flag_1 = false
      -
   *  -  [TS6]
      -  Follow CTS1 -> add an EXPECT_CALL that returns valid key according to C1
      -
   *  -  [TS7]
      -  Call handleClientRequest() with ReqID::Verify
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS8]
      -  Check if shm.flag_1 = true
      -  shm.flag_1 must be set to true

**<SCT3_VerifyPreHashedWithHashCtxAndSigObj>**

| **<Objective>**
| Signature verification with HashCtx and SignatureObject.

| **<Summary>**
| Set a key, pass a signature object and a HashCtx as input and verify if the received result is valid.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Follow CTS2 -> add an EXPECT_CALL that returns a valid ContentPropertiesType
      -
   *  -  [TS2]
      -  Set KeyHandleId from CryptoDataType -> shm.KeyHandleId = 9
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::SetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS4]
      -  Set HashId -> Id_1 from CryptoDataType -> shm.Id_1 = 1
      -
   *  -  [TS5]
      -  Add into datastore new HasFunc instance with Id = 1
      -
   *  -  [TS6]
      -  Set the digest to the HashFunc from TS5 according to C5 -> HasFunc.SetDigest(C5)
      -
   *  -  [TS7]
      -  Set KeyHandleId from CryptoDataType -> shm.KeyHandleId = 3
      -
   *  -  [TS8]
      -  Add an EXPECT_CALL for ksp.GetCryptoObjectData to return a valid data -> hint if resourceId == 3 return C4, if resourceId == 9 return C6
      -
   *  -  [TS9]
      -  Set flag_1 from CryptoDataType -> shm.flag_1 = false
      -
   *  -  [TS10]
      -  Call handleClientRequest() with ReqID::VerifyPreHashedWithHashCtxAndSigObj
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS11]
      -  Check if shm.flag_1 = true
      -  shm.flag_1 must be set to true

**<SCT4_VerifyPreHashedWithHashValAndSigObj>**

| **<Objective>**
| Signature verification with hash value and Signature object.

| **<Summary>**
| Set a key, pass a signature object and a hash value as input and verify if the received result is valid.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Follow CTS2 -> add an EXPECT_CALL that returns a valid ContentPropertiesType
      -
   *  -  [TS2]
      -  Set KeyHandleId from CryptoDataType = 1 -> shm.KeyHandleId = 9
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::SetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS4]
      -  Copy to the input buffer(Hint -> inOut_1) the hash from C5 and set the size according to C5 -> Hint inOutSz_1 = C5.size()
      -
   *  -  [TS5]
      -  Set HashId = SHA_256 -> algId from CryptoDataType -> shm.algId = SHA_256
      -
   *  -  [TS6]
      -  Set KeyHandleId from CryptoDataType -> shm.KeyHandleId = 3
      -
   *  -  [TS7]
      -  Add an EXPECT_CALL for ksp.GetCryptoObjectData to return a valid data -> hint if resourceId == 3 return C4, if resourceId == 9 return C6
      -
   *  -  [TS8]
      -  Set flag_1 from CryptoDataType -> shm.flag_1 = false
      -
   *  -  [TS9]
      -  Call handleClientRequest() with ReqID::VerifyPreHashedWithHashValAndSigObj
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS10]
      -  Check if shm.flag_1 = true
      -  shm.flag_1 must be set to true

**<SCT5_VerifyPreHashedWithHashCtxAndSigVal>**

| **<Objective>**
| Signature verification with HashCtx and Signature value.

| **<Summary>**
| Set a key, pass a signature value and a HashCtx as input and verify if the received result is valid.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Follow CTS2 -> add an EXPECT_CALL that returns a valid ContentPropertiesType
      -
   *  -  [TS2]
      -  Set KeyHandleId from CryptoDataType = 1 -> shm.KeyHandleId = 9
      -
   *  -  [TS3]
      -  Call handleClientRequest() with ReqID::SetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS4]
      -  Set HashId -> Id_1 from CryptoDataType -> shm.Id_1 = 1
      -
   *  -  [TS5]
      -  Add into datastore new HasFunc instance with Id = 1
      -
   *  -  [TS6]
      -  Set the digest to the HashFunc from TS5 according to C5 -> HasFunc.SetDigest(C5)
      -
   *  -  [TS7]
      -  Copy to the input buffer(Hint -> inOut_1) the signature from C4 and set the size according to C4 -> Hint inOutSz_1 = C4.size()
      -
   *  -  [TS8]
      -  Follow CTS1 -> add an EXPECT_CALL that returns valid key according to C6
      -
   *  -  [TS9]
      -  Set flag_1 from CryptoDataType -> shm.flag_1 = false
      -
   *  -  [TS10]
      -  Call handleClientRequest() with ReqID::VerifyPreHashedWithHashCtxAndSigVal
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == kNoError
   *  -  [TS11]
      -  Check if shm.flag_1 = true
      -  shm.flag_1 must be set to true
