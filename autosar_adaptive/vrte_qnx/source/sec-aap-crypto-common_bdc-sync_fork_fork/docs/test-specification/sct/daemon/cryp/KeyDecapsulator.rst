KeyDecapsulator
===============

.. test_spec:: SctDaemonCrypKeyDecapsulator
    :id: TS_SCT_DAEMON_CRYPT_KEY_DECAPSULATOR
    :status: accepted
    :tests: SC_SVC_CRYP_WOLF

Test the KeyDecapsulator interfaces.

| **<Configuration>**

| C1) private Key

.. code-block::

   308204a40201000282010100afc9331970a30c88e4d53af8d4093b005ed73c531731d5d007860f5af7fd0d81d681629e60775f0d4133e950da112b7d4ae6256e2dffcefba817ea647e51d70da210769e5606d80245348f0970eed67fac27b903452e056044d074d03514d5d85beb598348bcf01b65c21ca1319b273c29af93d8c146f0786d5ca363c34a14ab0303fb74bd84e3c9b560e8f7d57e58406347f9662b674a234e22cafb3ba465ce240b00b180acfd9a18f0f3af408bff9a6c8cf5a5858c18731ece612efbb73ec3c8da916d7f68d16c85def455b015f3c75da9679ef74b280e6d96b313875dec4119e4975f40e266c63b7a67937b5113288582b251e63e27df4d5ab7598e303497020301000102820100035e297410859595183d4263946f973c97c7c57bb3a675f9d2be472dd5cb4559c7104dee307559054063bf6b64bbc1e1250a9c8dc5d7d6d159144c381fdea25488ef8a363f2d4996f7f20fd6b0779c8ed66f8797800c34789018f31d9546c3b6e10f280ead0ce1a1918b861ce54ace7c6dcb3a28b6f4d960fbadcd7b929f75eb7a4e1bd9b8bc49995e66b9466b2dd8e19704e870dda29f223d06d4a4860a4f5ce4891ae0f71abe995139d8149782144ba8b22fb4e743e664baa696d0ece3e6f6cb7d917b14a9bc69dedadb6ad2009227fc64bbb0be59b4e1eb02810968fc5a05968907a981284a4f22cb1f35a544c28509ffd0cde82c3ec06ea35f751890ffc102818100dc5350b748c8e4ccb2ab88fe8630354e1d3004e2d8093a96da17f26606a82f2aaa6e5482636c15138382b7715ff13f4728bcc05dff027f9c4f159db825a672e1dd3ef35c2ea1bfc4f3c911feb44e97b17cb299b417e59234e6da6fd56c03980da53ffa90f3a75dfcd8b94175579b173eb0785927f4925aac5ea9c3603928e74702818100cc3fae9b92a9bdbbaf6c1f8eb4f31bf744d9ad09242b95b19c07e55b003666eb19c928609f10eedfd717081ef871d9d2dbdcd93a08b2b047b6fc90054a5b5df7c40fb7615f743c0fc89428227fc6d68c6dbe6ed993220d28bce2183302c59ccc0327f4f06335ec70eb3970fdd3f307b2c230ada1240a760ac4cfd7bdf49c90310281803e3c0a80bb3e83e28e5585ccdf7a9e94020a9e56b54f660d566d8d3ae4867d4c3ff80a470a6e6d45a5d036a0ffc8d566f44adccbb04cb45f22b7a8656bbd2896443893e56606aa74a7a8143d2e1145280d6125a989567f8611ef81c7774b4c980e2594517d81b93ac2bd119063be9b4249f6b4b8648d32af9dcdb63267f2f5e102818100a44b717bc8fceb170723f53a88c9a9ac3c60d0b4b2b8b0801edfa7198d51357655d69eb9221aafdbb49bdd377467b86cc9d89b8ff8212c75737733ae5dc2a312c34e5517697e093635052047a7fadce836fae115f92981e64c119e9fa1d22daf59b6916bb09256affa36c9721444c0e3851b3cff8b0b332ab467efc5e7f6ec7102818100b6eb827a8640a03c44c4ee29db05770529fa237912b01ea9979b17ecba60fefdb8a94839841959080f6ea48dbd8776522a1bbe79647bbfd0ee2f8966aa30a23d354ce0f302c39baa0d3e01b3bea715053bfe6850a43d2281c54da67228e4dd53775c8b4ff0aef01c29564bb2252a4cd85b3800f4d2c4febd60781dca820b5b06

| C2) encapsulated data

.. code-block::

   2de5373c640844d15efb112df329312118f1f9ed971e2c8b3f9aecb6fbbb7d0b26992a2b7ef0b3f4fcd506cd1fe721f021f88ae36380d5071c19c6da71dd75e8de40f3a40d52c19950ed1b605b84d557daad804f833b508139fbc91f9d797ab782ba1eb7fc472d88ac33f7016f85a46b0f223aeb10395192b09180bff7d45e890b6c145f490e0fa5cf8191e84305f930691e25e1075fdca4b42656cec5a784dd6893460c15e8ba4560c177c69d97c34c9d0c8e3892fa8418388c04afea5b4a3e1ed13b79e569dbd5c9032b10439d1c681bf204c8aba27b7285da1510138dc934fa7dce6a98de870a354eda65ed14fa00f9ee6bb6e6b29d886444abcba52261f0f93e9eb75d4f1370aac5ae46e5097b8d273f70b052f7dc95

| C3) salt

.. code-block::

   81ff4d9275c517f1ce270c7485720e7d2185e2d5352c3923f01dbfc914cba9a3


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

**<SCT2_SetKeyAndDecapsulateKey>**

| **<Objective>**
| Verify if key decapsulation request is handled properly.

| **<Summary>**
| Set a key, pass encapsulated data as input, set parameters then pass KeyDecapsulateKey request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set KeyHandleId with a magic number-> Hint : KeyHandleId = 1
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeyDecapsulateSetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Copy the data from C2) to input buffer
      -
   *  -  [TS4]
      -  Set Id_1 with a magic number ( Hint : Id_1 = 1 ), Id_2 with KEYWRAP_AES_128, Id_4 with kAes128
      -
   *  -  [TS5]
      -  Using kdfId, make the necessary sets: SetSalt(C3), SetAlgId(PBKDF2_SHA_256), SetIterations(1100), SetKeySize(16)
      -
   *  -  [TS6]
      -  Declare an unordered_map and an kspCounter (initialize it) and use them in the  EXPECT_CALL for InsertCryptoObject to store crypto object data
      -
   *  -  [TS7]
      -  Make an EXPECT_CALL for ksp.GetCryptoObjectData to return a valid key
      -
   *  -  [TS8]
      -  Call handleClientRequest() with ReqID::KeyDecapsulateKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError

 **<SCT3_SetKeyAndDecapsulateSeed>**

| **<Objective>**
| Verify if seed decapsulation request is handled properly.

| **<Summary>**
| Set a key, pass encapsulated data as input, set parameters then pass KeyDecapsulateSeed request to handleClientRequest().

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Set KeyHandleId with a magic number-> Hint : KeyHandleId = 1
      -
   *  -  [TS2]
      -  Call handleClientRequest() with ReqID::KeyDecapsulateSetKey
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
   *  -  [TS3]
      -  Copy the data from C2) to input buffer
      -
   *  -  [TS4]
      -  Declare an unordered_map and use it in the EXPECT_CALL for ksp.GetCryptoObjectData to return a valid key
      -
   *  -  [TS5]
      -  Call handleClientRequest() with ReqID::KeyDecapsulateSeed
      -  Return code == IPCReturnCode::NO_ERROR and shm.ErrorCode == CryptoErrc::kNoError
