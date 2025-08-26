#include "AlgId.hpp"
#include "ara/crypto/common/entry_point.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{
namespace keys
{
class KeySlotPrototypeProps : public ::testing::Test
{
public:
    void SetUp()
    {
        // <Pre-Conditions>
        // 1) Crypto binaries including dependencies present on target
    }
};

TEST_F(KeySlotPrototypeProps, QT_1_KeySlotPrototypeProps)
{
    // [TS1]
    // Construct a KeySlotPrototypeProps object via the default constructor
    {
        // KeySlotPrototypeProps object is created
        ASSERT_NO_THROW({
            ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps;
            static_cast<void>(keySlotPrototypeProps);
        });
    }

    // [TS2]
    // Construct a KeySlotPrototypeProps object via the default constructor. And set each element
    // (mAlgId, mObjectSize, mObjectType, mObjectUid, mContentAllowedUsage) as per C1
    {
        // KeySlotPrototypeProps object is created
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }

        ASSERT_NO_THROW((keySlotPrototypeProps.mSlotType = ara::crypto::KeySlotType::kApplication));
        ASSERT_NO_THROW((keySlotPrototypeProps.mAlgId = kAlgIdAny));
        ASSERT_NO_THROW((keySlotPrototypeProps.mSlotCapacity = 100U));
        ASSERT_NO_THROW(
            (keySlotPrototypeProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey));
        ASSERT_NO_THROW((keySlotPrototypeProps.mAllocateSpareSlot = false));
        ASSERT_NO_THROW((keySlotPrototypeProps.mAllowContentTypeChange = false));
        ASSERT_NO_THROW((keySlotPrototypeProps.mMaxUpdateAllowed = 100));
        ASSERT_NO_THROW((keySlotPrototypeProps.mExportAllowed = false));
        ASSERT_NO_THROW(
            (keySlotPrototypeProps.mContentAllowedUsage = ara::crypto::kAllowSignature));
    }

    // [TS3]
    // Construct a KeySlotPrototypeProps object via the default constructor. And set each element
    // (mAlgId, mObjectSize, mObjectType, mObjectUid, mPrototypeAllowedUsage) as per C1
    {
        // KeySlotPrototypeProps object is created
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps2;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }
        keySlotPrototypeProps1.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps1.mAlgId = kAlgIdAny;
        keySlotPrototypeProps1.mSlotCapacity = 100U;
        keySlotPrototypeProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps1.mAllocateSpareSlot = false;
        keySlotPrototypeProps1.mAllowContentTypeChange = false;
        keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps1.mExportAllowed = false;
        keySlotPrototypeProps1.mContentAllowedUsage = ara::crypto::kAllowSignature;

        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps2.mAlgId = kAlgIdAny;
        keySlotPrototypeProps2.mSlotCapacity = 100U;
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps2.mAllocateSpareSlot = false;
        keySlotPrototypeProps2.mAllowContentTypeChange = false;
        keySlotPrototypeProps2.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps2.mExportAllowed = false;
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowSignature;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return true
        ASSERT_TRUE(keySlotPrototypeProps1 == keySlotPrototypeProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return false.
        ASSERT_FALSE(keySlotPrototypeProps1 != keySlotPrototypeProps2);
    }
    // [TS4]
    // Create two KeySlotPrototypeProps objects as per C1.
    {
        // KeySlotPrototypeProps object is created
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps2;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }
        keySlotPrototypeProps1.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps1.mAlgId = kAlgIdAny;
        keySlotPrototypeProps1.mSlotCapacity = 100U;
        keySlotPrototypeProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps1.mAllocateSpareSlot = false;
        keySlotPrototypeProps1.mAllowContentTypeChange = false;
        keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps1.mExportAllowed = false;
        keySlotPrototypeProps1.mContentAllowedUsage = ara::crypto::kAllowSignature;

        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps2.mAlgId = kAlgIdAny;
        keySlotPrototypeProps2.mSlotCapacity = 100U;
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps2.mAllocateSpareSlot = false;
        keySlotPrototypeProps2.mAllowContentTypeChange = false;
        keySlotPrototypeProps2.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps2.mExportAllowed = false;
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowSignature;

