/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "BytesUtil.hpp"
#include "IpcHelper.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "MockKeyDerivationFunctionCtx.hpp"
#include "MockPublicKey.hpp"
#include "MockRestrictedUseObject.hpp"
#include "MockSecretSeed.hpp"
#include "MockSymmetricKey.hpp"
#include "ObjectAllocator.hpp"
#include "ara/crypto/common/entry_point.h"

#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace api::utils;

static const std::vector<std::uint8_t> kSalt{
    0x92, 0xa0, 0x09, 0xa9, 0xf0, 0xd4, 0xca, 0xb8, 0x72, 0x0e, 0x82, 0x0b, 0x5f, 0x64, 0x25, 0x40,
    0xa2, 0xb2, 0x7b, 0x54, 0x16, 0x50, 0x3f, 0x8f, 0xb3, 0x76, 0x22, 0x23, 0xeb, 0xdb, 0x69, 0xda,
    0x08, 0x5a, 0xc1, 0xe4, 0x3e, 0x15, 0x99, 0x6e, 0x45, 0x8f, 0x36, 0x13, 0xd0, 0xf1, 0x1d, 0x8c,
    0x38, 0x7b, 0x2e, 0xae, 0xb4, 0x30, 0x2a, 0xee, 0xb0, 0x0d, 0x29, 0x16, 0x12, 0xbb, 0x0c, 0x00,
};
static const std::vector<std::uint8_t> kMessage{0x72};
static const std::vector<std::uint8_t> kSaltEmpty{};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class KeyDerivationFunctionCtx_UT : public testing::Test
{
protected:
    void* mMem{nullptr};

    void SetUp() override
    {
        mMem = malloc(GetObjectAllocator().GetNeededSize());
        GetObjectAllocator().Init(mMem, GetObjectAllocator().GetNeededSize());
    }

    void TearDown() override
    {
        free(mMem);
    }
};

TEST_F(KeyDerivationFunctionCtx_UT, IsInitialized_False)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    auto isInit = ctx.IsInitialized();
    ASSERT_FALSE(isInit);
}

TEST_F(KeyDerivationFunctionCtx_UT, Init_UsageViolation)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage).WillRepeatedly(Return(kAllowKdfMaterial));

    AllowedUsageFlags initAllowedUsage =
        kAllowDataEncryption | kAllowKeyDiversify | kAllowVerification;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);
    ASSERT_FALSE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(isInit.CheckError(CryptoErrc::kUsageViolation));
}

TEST_F(KeyDerivationFunctionCtx_UT, Init_RuntimeFault)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    ipcKey.Send_SetOnce(false);
    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_FALSE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(isInit.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(KeyDerivationFunctionCtx_UT, Init_Invalid_TargetAlgId)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kRsa2048, initAllowedUsage);

    ASSERT_FALSE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(isInit.CheckError(CryptoErrc::kInvalidArgument));
}

TEST_F(KeyDerivationFunctionCtx_UT, Init_Ok_Aes128)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(KeyDerivationFunctionCtx_UT, Init_Ok_Aes192)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes192, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(KeyDerivationFunctionCtx_UT, Init_Ok_Aes256)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(KeyDerivationFunctionCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    EXPECT_NE(nullptr, ctx.GetCryptoPrimitiveId());
}

TEST_F(KeyDerivationFunctionCtx_UT, AddSalt)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    auto result = ctx.AddSalt(kSalt);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(KeyDerivationFunctionCtx_UT, AddSalt_InvalidInputSize)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    auto result = ctx.AddSalt(kSaltEmpty);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    ASSERT_FALSE(result.HasValue());
}

TEST_F(KeyDerivationFunctionCtx_UT, AddSalt_RunTimeFault)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ipcKey.Send_SetOnce(false);

    auto result = ctx.AddSalt(kSalt);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(KeyDerivationFunctionCtx_UT, AddSecretSalt)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockSecretSeed> secret;
    EXPECT_CALL(secret, GetPayloadSize).WillRepeatedly(Return(19));

    auto result = ctx.AddSecretSalt(secret);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(KeyDerivationFunctionCtx_UT, AddSecretSalt_InvalidInputSize)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockSecretSeed> secret;
    EXPECT_CALL(secret, GetPayloadSize).WillRepeatedly(Return(9));

    auto result = ctx.AddSecretSalt(secret);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize))
        << "Error : " << result.Error().Message();
}

TEST_F(KeyDerivationFunctionCtx_UT, AddSecretSalt_NotSentRequest)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockSecretSeed> secret;
    EXPECT_CALL(secret, GetPayloadSize).WillRepeatedly(Return(19));

    ipcKey.Send_SetOnce(false);
    auto result = ctx.AddSecretSalt(secret);
    ASSERT_FALSE(result);
}

