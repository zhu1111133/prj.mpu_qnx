KeyAgreement
===========

.. test_spec:: SctDaemonCrypKeyAgree
    :id: TS_SCT_DAEMON_CRYPT_KEY_AGREE
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the KeyAgreement interfaces.

| **<Common test steps>**
|  CTS1) Add EXPECT_CALL for ksp.GetCryptoObjectData to return a valid key

| **<Configuration>**

| C1) Public Key

.. code-block::

   de9edb7d7b7dc1b4d35b61c2fcf439393f8343c85b78674fafec7e143f883bff

| C2) Private Key

.. code-block::

   11036d0a7318a57d3c16c17251b23335df4c2f87abc0992ab777fba51db92d3d

| C3) Salt

.. code-block::

   73616c7453414c5473616c7453414c5473616c7453414c5473616c7453414c5473616c74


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
      -  Call handleClientRequest() with ReqID::GmacSetKey
      -  Return code == IPCReturnCode::DAEMON_UNKNOWN_REQ

**<SCT2_AgreeKey>**

| **<Objective>**
| Verify a KeyAgreement.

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
      -  Set CryptoTransform::kEncrypt into shm.offset and after that follow CTS1
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::SetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Set context algId = ECDH_256
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::AgreeKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

 **<SCT3_AgreeSeed>**

| **<Objective>**
| Verify a KeyAgreement.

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
      -  Set CryptoTransform::kEncrypt into shm.offset and after that follow CTS1
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::SetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Set context`s algId = ECDH_256
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::AgreeSeed
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

**<SCT4_AgreeKeyWithKdf>**

| **<Objective>**
| Verify a KeyAgreement.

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
      -  Set CryptoTransform::kEncrypt into shm.offset and after that follow CTS1
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::SetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Set context`s algId = ECDH_256, targetAlgId = kAes128, kdfAlgId = PBKDF2_SHA_1, kdfId = 1 and salt = C3
      -
   *  -  [TS4]
      -  Call handleClientRequest() with ReqID::AgreeKeyWithKdf
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