        // Change the mAlgId on one of the instances
        keySlotPrototypeProps2.mAlgId = KeyAlgId::kRsa2048;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotPrototypeProps1 == keySlotPrototypeProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotPrototypeProps1 != keySlotPrototypeProps2);
    }

    // [TS5]
    // Create two KeySlotPrototypeProps objects as per C1.
    {
        // KeySlotPrototypeProps object is created
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps2;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }
        keySlotPrototypeProps1.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps1.mAlgId = kAlgIdAny;
        keySlotPrototypeProps1.mSlotCapacity = 100U;
        keySlotPrototypeProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps1.mAllocateSpareSlot = false;
        keySlotPrototypeProps1.mAllowContentTypeChange = false;
        keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps1.mExportAllowed = false;
        keySlotPrototypeProps1.mContentAllowedUsage = ara::crypto::kAllowSignature;

        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps2.mAlgId = kAlgIdAny;
        keySlotPrototypeProps2.mSlotCapacity = 100U;
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps2.mAllocateSpareSlot = false;
        keySlotPrototypeProps2.mAllowContentTypeChange = false;
        keySlotPrototypeProps2.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps2.mExportAllowed = false;
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowSignature;

        // Change the mAllocateSpareSlot on one of the instances
        keySlotPrototypeProps2.mAllocateSpareSlot = true;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotPrototypeProps1 == keySlotPrototypeProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotPrototypeProps1 != keySlotPrototypeProps2);
    }

    // [TS6]
    // Create two KeySlotPrototypeProps objects as per C1.
    {
        // KeySlotPrototypeProps object is created
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps2;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }
        keySlotPrototypeProps1.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps1.mAlgId = kAlgIdAny;
        keySlotPrototypeProps1.mSlotCapacity = 100U;
        keySlotPrototypeProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps1.mAllocateSpareSlot = false;
        keySlotPrototypeProps1.mAllowContentTypeChange = false;
        keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps1.mExportAllowed = false;
        keySlotPrototypeProps1.mContentAllowedUsage = ara::crypto::kAllowSignature;

        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps2.mAlgId = kAlgIdAny;
        keySlotPrototypeProps2.mSlotCapacity = 100U;
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps2.mAllocateSpareSlot = false;
        keySlotPrototypeProps2.mAllowContentTypeChange = false;
        keySlotPrototypeProps2.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps2.mExportAllowed = false;
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowSignature;

        // Change the mAllowContentTypeChange on one of the instances
        keySlotPrototypeProps2.mAllowContentTypeChange = true;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotPrototypeProps1 == keySlotPrototypeProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotPrototypeProps1 != keySlotPrototypeProps2);
    }

    // [TS7]
    // Create two KeySlotPrototypeProps objects as per C1.
    {
        // KeySlotPrototypeProps object is created
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps2;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }
        keySlotPrototypeProps1.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps1.mAlgId = kAlgIdAny;
        keySlotPrototypeProps1.mSlotCapacity = 100U;
        keySlotPrototypeProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps1.mAllocateSpareSlot = false;
        keySlotPrototypeProps1.mAllowContentTypeChange = false;
        keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps1.mExportAllowed = false;
        keySlotPrototypeProps1.mContentAllowedUsage = ara::crypto::kAllowSignature;

        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps2.mAlgId = kAlgIdAny;
        keySlotPrototypeProps2.mSlotCapacity = 100U;
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps2.mAllocateSpareSlot = false;
        keySlotPrototypeProps2.mAllowContentTypeChange = false;
        keySlotPrototypeProps2.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps2.mExportAllowed = false;
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowSignature;

        // Change the mContentAllowedUsage on one of the instances
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowVerification;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotPrototypeProps1 == keySlotPrototypeProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotPrototypeProps1 != keySlotPrototypeProps2);
    }

    // [TS8]
    // Create two KeySlotPrototypeProps objects as per C1.
    {
        // KeySlotPrototypeProps object is created
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps2;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }
        keySlotPrototypeProps1.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps1.mAlgId = kAlgIdAny;
        keySlotPrototypeProps1.mSlotCapacity = 100U;
        keySlotPrototypeProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps1.mAllocateSpareSlot = false;
        keySlotPrototypeProps1.mAllowContentTypeChange = false;
        keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps1.mExportAllowed = false;
        keySlotPrototypeProps1.mContentAllowedUsage = ara::crypto::kAllowSignature;

        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps2.mAlgId = kAlgIdAny;
        keySlotPrototypeProps2.mSlotCapacity = 100U;
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps2.mAllocateSpareSlot = false;
        keySlotPrototypeProps2.mAllowContentTypeChange = false;
        keySlotPrototypeProps2.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps2.mExportAllowed = false;
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowSignature;

        // Change the mExportAllowed on one of the instances
        keySlotPrototypeProps2.mExportAllowed = true;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotPrototypeProps1 == keySlotPrototypeProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotPrototypeProps1 != keySlotPrototypeProps2);
    }

    // [TS9]
    // Create two KeySlotPrototypeProps objects as per C1.
    {
        // KeySlotPrototypeProps object is created
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps2;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }
        keySlotPrototypeProps1.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps1.mAlgId = kAlgIdAny;
        keySlotPrototypeProps1.mSlotCapacity = 100U;
        keySlotPrototypeProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps1.mAllocateSpareSlot = false;
        keySlotPrototypeProps1.mAllowContentTypeChange = false;
        keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps1.mExportAllowed = false;
        keySlotPrototypeProps1.mContentAllowedUsage = ara::crypto::kAllowSignature;

        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps2.mAlgId = kAlgIdAny;
        keySlotPrototypeProps2.mSlotCapacity = 100U;
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps2.mAllocateSpareSlot = false;
        keySlotPrototypeProps2.mAllowContentTypeChange = false;
        keySlotPrototypeProps2.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps2.mExportAllowed = false;
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowSignature;

        // Change the mMaxUpdateAllowed on one of the instances
        keySlotPrototypeProps2.mMaxUpdateAllowed = 99;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotPrototypeProps1 == keySlotPrototypeProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotPrototypeProps1 != keySlotPrototypeProps2);
    }

    // [TS10]
    // Create two KeySlotPrototypeProps objects as per C1.
    {
        // KeySlotPrototypeProps object is created
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps2;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }
        keySlotPrototypeProps1.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps1.mAlgId = kAlgIdAny;
        keySlotPrototypeProps1.mSlotCapacity = 100U;
        keySlotPrototypeProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps1.mAllocateSpareSlot = false;
        keySlotPrototypeProps1.mAllowContentTypeChange = false;
        keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps1.mExportAllowed = false;
        keySlotPrototypeProps1.mContentAllowedUsage = ara::crypto::kAllowSignature;

        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps2.mAlgId = kAlgIdAny;
        keySlotPrototypeProps2.mSlotCapacity = 100U;
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps2.mAllocateSpareSlot = false;
        keySlotPrototypeProps2.mAllowContentTypeChange = false;
        keySlotPrototypeProps2.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps2.mExportAllowed = false;
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowSignature;

        // Change the mSlotType on one of the instances
        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kMachine;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotPrototypeProps1 == keySlotPrototypeProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotPrototypeProps1 != keySlotPrototypeProps2);
    }

    // [TS11]
    // Create two KeySlotPrototypeProps objects as per C1.
    {
        // KeySlotPrototypeProps object is created
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps2;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }
        keySlotPrototypeProps1.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps1.mAlgId = kAlgIdAny;
        keySlotPrototypeProps1.mSlotCapacity = 100U;
        keySlotPrototypeProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps1.mAllocateSpareSlot = false;
        keySlotPrototypeProps1.mAllowContentTypeChange = false;
        keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps1.mExportAllowed = false;
        keySlotPrototypeProps1.mContentAllowedUsage = ara::crypto::kAllowSignature;

        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps2.mAlgId = kAlgIdAny;
        keySlotPrototypeProps2.mSlotCapacity = 100U;
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps2.mAllocateSpareSlot = false;
        keySlotPrototypeProps2.mAllowContentTypeChange = false;
        keySlotPrototypeProps2.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps2.mExportAllowed = false;
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowSignature;

        // Change the mSlotCapacity on one of the instances
        keySlotPrototypeProps2.mSlotCapacity = 99U;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotPrototypeProps1 == keySlotPrototypeProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotPrototypeProps1 != keySlotPrototypeProps2);
    }

    // [TS12]
    // Create two KeySlotPrototypeProps objects as per C1.
    {
        // KeySlotPrototypeProps object is created
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps2;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }
        keySlotPrototypeProps1.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps1.mAlgId = kAlgIdAny;
        keySlotPrototypeProps1.mSlotCapacity = 100U;
        keySlotPrototypeProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps1.mAllocateSpareSlot = false;
        keySlotPrototypeProps1.mAllowContentTypeChange = false;
        keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps1.mExportAllowed = false;
        keySlotPrototypeProps1.mContentAllowedUsage = ara::crypto::kAllowSignature;

        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps2.mAlgId = kAlgIdAny;
        keySlotPrototypeProps2.mSlotCapacity = 100U;
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps2.mAllocateSpareSlot = false;
        keySlotPrototypeProps2.mAllowContentTypeChange = false;
        keySlotPrototypeProps2.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps2.mExportAllowed = false;
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowSignature;

        // Change the mObjectType on one of the instances
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotPrototypeProps1 == keySlotPrototypeProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotPrototypeProps1 != keySlotPrototypeProps2);
    }
    // [TS13]
    {
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps1;
        ara::crypto::keys::KeySlotPrototypeProps keySlotPrototypeProps2;

        // C1) KeySlotPrototypeProps
        // {
        // KeySlotType = kApplication,
        // CryptoAlgId = kAlgIdAny,
        // Capacity = 100U,
        // CryptoObjectType = kPrivateKey,
        // AllocateSpareSlot = false,
        // AllowContentTypeChange = false,
        // MaxUpdateAllowed = 100,
        // ExportAllowed = false,
        // AllowedUsageFlags = kAllowSignature
        // }
        keySlotPrototypeProps1.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps1.mAlgId = kAlgIdAny;
        keySlotPrototypeProps1.mSlotCapacity = 100U;
        keySlotPrototypeProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps1.mAllocateSpareSlot = false;
        keySlotPrototypeProps1.mAllowContentTypeChange = false;
        keySlotPrototypeProps1.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps1.mExportAllowed = false;
        keySlotPrototypeProps1.mContentAllowedUsage = ara::crypto::kAllowSignature;

        keySlotPrototypeProps2.mSlotType = ara::crypto::KeySlotType::kApplication;
        keySlotPrototypeProps2.mAlgId = kAlgIdAny;
        keySlotPrototypeProps2.mSlotCapacity = 100U;
        keySlotPrototypeProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        keySlotPrototypeProps2.mAllocateSpareSlot = false;
        keySlotPrototypeProps2.mAllowContentTypeChange = false;
        keySlotPrototypeProps2.mMaxUpdateAllowed = 100;
        keySlotPrototypeProps2.mExportAllowed = false;
        keySlotPrototypeProps2.mContentAllowedUsage = ara::crypto::kAllowSignature;

        // Create a unique_ptr for a KeySlotPrototypeProps object via the alias
        // KeySlotPrototypeProps::Uptr. Store the object in the Uptr.
        ara::crypto::keys::KeySlotPrototypeProps::Uptr keySlotPrototypePropsUptr{
            new ara::crypto::keys::KeySlotPrototypeProps{keySlotPrototypeProps1}};

        // A KeySlotPrototypeProps object can be stored in a KeySlotPrototypeProps::Uptr
        ASSERT_TRUE((*keySlotPrototypePropsUptr) == keySlotPrototypeProps2);
    }
}

} // namespace keys
} // namespace qt
} // namespace crypto
} // namespace ara
