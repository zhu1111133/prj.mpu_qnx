/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <fstream>

#include "ara/core/instance_specifier.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/entry_point.h"

#include "BytesUtil.hpp"
#include "QT_Utils.hpp"

#include "gtest/gtest.h"
namespace ara
{
namespace crypto
{
namespace qt
{
extern void CmacTestWithKey(const std::vector<std::uint8_t>& message2compute,
                            const std::vector<std::uint8_t>& cmac2expect,
                            const ara::crypto::cryp::SymmetricKey& key);

TEST(KeyStorageProviderCryptoObject, CryptoObject_Save_Positive_VolContainer)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);
    std::string sourceKeySlotISpec = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey";

    auto symKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(*cryptoProvider,
                                                                *ksp,
                                                                sourceKeySlotISpec,
                                                                false);
    ASSERT_TRUE(symKey.HasValue());
    ASSERT_NE(symKey.Value(), nullptr);

    auto volContainer = cryptoProvider->AllocVolatileContainer(1024);
    ASSERT_TRUE(volContainer);
    auto& targetIoi = (*volContainer)->GetIOInterface();

    auto saveRes = symKey.Value()->Save(targetIoi);
    ASSERT_TRUE(saveRes.HasValue());

    ASSERT_NE(symKey.Value()->GetCryptoPrimitiveId(), nullptr);
    ASSERT_EQ(symKey.Value()->GetCryptoPrimitiveId()->GetPrimitiveId(), targetIoi.GetPrimitiveId());
    ASSERT_EQ(symKey.Value()->GetObjectId().mCOType, targetIoi.GetCryptoObjectType());
    ASSERT_EQ(symKey.Value()->GetObjectId().mCouid.mGeneratorUid,
              targetIoi.GetObjectId().mGeneratorUid);
    ASSERT_EQ(symKey.Value()->GetObjectId().mCouid.mVersionStamp,
              targetIoi.GetObjectId().mVersionStamp);
    ASSERT_EQ(symKey.Value()->GetPayloadSize(), targetIoi.GetPayloadSize());
    ASSERT_EQ(symKey.Value()->GetAllowedUsage(), targetIoi.GetAllowedUsage());
    ASSERT_EQ(symKey.Value()->IsExportable(), targetIoi.IsObjectExportable());
    ASSERT_EQ(symKey.Value()->IsSession(), targetIoi.IsObjectSession());

    auto newKey = cryptoProvider->LoadSymmetricKey(targetIoi);
    ASSERT_TRUE(newKey.HasValue());

    const std::vector<std::uint8_t> message2compute{
        0x6b,
        0xc1,
        0xbe,
        0xe2,
        0x2e,
        0x40,
        0x9f,
        0x96,
        0xe9,
        0x3d,
        0x7e,
        0x11,
        0x73,
        0x93,
        0x17,
        0x2a,
    };
    const std::vector<std::uint8_t> cmac2expect{
        0x07,
        0x0a,
        0x16,
        0xb4,
        0x6b,
        0x4d,
        0x41,
        0x44,
        0xf7,
        0x9b,
        0xdd,
        0x9d,
        0xd0,
        0x4a,
        0x28,
        0x7c,
    };

