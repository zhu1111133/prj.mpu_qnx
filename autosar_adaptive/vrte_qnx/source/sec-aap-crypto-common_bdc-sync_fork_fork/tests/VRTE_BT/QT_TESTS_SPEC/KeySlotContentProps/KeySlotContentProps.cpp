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
class KeySlotContentProps : public ::testing::Test
{
public:
    void SetUp()
    {
        // <Pre-Conditions>
        // 1) Crypto binaries including dependencies present on target
    }
};

TEST_F(KeySlotContentProps, QT_1_KeySlotContentProps)
{
    // [TS1]
    // Construct a KeySlotContentProps object via the default constructor
    {
        // KeySlotContentProps object is created
        ASSERT_NO_THROW({
            ara::crypto::keys::KeySlotContentProps keySlotContentProps;
            static_cast<void>(keySlotContentProps);
        });
    }

    // [TS2]
    // Construct a KeySlotContentProps object via the default constructor. And set each element
    // (mAlgId, mObjectSize, mObjectType, mObjectUid, mContentAllowedUsage) as per C1
    {
        // KeySlotContentProps object is created
        ara::crypto::keys::KeySlotContentProps keySlotContentProps;

        // C1) KeySlotContentProps
        // {
        // ObjectUid = {{1U, 2U}, 3U},
        // CryptoAlgId = kEd25519,
        // ObjectSize = 64U,
        // AllowedUsageFlags = kAllowSignature,
        // CryptoObjectType = kPrivateKey
        // }
        ASSERT_NO_THROW((keySlotContentProps.mObjectUid = {{1U, 2U}, 3U}));
        ASSERT_NO_THROW((keySlotContentProps.mAlgId = KeyAlgId::kEd25519));
        ASSERT_NO_THROW((keySlotContentProps.mObjectSize = 64U));
        ASSERT_NO_THROW((keySlotContentProps.mContentAllowedUsage = kAllowSignature));
        ASSERT_NO_THROW(
            (keySlotContentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey));
    }

    // [TS3]
    // Construct a KeySlotContentProps object via the default constructor. And set each element
    // (mAlgId, mObjectSize, mObjectType, mObjectUid, mContentAllowedUsage) as per C1
    {
        // KeySlotContentProps object is created
        ara::crypto::keys::KeySlotContentProps keySlotContentProps1;
        ara::crypto::keys::KeySlotContentProps keySlotContentProps2;

        // C1) KeySlotContentProps
        // {
        // ObjectUid = {{1U, 2U}, 3U},
        // CryptoAlgId = kEd25519,
        // ObjectSize = 64U,
        // AllowedUsageFlags = kAllowSignature,
        // CryptoObjectType = kPrivateKey
        // }
        keySlotContentProps1.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps1.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps1.mObjectSize = 64U;
        keySlotContentProps1.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        keySlotContentProps2.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps2.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps2.mObjectSize = 64U;
        keySlotContentProps2.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return true
        ASSERT_TRUE(keySlotContentProps1 == keySlotContentProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return false.
        ASSERT_FALSE(keySlotContentProps1 != keySlotContentProps2);
    }
    // [TS4]
    // Create two KeySlotContentProps objects as per C1.
    {
        // KeySlotContentProps object is created
        ara::crypto::keys::KeySlotContentProps keySlotContentProps1;
        ara::crypto::keys::KeySlotContentProps keySlotContentProps2;

        // C1) KeySlotContentProps
        // {
        // ObjectUid = {{1U, 2U}, 3U},
        // CryptoAlgId = kEd25519,
        // ObjectSize = 64U,
        // AllowedUsageFlags = kAllowSignature,
        // CryptoObjectType = kPrivateKey
        // }
        keySlotContentProps1.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps1.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps1.mObjectSize = 64U;
        keySlotContentProps1.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        keySlotContentProps2.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps2.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps2.mObjectSize = 64U;
        keySlotContentProps2.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        // Change the mAlgId on one of the instances
        keySlotContentProps2.mAlgId = KeyAlgId::kRsa2048;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotContentProps1 == keySlotContentProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotContentProps1 != keySlotContentProps2);
    }

    // [TS5]
    // Create two KeySlotContentProps objects as per C1.
    {
        // KeySlotContentProps object is created
        ara::crypto::keys::KeySlotContentProps keySlotContentProps1;
        ara::crypto::keys::KeySlotContentProps keySlotContentProps2;

        // C1) KeySlotContentProps
        // {
        // ObjectUid = {{1U, 2U}, 3U},
        // CryptoAlgId = kEd25519,
        // ObjectSize = 64U,
        // AllowedUsageFlags = kAllowSignature,
        // CryptoObjectType = kPrivateKey
        // }
        keySlotContentProps1.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps1.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps1.mObjectSize = 64U;
        keySlotContentProps1.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        keySlotContentProps2.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps2.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps2.mObjectSize = 64U;
        keySlotContentProps2.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        // Change the mObjectSize  on one of the instances
        keySlotContentProps2.mObjectSize = 65U;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotContentProps1 == keySlotContentProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotContentProps1 != keySlotContentProps2);
    }

    // [TS6]
    // Create two KeySlotContentProps objects as per C1.
    {
        // KeySlotContentProps object is created
        ara::crypto::keys::KeySlotContentProps keySlotContentProps1;
        ara::crypto::keys::KeySlotContentProps keySlotContentProps2;

        // C1) KeySlotContentProps
        // {
        // ObjectUid = {{1U, 2U}, 3U},
        // CryptoAlgId = kEd25519,
        // ObjectSize = 64U,
        // AllowedUsageFlags = kAllowSignature,
        // CryptoObjectType = kPrivateKey
        // }
        keySlotContentProps1.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps1.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps1.mObjectSize = 64U;
        keySlotContentProps1.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        keySlotContentProps2.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps2.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps2.mObjectSize = 64U;
        keySlotContentProps2.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        // Change the mObjectType  on one of the instances
        keySlotContentProps2.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotContentProps1 == keySlotContentProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotContentProps1 != keySlotContentProps2);
    }

    // [TS7]
    // Create two KeySlotContentProps objects as per C1.
    {
        // KeySlotContentProps object is created
        ara::crypto::keys::KeySlotContentProps keySlotContentProps1;
        ara::crypto::keys::KeySlotContentProps keySlotContentProps2;

        // C1) KeySlotContentProps
        // {
        // ObjectUid = {{1U, 2U}, 3U},
        // CryptoAlgId = kEd25519,
        // ObjectSize = 64U,
        // AllowedUsageFlags = kAllowSignature,
        // CryptoObjectType = kPrivateKey
        // }
        keySlotContentProps1.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps1.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps1.mObjectSize = 64U;
        keySlotContentProps1.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        keySlotContentProps2.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps2.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps2.mObjectSize = 64U;
        keySlotContentProps2.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        // Change the mObjectUid  on one of the instances
        keySlotContentProps2.mObjectUid = {{0U, 0U}, 0U};

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotContentProps1 == keySlotContentProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotContentProps1 != keySlotContentProps2);
    }

    // [TS8]
    // Create two KeySlotContentProps objects as per C1.
    {
        // KeySlotContentProps object is created
        ara::crypto::keys::KeySlotContentProps keySlotContentProps1;
        ara::crypto::keys::KeySlotContentProps keySlotContentProps2;

        // C1) KeySlotContentProps
        // {
        // ObjectUid = {{1U, 2U}, 3U},
        // CryptoAlgId = kEd25519,
        // ObjectSize = 64U,
        // AllowedUsageFlags = kAllowSignature,
        // CryptoObjectType = kPrivateKey
        // }
        keySlotContentProps1.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps1.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps1.mObjectSize = 64U;
        keySlotContentProps1.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        keySlotContentProps2.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps2.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps2.mObjectSize = 64U;
        keySlotContentProps2.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        // Change the mContentAllowedUsage on one of the instances
        keySlotContentProps2.mContentAllowedUsage = kAllowVerification;

        // Call the equal operator (==) to compare both objects.
        // Equal comparison shall return false
        ASSERT_FALSE(keySlotContentProps1 == keySlotContentProps2);

        // Call the non-equal operator (!=) to compare both objects.
        //  Non-equal comparison shall return true.
        ASSERT_TRUE(keySlotContentProps1 != keySlotContentProps2);
    }

    // [TS9]
    {
        ara::crypto::keys::KeySlotContentProps keySlotContentProps1;
        ara::crypto::keys::KeySlotContentProps keySlotContentProps2;

        // C1) KeySlotContentProps
        // {
        // ObjectUid = {{1U, 2U}, 3U},
        // CryptoAlgId = kEd25519,
        // ObjectSize = 64U,
        // AllowedUsageFlags = kAllowSignature,
        // CryptoObjectType = kPrivateKey
        // }
        keySlotContentProps1.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps1.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps1.mObjectSize = 64U;
        keySlotContentProps1.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps1.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        keySlotContentProps2.mObjectUid = {{1U, 2U}, 3U};
        keySlotContentProps2.mAlgId = KeyAlgId::kEd25519;
        keySlotContentProps2.mObjectSize = 64U;
        keySlotContentProps2.mContentAllowedUsage = kAllowSignature;
        keySlotContentProps2.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        // Create a unique_ptr for a KeySlotContentProps object via the alias
        // KeySlotContentProps::Uptr. Store the object in the Uptr.
        ara::crypto::keys::KeySlotContentProps::Uptr keySlotContentPropsUptr{
            new ara::crypto::keys::KeySlotContentProps{keySlotContentProps1}};

        // A KeySlotPrototypeProps object can be stored in a KeySlotContentProps::Uptr
        ASSERT_TRUE((*keySlotContentPropsUptr) == keySlotContentProps2);
    }
}

} // namespace keys
} // namespace qt
} // namespace crypto
} // namespace ara
