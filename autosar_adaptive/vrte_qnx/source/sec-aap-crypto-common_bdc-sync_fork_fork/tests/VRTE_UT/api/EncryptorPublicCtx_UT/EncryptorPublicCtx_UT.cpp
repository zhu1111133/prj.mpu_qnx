/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "Connection.hpp"
#include "EncryptorPublicCtxImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "IpcHelper.hpp"
#include "MockPublicKey.hpp"
#include "MockRestrictedUseObject.hpp"
#include "MockSecretSeed.hpp"
#include "MockSignature.hpp"
#include "ObjectAllocator.hpp"
#include "base_id_types.h"
#include "cryobj/crypto_primitive_id.h"
#include "mem_region.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace api::utils;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class EncryptorPublicCtx_UT : public testing::Test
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

TEST_F(EncryptorPublicCtx_UT, GetCryptoService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::EncryptorPublicCtx};

    EncryptorPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    CryptoService::Uptr bService = ctx.GetCryptoService();
    EXPECT_NE(nullptr, bService);
}

TEST_F(EncryptorPublicCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::EncryptorPublicCtx};

    EncryptorPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_NE(nullptr, ctx.GetCryptoPrimitiveId());
}

TEST_F(EncryptorPublicCtx_UT, IsInitialized)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    EncryptorPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcEncr.mMock}};

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key);

    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(EncryptorPublicCtx_UT, SetKey_OK)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};

    EncryptorPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcEncr.mMock}};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    auto result = ctx.SetKey(key);

    ASSERT_TRUE(result.HasValue()) << "ERROR:" << result.Error().Message();

    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(EncryptorPublicCtx_UT, SetKey_Fails)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};

    EncryptorPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcEncr.mMock}};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    ipcEncr.Send_SetOnce(false);

    auto result = ctx.SetKey(key);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "ERROR:" << result.Error().Message();
    ASSERT_FALSE(ctx.IsInitialized());
}

/*

TEST_F(EncryptorPublicCtxImpl, SetKey_IncompatibleObj)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};

    EncryptorPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcEncr.mMock}};

    CryptoObject::COIdentifier identifier{};

    identifier.mCOType = CryptoObjectType::kPrivateKey;

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));

    auto result = ctx.SetKey(key);

    ASSERT_FALSE(result.HasValue());

    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleObject))
        << result.Error().Value() << ": " << result.Error().Message();

    EXPECT_FALSE(ctx.IsInitialized());
}
*/

TEST_F(EncryptorPublicCtx_UT, SetKey_UsageViolation)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};

    EncryptorPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcEncr.mMock}};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation))
        << result.Error().Value() << ": " << result.Error().Message();

    ASSERT_FALSE(ctx.IsInitialized());
}

TEST_F(EncryptorPublicCtx_UT, SetKey_kEncrypt)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};

    EncryptorPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcEncr.mMock}};

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key);

    ASSERT_TRUE(ctx.IsInitialized());

    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
}

TEST_F(EncryptorPublicCtx_UT, Reset)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    EncryptorPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcEncr.mMock}};

    auto result = ctx.Reset();

    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
}

TEST_F(EncryptorPublicCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    EncryptorPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcEncr.mMock}};

    ctx.MyProvider();

    ASSERT_TRUE(true);
}
TEST_F(EncryptorPublicCtx_UT, ProcessBlock_UnitializedCtx)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    EncryptorPublicCtxImpl ctx{CtxAlgId::ENC_RSA_2048,
                               nullptr,
                               ipc::Connection::Uptr{ipcEncr.mMock}};

    std::uint8_t message[16] = {0x5c,
                                0x33,
                                0x7d,
                                0xe5,
                                0xca,
                                0xf3,
                                0x5d,
                                0x18,
                                0xed,
                                0x90,
                                0xb5,
                                0xcd,
                                0xdf,
                                0xce,
                                0x00,
                                0x1c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    auto processBlockRes = ctx.ProcessBlock(in);

    ASSERT_FALSE(processBlockRes.HasValue());

    ASSERT_FALSE(processBlockRes.HasValue());
    ASSERT_TRUE(ctx.ProcessBlock(in).CheckError(CryptoErrorDomain::Errc::kUninitializedContext))
        << "Error : " << processBlockRes.Error().Message();
}

