KeySlotPrototypeProps
===================

.. test_spec:: KeySlotPrototypeProps
   :status: accepted
   :id: TS_BT_KEYSLOTPROTOTYPEPROPS
   :tests: 
      SB_LIB_ARA_CRYPTO,
      SB_EXE_CRYPTO_DAEMON,
      SWS_CRYPT_30300,
      SWS_CRYPT_30301,
      SWS_CRYPT_30302,
      SWS_CRYPT_30305,
      SWS_CRYPT_30306,
      SWS_CRYPT_30307,
      SWS_CRYPT_30308,
      SWS_CRYPT_30309,
      SWS_CRYPT_30310,
      SWS_CRYPT_30311,
      SWS_CRYPT_30312,
      SWS_CRYPT_30313,
      SWS_CRYPT_30350,
      SWS_CRYPT_30351

Verification of KeySlotPrototypeProps structure

| **<Pre-Conditions>**
|  1) Crypto binaries including dependencies present on target

| **<Configuration>**
|  C1) KeySlotPrototypeProps 
|        {
|           KeySlotType = kApplication,
|           CryptoAlgId = kAlgIdAny,
|           Capacity = 100U,
|           CryptoObjectType = kPrivateKey,
|           AllocateSpareSlot = false,
|           AllowContentTypeChange = false,
|           MaxUpdateAllowed = 100,
|           ExportAllowed = false,
|           AllowedUsageFlags = kAllowSignature
|        }

**<QT-1 : KeySlotPrototypeProps>**

| **<Objective>**
| Check the correct behavior of KeySlotPrototypeProps

| **<Summary>**
| Construct and compare different instances of KeySlotPrototypeProps to validate the correct behavior. Access the contents.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Construct a KeySlotPrototypeProps object via the default constructor.
      -  KeySlotPrototypeProps object is created
      -  SWS_CRYPT_30300, SWS_CRYPT_30301
   *  -  [TS2]
      -  Construct a KeySlotPrototypeProps object via the default constructor. And set each element (**mAlgId, mAllocateSpareSlot, mAllowContentTypeChange, mContentAllowedUsage, mExportAllowed, mMaxUpdateAllowed, mSlotType, mSlotCapacity, mObjectType**) as per C1
      -  KeySlotPrototypeProps object is created
      -  SWS_CRYPT_30306, SWS_CRYPT_30309, SWS_CRYPT_30310, SWS_CRYPT_30313, SWS_CRYPT_30312, SWS_CRYPT_30311, SWS_CRYPT_30305, SWS_CRYPT_30307, SWS_CRYPT_30308
   *  -  [TS3]
      -  Create two KeySlotPrototypeProps objects as per C1. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return true. Non-equal comparison shall return false.
      -  SWS_CRYPT_30350, SWS_CRYPT_30351
   *  -  [TS4]
      -  Create two KeySlotPrototypeProps objects as per C1. Change the **mAlgId** on one of the instances. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30350, SWS_CRYPT_30351
   *  -  [TS5]
      -  Create two KeySlotPrototypeProps objects as per C1. Change the **mAllocateSpareSlot** on one of the instances. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30350, SWS_CRYPT_30351
   *  -  [TS6]
      -  Create two KeySlotPrototypeProps objects as per C1. Change the **mAllowContentTypeChange** on one of the instances. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30350, SWS_CRYPT_30351
   *  -  [TS7]
      -  Create two KeySlotPrototypeProps objects as per C1. Change the **mContentAllowedUsage** on one of the instances. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30350, SWS_CRYPT_30351
   *  -  [TS8]
      -  Create two KeySlotPrototypeProps objects as per C1. Change the **mExportAllowed** on one of the instances. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30350, SWS_CRYPT_30351
   *  -  [TS9]
      -  Create two KeySlotPrototypeProps objects as per C1. Change the **mMaxUpdateAllowed** on one of the instances. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30350, SWS_CRYPT_30351      
   *  -  [TS10]
      -  Create two KeySlotPrototypeProps objects as per C1. Change the **mSlotType** on one of the instances. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30350, SWS_CRYPT_30351 
   *  -  [TS11]
      -  Create two KeySlotPrototypeProps objects as per C1. Change the **mSlotCapacity** on one of the instances. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30350, SWS_CRYPT_30351 
   *  -  [TS12]
      -  Create two KeySlotPrototypeProps objects as per C1. Change the **mObjectType** on one of the instances. Call the equal operator (==) to compare both objects. Call the non-equal operator (!=) to compare both objects.
      -  Equal comparison shall return false. Non-equal comparison shall return true.
      -  SWS_CRYPT_30350, SWS_CRYPT_30351 
   *  -  [TS13]
      -  Create a unique_ptr for a KeySlotPrototypeProps object via the alias KeySlotPrototypeProps::Uptr. Store a object in the Uptr.
      -  A KeySlotPrototypeProps object can be stored in a KeySlotPrototypeProps::Uptr
      -  SWS_CRYPT_30302