TEST_F(KeyDerivationFunctionCtx_UT, ConfigIterations)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    EXPECT_EQ(19, ctx.ConfigIterations(19));
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveKey_PBKDF2)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto salt = ctx.AddSalt(kSalt);
    ASSERT_TRUE(salt.HasValue()) << "Error : " << salt.Error().Message();

    auto config = ctx.ConfigIterations(9);
    ASSERT_TRUE(config);

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto result = ctx.DeriveKey(true, true);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveKey_ConnectionFails)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto salt = ctx.AddSalt(kSalt);
    ASSERT_TRUE(salt.HasValue()) << "Error : " << salt.Error().Message();

    auto config = ctx.ConfigIterations(9);
    ASSERT_TRUE(config);

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    ipc::ut::IpcConnectionFactoryWillReturnNull o;

    auto result = ctx.DeriveKey(true, true);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << result.Error().Message();
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveKey_Init_NotCalled)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.DeriveKey(true, true);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(result.HasValue());
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveKey_AddSaltNotCalled)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);
    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto result = ctx.DeriveKey(true, true);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUninitializedContext))
        << "Error : " << result.Error().Message();
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveKey_Configuration_NotCalled)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);
    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto salt = ctx.AddSalt(kSalt);
    ASSERT_TRUE(salt.HasValue()) << "Error : " << salt.Error().Message();

    auto result = ctx.DeriveKey(true, true);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUninitializedContext))
        << "Error : " << result.Error().Message();
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveKey_RequestNotSent)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);
    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto salt = ctx.AddSalt(kSalt);
    ASSERT_TRUE(salt.HasValue()) << "Error : " << salt.Error().Message();

    auto config = ctx.ConfigIterations(9);
    ASSERT_TRUE(config);

    ipcKey.Send_SetOnce(false);

    auto result = ctx.DeriveKey(true, true);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << result.Error().Message();
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveSeed_Ok)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);
    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto salt = ctx.AddSalt(kSalt);
    ASSERT_TRUE(salt);

    auto config = ctx.ConfigIterations(9);
    ASSERT_EQ(9, config);

    auto result = ctx.DeriveSeed(true, true);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveSeed_ConnectionFails)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);
    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto salt = ctx.AddSalt(kSalt);
    ASSERT_TRUE(salt);

    auto config = ctx.ConfigIterations(9);
    ASSERT_EQ(9, config);

    ipc::ut::IpcConnectionFactoryWillReturnNull o;

    auto result = ctx.DeriveSeed(true, true);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << result.Error().Message();
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveSeed_Init_NotCalled)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.DeriveSeed(true, true);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUninitializedContext));
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveSeed_AddSalt_NotCalled)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);
    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto result = ctx.DeriveSeed(true, true);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUninitializedContext));
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveSeed_ConfigIterations_NotCalled)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);
    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto salt = ctx.AddSalt(kSalt);
    ASSERT_TRUE(salt);

    auto result = ctx.DeriveSeed(true, true);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUninitializedContext));
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveSeed_RequestNotSent)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);
    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto salt = ctx.AddSalt(kSalt);
    ASSERT_TRUE(salt);

    auto config = ctx.ConfigIterations(9);
    ASSERT_EQ(9, config);

    ipcKey.Send_SetOnce(false);
    auto result = ctx.DeriveSeed(true, true);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(KeyDerivationFunctionCtx_UT, GetExtensionService)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    EXPECT_NE(nullptr, ctx.GetExtensionService());
}

TEST_F(KeyDerivationFunctionCtx_UT, GetKeyIdSize)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    EXPECT_EQ(0u, ctx.GetKeyIdSize());
}

TEST_F(KeyDerivationFunctionCtx_UT, GetTargetAlgId)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    EXPECT_EQ(kAlgIdUndefined, ctx.GetTargetAlgId());
}

TEST_F(KeyDerivationFunctionCtx_UT, GetTargetAllowedUsage_NotInit)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());
    EXPECT_EQ(kAllowKdfMaterialAnyUsage, ctx.GetTargetAllowedUsage());
}

TEST_F(KeyDerivationFunctionCtx_UT, GetTargetAllowedUsage_Init)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    EXPECT_EQ(initAllowedUsage, ctx.GetTargetAllowedUsage());
}

TEST_F(KeyDerivationFunctionCtx_UT, GetTargetKeyBitLength)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    // For now This method is a stub and will return 0
    EXPECT_EQ(0U, ctx.GetTargetKeyBitLength());
}

TEST_F(KeyDerivationFunctionCtx_UT, Reset)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());
    auto result = ctx.Reset();
    ASSERT_TRUE(result.HasValue());
}