TEST_F(EncryptorPublicCtx_UT, ProcessBlock_InvalidInputSize_ENC_RSA_2048)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    EncryptorPublicCtxImpl ctx{CtxAlgId::ENC_RSA_2048,
                               nullptr,
                               ipc::Connection::Uptr{ipcEncr.mMock}};

    ReadOnlyMemRegion in{};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes) << "ERROR:" << setKeyRes.Error().Message();

    auto processBlockRes = ctx.ProcessBlock(in);
    ASSERT_TRUE(processBlockRes.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(EncryptorPublicCtx_UT, ProcessBlock_InvalidInputSize_ENC_RSA_2048_PKCS1_v1_5_WithPadding)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    EncryptorPublicCtxImpl ctx{CtxAlgId::ENC_RSA_2048_PKCS1_v1_5,
                               nullptr,
                               ipc::Connection::Uptr{ipcEncr.mMock}};

    ReadOnlyMemRegion in{};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes) << "ERROR:" << setKeyRes.Error().Message();

    auto processBlockRes = ctx.ProcessBlock(in);
    ASSERT_TRUE(processBlockRes.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(EncryptorPublicCtx_UT, ProcessBlock_Ok_ENC_RSA_2048)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    EncryptorPublicCtxImpl ctx{CtxAlgId::ENC_RSA_2048,
                               nullptr,
                               ipc::Connection::Uptr{ipcEncr.mMock}};

    std::uint8_t message[256] = {0x5c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes) << "ERROR:" << setKeyRes.Error().Message();

    ipcEncr.mTargetMem->buffType.inOutSz_2 = 256;
    auto processBlockRes = ctx.ProcessBlock(in);
    ASSERT_TRUE(processBlockRes) << "ERROR:" << processBlockRes.Error().Message();
}

TEST_F(EncryptorPublicCtx_UT, ProcessBlock_Ok_ENC_RSA_2048_PKCS1_v1_5_WithoutPadding)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    EncryptorPublicCtxImpl ctx{CtxAlgId::ENC_RSA_2048_PKCS1_v1_5,
                               nullptr,
                               ipc::Connection::Uptr{ipcEncr.mMock}};

    std::uint8_t message[256] = {0x5c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes) << "ERROR:" << setKeyRes.Error().Message();

    ipcEncr.mTargetMem->buffType.inOutSz_2 = 256;
    auto processBlockRes = ctx.ProcessBlock(in, true);
    ASSERT_TRUE(processBlockRes) << "ERROR:" << processBlockRes.Error().Message();
}

TEST_F(EncryptorPublicCtx_UT, ProcessBlock_Ok_ENC_RSA_2048_PKCS1_v1_5_WithPadding)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    EncryptorPublicCtxImpl ctx{CtxAlgId::ENC_RSA_2048_PKCS1_v1_5,
                               nullptr,
                               ipc::Connection::Uptr{ipcEncr.mMock}};

    std::uint8_t message[99] = {0x5c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes) << "ERROR:" << setKeyRes.Error().Message();

    ipcEncr.mTargetMem->buffType.inOutSz_2 = 256;
    auto processBlockRes = ctx.ProcessBlock(in);
    ASSERT_TRUE(processBlockRes) << "ERROR:" << processBlockRes.Error().Message();
}

TEST_F(EncryptorPublicCtx_UT, ProcessBlock_SendFail)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    EncryptorPublicCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcEncr.mMock}};

    std::uint8_t message[16] = {0x5c,
                                0x33,
                                0x7d,
                                0xe5,
                                0xca,
                                0xf3,
                                0x5d,
                                0x18,
                                0xed,
                                0x90,
                                0xb5,
                                0xcd,
                                0xdf,
                                0xce,
                                0x00,
                                0x1c};

    ReadOnlyMemRegion in{message, sizeof(message)};
    NiceMock<MockPublicKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes) << "ERROR:" << setKeyRes.Error().Message();

    ipcEncr.Send_SetOnce(false);
    auto processBlockRes = ctx.ProcessBlock(in);
    ASSERT_FALSE(processBlockRes.HasValue());
    ASSERT_TRUE(processBlockRes.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << processBlockRes.Error().Message();
}

TEST_F(EncryptorPublicCtx_UT, ProcessBlocksMemCopyFails)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    EncryptorDecryptorCtxHandler h{ipc::Connection::Uptr{ipcEncr.mMock}};

    // fail first memcpy
    auto res = h.ProcessBlock({}, false);
    ASSERT_FALSE(res);

    // fail second memcpy
    ipcEncr.mTargetMem->buffType.inOutSz_2 = 0;
    res = h.ProcessBlock(std::array<uint8_t, 2>{1, 2}, false);
    ASSERT_FALSE(res);
}

TEST_F(EncryptorPublicCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::EncryptorPublicCtx};
    auto ctx = new EncryptorPublicCtxImpl{KeyAlgId::kRsa2048,
                                          nullptr,
                                          ipc::Connection::Uptr{ipcEncr.mMock}};

    ASSERT_TRUE(ctx);
    delete ctx;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
