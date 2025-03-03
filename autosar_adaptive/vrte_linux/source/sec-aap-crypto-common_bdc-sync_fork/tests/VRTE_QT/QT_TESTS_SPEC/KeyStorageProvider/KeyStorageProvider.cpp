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

class KeyStorageProvider : public ::testing::Test
{
protected:
    ara::crypto::keys::KeyStorageProvider::Uptr mKeyStorageProvider;

public:
    void SetUp()
    {
        // <Pre-Conditions>
        // 1) Crypto binaries including dependencies present on target
    }
};

TEST_F(KeyStorageProvider, QT_1_KeyStorageProvider_Load_existing_KeySlot)
{
    // [TS1]
    // Call LoadKeyStorageProvider() in order to option an instance of a KeyStorageProvider.
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    // A valid unique_ptr containing a KeyStorageProvider shall be received.
    ASSERT_NE(keyStr, nullptr);

    // [TS2]
    // Call LoadKeySlot() with C1)
    ara::core::InstanceSpecifier privKeySlotInstance(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey2");
    auto privKeySlot = keyStr->LoadKeySlot(privKeySlotInstance);

    // A valid result, shall be returned containing a valid KeySlot::Uptr
    ASSERT_TRUE(privKeySlot.HasValue()) << privKeySlot.Error().Message();
    ASSERT_NE(privKeySlot.Value(), nullptr);

    //[TS3]
    // Let the KeyStorageProvider Uptr go out of scope
}

TEST_F(KeyStorageProvider, QT_2_KeyStorageProvider_Load_unknown_KeySlot)
{
    // [TS1]
    // Call LoadKeyStorageProvider() in order to option an instance of a KeyStorageProvider.
    auto keyStr = ara::crypto::LoadKeyStorageProvider();

    // A valid unique_ptr containing a KeyStorageProvider shall be received.
    ASSERT_NE(keyStr, nullptr);

    // [TS2]
    // Call LoadKeySlot() with C2)
    ara::core::InstanceSpecifier privKeySlotInstance("an/unknown/keyslot");
    auto privKeySlot = keyStr->LoadKeySlot(privKeySlotInstance);

    // The returned result shall contain an kUnreservedResource error.
    ASSERT_FALSE(privKeySlot.HasValue());
    ASSERT_TRUE(privKeySlot.CheckError(CryptoErrc::kUnreservedResource));
}

} // namespace keys
} // namespace qt
} // namespace crypto
} // namespace ara