TEST_F(KeyDerivationFunctionCtx_UT, SetSourceKeyMaterial)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockRestrictedUseObject> sourceKM;
    EXPECT_CALL(sourceKM, GetAllowedUsage).WillRepeatedly(Return(kAllowKdfMaterial));

    auto result = ctx.SetSourceKeyMaterial(sourceKM);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
}

TEST_F(KeyDerivationFunctionCtx_UT, SetSourceKeyMaterial_UsageViolation)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockRestrictedUseObject> sourceKM;
    EXPECT_CALL(sourceKM, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    auto result = ctx.SetSourceKeyMaterial(sourceKM);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation))
        << "ERROR:" << result.Error().Message();
    ASSERT_FALSE(result.HasValue());
}

TEST_F(KeyDerivationFunctionCtx_UT, SetSourceKeyMaterial_RequestNotSent)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockRestrictedUseObject> sourceKM;
    EXPECT_CALL(sourceKM, GetAllowedUsage).WillRepeatedly(Return(kAllowKdfMaterial));

    ipcKey.Send_SetOnce(false);
    auto result = ctx.SetSourceKeyMaterial(sourceKM);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "ERROR:" << result.Error().Message();
    ASSERT_FALSE(result.HasValue());
}

TEST_F(KeyDerivationFunctionCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ctx.MyProvider();
    ASSERT_TRUE(true);
}

TEST_F(KeyDerivationFunctionCtx_UT, GetConnectionID)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::PBKDF2,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};
    ASSERT_EQ(0x00, ctx.GetConnectionID());
}

TEST_F(KeyDerivationFunctionCtx_UT, AddSaltMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto result = h.addSalt({});
    ASSERT_FALSE(result);
}

TEST_F(KeyDerivationFunctionCtx_UT, ConfigIterationsIpcFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ipc.Send_SetOnce(false);
    auto result = h.configIterations(42);
    ASSERT_FALSE(result);
}

TEST_F(KeyDerivationFunctionCtx_UT, DeriveKey_HKDF)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};

    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::HKDF_SHA_256,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = ctx.SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto salt = ctx.AddSalt(kSalt);
    ASSERT_TRUE(salt.HasValue()) << "Error : " << salt.Error().Message();

    auto config = ctx.ConfigIterations(9);
    ASSERT_TRUE(config);

    auto isInit = ctx.Init(kMessage, KeyAlgId::kAes256, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    auto result = ctx.DeriveKey(true, true);
    ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
}

TEST_F(KeyDerivationFunctionCtx_UT, AddSalt_HKDF)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::HKDF_SHA_256,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    auto result = ctx.AddSalt(kSalt);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(KeyDerivationFunctionCtx_UT, AddSalt_HKDF_InvalidInputSize)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::HKDF_SHA_256,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    auto result = ctx.AddSalt(kSaltEmpty);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    ASSERT_FALSE(result.HasValue());
}

TEST_F(KeyDerivationFunctionCtx_UT, AddSalt_AESMP)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::AES_MP,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    auto result = ctx.AddSalt(kSalt);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(KeyDerivationFunctionCtx_UT, AddSalt_AESMP_InvalidInputSize)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::AES_MP,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    auto result = ctx.AddSalt(kSaltEmpty);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    ASSERT_FALSE(result.HasValue());
}

TEST_F(KeyDerivationFunctionCtx_UT, InitWithCtxLabel)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::HKDF_SHA_256,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    const uint8_t ctxLabel[23] = {0};
    auto result = ctx.Init({}, KeyAlgId::kAes192, kAllowDataEncryption, ctxLabel);
    ASSERT_TRUE(result) << result.Error().Message();

    ASSERT_TRUE(bytes::eq(ipcKey.mTargetMem->buffType.inOut_1.data(),
                          ipcKey.mTargetMem->buffType.inOutSz_1,
                          &ctxLabel[0],
                          sizeof(ctxLabel)));
}

TEST_F(KeyDerivationFunctionCtx_UT, InitWithCtxLabelTooBig)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctx{CtxAlgId::HKDF_SHA_256,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcKey.mMock}};

    std::vector<uint8_t> ctxLabel;
    ctxLabel.resize(ipc::MAX_SHM_SIZE + 1);

    auto result = ctx.Init({}, KeyAlgId::kAes192, kAllowDataEncryption, ctxLabel);
    ASSERT_FALSE(result);
}

TEST_F(KeyDerivationFunctionCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyDerivFuncCtx};
    auto ctx = new KeyDerivationFunctionCtxImpl{CtxAlgId::HKDF_SHA_256,
                                                nullptr,
                                                ipc::Connection::Uptr{ipcKey.mMock}};
    ASSERT_TRUE(ctx);
    delete ctx;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
