MessageAuthnCode
================

.. test_spec:: SctDaemonCrypMac
    :id: TS_SCT_DAEMON_CRYPT_MAC
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the MAC interfaces.

| **<Common test steps>**
|  CTS1) Add EXPECT_CALL for ksp.GetCryptoObjectData to return a valid key according to C1

| **<Configuration>**

| C1) Symmetric key

.. code-block::

   2b7e151628aed2a6abf7158809cf4f3c

| C2) IV

.. code-block::

   cafebabefacedbaddecaf888

| C3) Expected MAC

.. code-block::

   51f0bebf7e3b9d92fc49741779363cfe

| C4) Plain Text

.. code-block::

   6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e5130c81c46a35ce411e5fbc1191a0a52eff69f2445df4f9b17ad2b417be66c3710

| C5) Invalid Output Buffer Text

.. code-block::

   00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000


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

**<SCT2_MacGenerate_Gmac>**

| **<Objective>**
| Verify an Message Authentication Code.

| **<Summary>**
| Set a key, pass a block of data as input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set CryptoTransform::kMacGenerate into shm.offset and after that follow CTS1
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::GmacSetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Copy to the input buffer(Hint -> inOut_1) the IV from C2 and set the size according to C2 -> Hint inOutSz_1 = C2.size()
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::GmacSetIV
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Copy to the input buffer(Hint -> inOut_1) the PlainText from C4 and set the size according to C4 -> Hint inOutSz_1 = C4.size()
      -
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::GmacUpdate
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS7]
      -  Call handleClientRequest() with ReqID::GmacGetSignature
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS8]
      -  Set first bytes of the output buffer to 0 -> Copy C5 to the output buffer(Hint -> inOut_2) and set the size according to C5 -> Hint inOutSz_2 = C5.size()
      -
   *  -  [TS9]
      -  Call handleClientRequest() with ReqID::GmacDigest
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS9]
      -  Verify that the first 64(size of C5) bytes of the output buffer are different than 0
      -  Bytes are different than 0

**<SCT3_MacGenerate_Cmac>**

| **<Objective>**
| Verify an Message Authentication Code.

| **<Summary>**
| Set a key, pass a block of data as input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set CryptoTransform::kMacGenerate into shm.offset and after that follow CTS1
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::CmacSetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Copy to the input buffer(Hint -> inOut_1) the PlainText from C4 and set the size according to C4 -> Hint inOutSz_1 = C4.size()
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::CmacUpdate
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Call handleClientRequest() with ReqID::CmacFinish
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS6]
      -  Set first bytes of the output buffer to 0 -> Copy C5 to the output buffer(Hint -> inOut_2) and set the size according to C5 -> Hint inOutSz_2 = C5.size()
      -
   *  -  [TS7]
      -  Call handleClientRequest() with ReqID::GmacDigest
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS8]
      -  Verify that the first 64(size of C5) bytes of the output buffer are different than 0
      -  Bytes are different than 0
   *  -  [TS9]
      -  Copy to the input buffer(Hint -> inOut_1) the expected MAC from C3 and set the size according to C3 -> Hint inOutSz_1 = C3.size()
      -
   *  -  [TS10]
      -  Call handleClientRequest() with ReqID::CmacCompare
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoErro
   *  -  [TS11]
      -  Verify if flag_1 from the shared memory is set to true
      -  mShmObj->flag_1 must be set to TRUE

**<SCT4_MacGenerate_Gmac_Seed>**

| **<Objective>**
| Verify an Message Authentication Code.

| **<Summary>**
| Set a key, pass a block of data as input and verify that the output buffer was changed.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set CryptoTransform::kMacGenerate into shm.offset and after that follow CTS1
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::GmacSetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Set KeyHandleId = 1
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::GmacSecretSeedSetIV
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS5]
      -  Copy to the input buffer(Hint -> inOut_1) the PlainText from C4 and set the size according to C4 -> Hint inOutSz_1 = C4.size()
      -
   *  -  [TS6]
      -  Call handleClientRequest() with ReqID::CmacUpdateMaterial
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS7]
      -  Call handleClientRequest() with ReqID::CmacFinishGetSignature
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS8]
      -  Set first bytes of the output buffer to 0 -> Copy C5 to the output buffer(Hint -> inOut_2) and set the size according to C5 -> Hint inOutSz_2 = C5.size()
      -
   *  -  [TS9]
      -  Call handleClientRequest() with ReqID::GmacDigest
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS9]
      -  Verify that the first 64(size of C5) bytes of the output buffer are different than 0
      -  Bytes are different than 0
