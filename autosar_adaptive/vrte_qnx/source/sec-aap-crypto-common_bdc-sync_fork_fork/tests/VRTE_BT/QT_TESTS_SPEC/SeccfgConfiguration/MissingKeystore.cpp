/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "ara/crypto/common/entry_point.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{

TEST(SeccfgConfigurationKeyStore, BT6_MissingKeystore)
{
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // TS1
    core::InstanceSpecifier ispec{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_empty_keyslot"};

    auto ks = ksp->LoadKeySlot(ispec);
    ASSERT_FALSE(ks);
    ASSERT_TRUE(ks.CheckError(CryptoErrc::kUnreservedResource)) << ks.Error().Message();
}

} // namespace qt
} // namespace crypto
} // namespace ara
