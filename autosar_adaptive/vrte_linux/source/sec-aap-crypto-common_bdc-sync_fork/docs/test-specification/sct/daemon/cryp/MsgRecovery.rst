MsgRecovery
===========

.. test_spec:: SctDaemonCrypMsgRecovery
    :id: TS_SCT_DAEMON_CRYPT_MSG_RECOVERY
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the MsgRecovery interfaces.

| C1) public key

.. code-block::

     30820122300d06092a864886f70d01010105000382010f003082010a0282010100afc9331970a30c88e4d53af8d409
     3b005ed73c531731d5d007860f5af7fd0d81d681629e60775f0d4133e950da112b7d4ae6256e2dffcefba817ea647e
     51d70da210769e5606d80245348f0970eed67fac27b903452e056044d074d03514d5d85beb598348bcf01b65c21ca1
     319b273c29af93d8c146f0786d5ca363c34a14ab0303fb74bd84e3c9b560e8f7d57e58406347f9662b674a234e22ca
     fb3ba465ce240b00b180acfd9a18f0f3af408bff9a6c8cf5a5858c18731ece612efbb73ec3c8da916d7f68d16c85de
     f455b015f3c75da9679ef74b280e6d96b313875dec4119e4975f40e266c63b7a67937b5113288582b251e63e27df4d
     5ab7598e3034970203010001

| C2) Encoded signature

.. code-block::

    7026823aea6442453de3f7f8ee79939097097b5b77b676a9a07eed987ea74bb3e9e1872ca83d496b7ef21b93a8
    6d174bc941cb67a310704478c3c62ce71fb9a52f2ac00260a267eb30275e346cae436b2907f2b547d21431eaf5
    05e83c7241c4b21f157753be9a2e1b481fa477bff5b0987541af231a2a879822d63d5afcc0bc6c201160887759
    8795bfdcbcb16016c972e9dc657f75af5ebd87f38ede29ba95a9072b829d770f04a24b6f5e6b16446b0f693027
    fa948816db1b1847d10f3a1929d0bb5574b68570c75a42ef40a3a742f5f28bd5de7faa3af11f1a4a2148a2f4ff
    9c49ee4d6330095c943ab602586a628522c4fe5954dbd202270db7908458e4


| C3) Expected decoded message

.. code-block::

    7bac2b252db447af09b67a55a4e955840ae1d6731075d9eb2a9375783ed553ff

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

**<SCT2_DecodeAndVerify>**

| **<Objective>**
| Verify a message recovery process from a signature.

| **<Summary>**
| Set a known key, pass a signature as input, decode the message from the provided signature and verify if the output buffer was changed according to the expected message.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Call handleClientRequest() with ReqID::MsgRecoverySetPublicKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS2]
      -  Copy to the input buffer(Hint -> inOut_1) the signature from C2 and set the size according to C2 -> Hint inOutSz_1 = C2.size()
      -
   *  -  [TS3]
      -  Set first 32 bytes of the output buffer to 0 (hint shm.buffType.inOut_2) -> 32 is the size of C3
      -
   *  -  [TS4]
      -  Set the outputbuffer size according to C3 -> shm.buffType.inOutSz_2 = C3.size()
      -
   *  -  [TS5]
      -  Call handleClientRequest() with ReqID::MsgRecoveryPublic
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS6]
      -  Verify if the message from the output buffer matches the message from C3
      -  Message from the output buffer must be equal with C3
