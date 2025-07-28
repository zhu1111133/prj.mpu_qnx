//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "AlgId.hpp"
#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{
namespace keys
{

class MachineKeySlotAccessControlTest : public ::testing::Test
{
protected:
    ara::crypto::keys::KeyStorageProvider::Uptr mKeyStorageProvider;

public:
    void SetUp()
    {
        // <Pre-Conditions>
        // 1) Unmodified configuration as per test specification is deployed on the system
        // 2) ECU started and AP machine booted with all configured apps running
        // 3) KeyStorageProvider instantiated
        mKeyStorageProvider = ara::crypto::LoadKeyStorageProvider();
        ASSERT_NE(mKeyStorageProvider, nullptr);
    }

    virtual void TearDown()
    {
    }

private:
};

TEST_F(MachineKeySlotAccessControlTest, QT_1_Loading_non_configured_MachineTypeKeySlot)
{
    // [TS1]
    // Load a Machine KeySlot with instance specifier C1 InstanceSpecifier
    ara::core::InstanceSpecifier keySlotInstSpecifier("RB/VRTE/MySecOcKeySlotMapping");
    auto keySlotRes =
        mKeyStorageProvider->LoadKeySlot(keySlotInstSpecifier, FunctionalCluster::kAraCom);

    // Call should not return a value.
    ASSERT_FALSE(keySlotRes.HasValue());
    ASSERT_TRUE(keySlotRes.CheckError(CryptoErrc::kAccessViolation));
}

} // namespace keys
} // namespace qt
} // namespace crypto
} // namespace ara
