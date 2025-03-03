/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "ara/crypto/common/entry_point.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{

TEST(SeccfgConfigurationKeyStore, BT7_MissingKeyslot)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // TS1
    {
        core::InstanceSpecifier ispec{"CryptoQTExecutable/RSCP_CryptoQTUser/RP_empty_keyslot"};

        auto ks = ksp->LoadKeySlot(ispec);
        ASSERT_FALSE(ks);
        ASSERT_TRUE(ks.CheckError(CryptoErrc::kUnreservedResource)) << ks.Error().Message();
    }

    // TS2
    {
        core::InstanceSpecifier ispec(
            "CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
        auto ks = ksp->LoadKeySlot(ispec);
        ASSERT_TRUE(ks) << ks.Error().Message();
    }
}

} // namespace qt
} // namespace crypto
} // namespace ara