    CmacTestWithKey(message2compute, cmac2expect, *newKey.Value());
}

TEST(KeyStorageProviderCryptoObject, CryptoObject_Save_Positive_KeySlot)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);
    std::string sourceKeySlotISpec = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey";

    auto symKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(*cryptoProvider,
                                                                *ksp,
                                                                sourceKeySlotISpec,
                                                                false);
    ASSERT_TRUE(symKey.HasValue());
    ASSERT_NE(symKey.Value(), nullptr);

    ara::core::InstanceSpecifier targetKeySlotISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    {
        auto targetKeySlot = ksp->LoadKeySlot(targetKeySlotISpec);
        ASSERT_TRUE(targetKeySlot.HasValue());
        auto targetIoi = targetKeySlot.Value()->Open(false, true);
        ASSERT_TRUE(targetIoi.HasValue());
        ASSERT_NE(targetIoi.Value(), nullptr);

        auto saveRes = symKey.Value()->Save(*(targetIoi.Value()));
        ASSERT_TRUE(saveRes.HasValue());
    }

    auto targetKeySlot = ksp->LoadKeySlot(targetKeySlotISpec);
    ASSERT_TRUE(targetKeySlot.HasValue());

    auto targetKeySlotContentProps = targetKeySlot.Value()->GetContentProps();
    ASSERT_TRUE(targetKeySlotContentProps.HasValue());
    ASSERT_NE(symKey.Value()->GetCryptoPrimitiveId(), nullptr);
    ASSERT_EQ(symKey.Value()->GetCryptoPrimitiveId()->GetPrimitiveId(),
              targetKeySlotContentProps.Value().mAlgId);
    ASSERT_EQ(symKey.Value()->GetObjectId().mCOType, targetKeySlotContentProps.Value().mObjectType);
    ASSERT_EQ(symKey.Value()->GetObjectId().mCouid.mGeneratorUid,
              targetKeySlotContentProps.Value().mObjectUid.mGeneratorUid);
    ASSERT_EQ(symKey.Value()->GetObjectId().mCouid.mVersionStamp,
              targetKeySlotContentProps.Value().mObjectUid.mVersionStamp);
    ASSERT_EQ(symKey.Value()->GetPayloadSize(), targetKeySlotContentProps.Value().mObjectSize);
    ASSERT_EQ(symKey.Value()->GetAllowedUsage(),
              targetKeySlotContentProps.Value().mContentAllowedUsage);

    auto targetIoi = targetKeySlot.Value()->Open(false, false);

    auto newKey = cryptoProvider->LoadSymmetricKey(*(targetIoi.Value()));
    ASSERT_TRUE(newKey.HasValue());

    const std::vector<std::uint8_t> message2compute{
        0x6b,
        0xc1,
        0xbe,
        0xe2,
        0x2e,
        0x40,
        0x9f,
        0x96,
        0xe9,
        0x3d,
        0x7e,
        0x11,
        0x73,
        0x93,
        0x17,
        0x2a,
    };
    const std::vector<std::uint8_t> cmac2expect{
        0x07,
        0x0a,
        0x16,
        0xb4,
        0x6b,
        0x4d,
        0x41,
        0x44,
        0xf7,
        0x9b,
        0xdd,
        0x9d,
        0xd0,
        0x4a,
        0x28,
        0x7c,
    };

    CmacTestWithKey(message2compute, cmac2expect, *newKey.Value());
}

