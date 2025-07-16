KeySlotContentProps
===================

.. test_spec:: KeySlotContentProps
   :status: accepted
   :id: TS_BT_KEYSLOTCONTENTPROPS
   :tests:
      SB_LIB_ARA_CRYPTO,
      SB_EXE_CRYPTO_DAEMON,
      SWS_CRYPT_30500,
      SWS_CRYPT_30501,
      SWS_CRYPT_30503,
      SWS_CRYPT_30505,
      SWS_CRYPT_30506,
      SWS_CRYPT_30508,
      SWS_CRYPT_30510,
      SWS_CRYPT_30511,
      SWS_CRYPT_30550,
      SWS_CRYPT_30551

Verification of KeySlotContentProps structure

| **<Pre-Conditions>**
|  1) Crypto binaries including dependencies present on target

| **<Configuration>**
|  C1) KeySlotContentProps
|        {
|           ObjectUid = {{1U, 2U}, 3U},
|           CryptoAlgId = kEd25519,
|           ObjectSize = 64U,
|           AllowedUsageFlags = kAllowSignature,
|           CryptoObjectType = kPrivateKey
|        }

**<QT-1 : KeySlotContentProps>**

| **<Objective>**
| Check the correct behavior of KeySlotContentProps

| **<Summary>**
| Construct and compare different instances of KeySlotContentProps to validate the correct behavior. Access the contents.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Construct a KeySlotContentProps object via the default constructor.
      -  KeySlotContentProps object is created
      -  SWS_CRYPT_30500, SWS_CRYPT_30510
   *  -  [TS2]
      -  Construct a KeySlotContentProps object via the default constructor. And set each element (**mAlgId, mObjectSize, mObjectType, mObjectUid, mContentAllowedUsage**) as per C1
      -  KeySlotContentProps object is created
      -  SWS_CRYPT_30503, SWS_CRYPT_30505, SWS_CRYPT_30508, SWS_CRYPT_30501, SWS_CRYPT_30506
   *  -  [TS3]
      -  Create two KeySlotContentProps objects as per C1. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return true. Non-equal comparison shall return false.
      -  SWS_CRYPT_30550, SWS_CRYPT_30551
   *  -  [TS4]
      -  Create two KeySlotContentProps objects as per C1. Change the **mAlgId** on one of the instances. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30550, SWS_CRYPT_30551
   *  -  [TS5]
      -  Create two KeySlotContentProps objects as per C1. Change the **mObjectSize** on one of the instances. Call the equal operator (==) to compare both objects.  Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30550, SWS_CRYPT_30551
   *  -  [TS6]
      -  Create two KeySlotContentProps objects as per C1. Change the **mObjectType** on one of the instances. Call the equal operator (==) to compare both objects.  Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30550, SWS_CRYPT_30551
   *  -  [TS7]
      -  Create two KeySlotContentProps objects as per C1. Change the **mObjectUid** on one of the instances. Call the equal operator (==) to compare both objects.  Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30550, SWS_CRYPT_30551
   *  -  [TS8]
      -  Create two KeySlotContentProps objects as per C1. Change the **mContentAllowedUsage** on one of the instances. Call the equal operator (==) to compare both objects.  Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30550, SWS_CRYPT_30551
   *  -  [TS9]
      -  Create a unique_ptr for a KeySlotContentProps object via the alias KeySlotContentProps::Uptr. Store the object in the Uptr.
      -  A KeySlotPrototypeProps object can be stored in a KeySlotContentProps::Uptr
      -  SWS_CRYPT_30511