TEST(KeyStorageProviderCryptoObject, CryptoObject_Save_Nagative_InsufficientCapacity_VolContainer)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);
    std::string sourceKeySlotISpec = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey";

    auto symKey = util::LoadKeyFromInstance<cryp::SymmetricKey>(*cryptoProvider,
                                                                *ksp,
                                                                sourceKeySlotISpec,
                                                                false);
    ASSERT_TRUE(symKey.HasValue());
    ASSERT_NE(symKey.Value(), nullptr);

    auto volContainer = cryptoProvider->AllocVolatileContainer(10);
    ASSERT_TRUE(volContainer);
    auto& targetIoi = (*volContainer)->GetIOInterface();

    auto saveRes = symKey.Value()->Save(targetIoi);
    ASSERT_FALSE(saveRes.HasValue());
    ASSERT_EQ(saveRes.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST(KeyStorageProviderCryptoObject, CryptoObject_Save_Nagative_InsufficientCapacity_KeySlot)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);
    std::string sourceKeySlotISpec = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey";

    auto algId = cryptoProvider->ConvertToAlgId("AES-128");
    auto symKey = cryptoProvider->GenerateSymmetricKey(algId, 0, true, false);
    ASSERT_TRUE(symKey);

    ara::core::InstanceSpecifier targetKeySlotISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/"
        "RP_test_symmetricKeySlotWithInsufficientSize");
    auto targetKeySlot = ksp->LoadKeySlot(targetKeySlotISpec);
    ASSERT_TRUE(targetKeySlot.HasValue());
    auto targetIoi = targetKeySlot.Value()->Open(false, true);
    ASSERT_TRUE(targetIoi.HasValue());
    ASSERT_NE(targetIoi.Value(), nullptr);

    auto saveRes = symKey.Value()->Save(*(targetIoi.Value()));
    ASSERT_FALSE(saveRes.HasValue());
    ASSERT_EQ(saveRes.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST(KeyStorageProviderCryptoObject, CryptoObject_Save_Negative_IoiNonWriteable)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);
    std::string sourceKeySlotISpec = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey";

    auto algId = cryptoProvider->ConvertToAlgId("AES-128");
    auto symKey = cryptoProvider->GenerateSymmetricKey(algId, 0, true, false);
    ASSERT_TRUE(symKey);

    ara::core::InstanceSpecifier targetKeySlotISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto targetKeySlot = ksp->LoadKeySlot(targetKeySlotISpec);
    ASSERT_TRUE(targetKeySlot.HasValue());
    auto targetIoi = targetKeySlot.Value()->Open(false, false);
    ASSERT_TRUE(targetIoi.HasValue());
    ASSERT_NE(targetIoi.Value(), nullptr);

    auto saveRes = symKey.Value()->Save(*(targetIoi.Value()));
    ASSERT_FALSE(saveRes.HasValue());
    ASSERT_EQ(saveRes.Error(), ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST(KeyStorageProviderCryptoObject, CryptoObject_Save_Negative_SessionToKeySlot)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);
    std::string sourceKeySlotISpec = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey";

    auto algId = cryptoProvider->ConvertToAlgId("AES-128");
    auto symKey = cryptoProvider->GenerateSymmetricKey(algId, 0, true, false);
    ASSERT_TRUE(symKey);

    ara::core::InstanceSpecifier targetKeySlotISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy");
    auto targetKeySlot = ksp->LoadKeySlot(targetKeySlotISpec);
    ASSERT_TRUE(targetKeySlot.HasValue());
    auto targetIoi = targetKeySlot.Value()->Open(false, true);
    ASSERT_TRUE(targetIoi.HasValue());
    ASSERT_NE(targetIoi.Value(), nullptr);

    auto saveRes = symKey.Value()->Save(*(targetIoi.Value()));
    ASSERT_FALSE(saveRes.HasValue());
    ASSERT_EQ(saveRes.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST(KeyStorageProviderCryptoObject, CryptoObject_Save_Negative_ContentRestrictions)
{
    auto ksp = ara::crypto::LoadKeyStorageProvider();
    const ara::core::InstanceSpecifier wolfsslInstanceSpecifier(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    auto cryptoProvider = ara::crypto::LoadCryptoProvider(wolfsslInstanceSpecifier);
    std::string sourceKeySlotISpec = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_Commoncmactestkey";

    auto algId = cryptoProvider->ConvertToAlgId("AES-128");
    auto symKey = cryptoProvider->GenerateSymmetricKey(algId, 0, false, false);
    ASSERT_TRUE(symKey);

    ara::core::InstanceSpecifier targetKeySlotISpec(
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_ed25519_privateKey");
    auto targetKeySlot = ksp->LoadKeySlot(targetKeySlotISpec);
    ASSERT_TRUE(targetKeySlot.HasValue());
    auto targetIoi = targetKeySlot.Value()->Open(false, true);
    ASSERT_TRUE(targetIoi.HasValue());
    ASSERT_NE(targetIoi.Value(), nullptr);

    auto saveRes = symKey.Value()->Save(*(targetIoi.Value()));
    ASSERT_FALSE(saveRes.HasValue());
    ASSERT_EQ(saveRes.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

} // namespace qt
} // namespace crypto
} // namespace ara
