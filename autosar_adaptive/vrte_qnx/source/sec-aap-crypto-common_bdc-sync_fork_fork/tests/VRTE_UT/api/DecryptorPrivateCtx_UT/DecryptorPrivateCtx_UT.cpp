/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "DecryptorPrivateCtxImpl.hpp"
#include "IpcHelper.hpp"
#include "MockPrivateKey.hpp"
#include "ObjectAllocator.hpp"
#include "entry_point.h"
namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class DecryptorPrivateCtx_UT : public testing::Test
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

TEST_F(DecryptorPrivateCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ctx.MyProvider();

    ASSERT_TRUE(true);
}

TEST_F(DecryptorPrivateCtx_UT, IsInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    bool isInit = ctx.IsInitialized();
    EXPECT_FALSE(isInit);
}

TEST_F(DecryptorPrivateCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    CryptoPrimitiveId::Uptr cryptoPrimitiveId = ctx.GetCryptoPrimitiveId();
    EXPECT_NE(nullptr, cryptoPrimitiveId);
}

TEST_F(DecryptorPrivateCtx_UT, GetCryptoService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    CryptoService::Uptr cryptoService = ctx.GetCryptoService();
    EXPECT_NE(nullptr, cryptoService);
}

TEST_F(DecryptorPrivateCtx_UT, Reset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ara::core::Result<void> result = ctx.Reset();

    ASSERT_TRUE(result.HasValue()) << "Error " << result.Error().Message();
}

TEST_F(DecryptorPrivateCtx_UT, SetKey_Ok)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipcEncr.mMock}};

    CryptoObject::COIdentifier identifier{};
    identifier.mHandleId = 1;

    NiceMock<MockPrivateKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));

    auto result = ctx.SetKey(key);

    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(DecryptorPrivateCtx_UT, SetKey_Fails)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{KeyAlgId::kRsa2048, nullptr, ipc::Connection::Uptr{ipcEncr.mMock}};

    NiceMock<MockPrivateKey> key;

    CryptoObject::COIdentifier identifier{};
    identifier.mHandleId = 1;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));

    ipcEncr.Send_SetOnce(false);

    auto result = ctx.SetKey(key);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "ERROR:" << result.Error().Message();
    ASSERT_FALSE(ctx.IsInitialized());
}

TEST_F(DecryptorPrivateCtx_UT, SetKey_UsageViolation)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyAgreement));

    auto setKeyRes = ctx.SetKey(key);

    ASSERT_FALSE(setKeyRes.HasValue());
    ASSERT_TRUE(setKeyRes.CheckError(CryptoErrc::kUsageViolation))
        << "Error : " << setKeyRes.Error().Message();
    ASSERT_FALSE(ctx.IsInitialized());
}

TEST_F(DecryptorPrivateCtx_UT, ProcessBlock_UninitializedContext)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048, nullptr, ipc::Connection::Uptr{ipc.mMock}};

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
    ASSERT_TRUE(processBlockRes.CheckError(CryptoErrc::kUninitializedContext))
        << "Error : " << processBlockRes.Error().Message();
}

TEST_F(DecryptorPrivateCtx_UT, ProcessBlock_DEC_RSA_2048_InvalidInputSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048, nullptr, ipc::Connection::Uptr{ipc.mMock}};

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

    CryptoObject::COIdentifier identifier{};
    identifier.mHandleId = 1;

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    auto processBlockRes = ctx.ProcessBlock(in);
    ASSERT_FALSE(processBlockRes.HasValue());
    ASSERT_TRUE(processBlockRes.CheckError(CryptoErrc::kInvalidInputSize))
        << "Error : " << processBlockRes.Error().Message();
}

TEST_F(DecryptorPrivateCtx_UT, ProcessBlock_InvalidInputSize_DEC_RSA_2048_PKCS1_v1_5_WithPadding)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048_PKCS1_v1_5,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

    ReadOnlyMemRegion in{};

    CryptoObject::COIdentifier identifier{};
    identifier.mHandleId = 1;

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    auto processBlockRes = ctx.ProcessBlock(in);
    ASSERT_FALSE(processBlockRes.HasValue());
    ASSERT_TRUE(processBlockRes.CheckError(CryptoErrc::kInvalidInputSize))
        << "Error : " << processBlockRes.Error().Message();
}

TEST_F(DecryptorPrivateCtx_UT, ProcessBlock_InvalidInputSize_DEC_RSA_2048_PKCS1_v1_5_WithoutPadding)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::DecryptorPrivateCtx};

    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048_PKCS1_v1_5,
                                nullptr,
                                ipc::Connection::Uptr{ipc.mMock}};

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

    CryptoObject::COIdentifier identifier{};
    identifier.mHandleId = 1;

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();

    auto processBlockRes = ctx.ProcessBlock(in, true);
    ASSERT_FALSE(processBlockRes.HasValue());
    ASSERT_TRUE(processBlockRes.CheckError(CryptoErrc::kInvalidInputSize))
        << "Error : " << processBlockRes.Error().Message();
}

TEST_F(DecryptorPrivateCtx_UT, ProcessBlock_Ok_DEC_RSA_2048)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::DecryptorPrivateCtx};
    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipcEncr.mMock}};

    std::uint8_t message[256] = {0x5c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    CryptoObject::COIdentifier identifier{};
    identifier.mHandleId = 1;

    NiceMock<MockPrivateKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes) << "ERROR:" << setKeyRes.Error().Message();

    ipcEncr.mTargetMem->buffType.inOutSz_2 = 256;
    auto processBlockRes = ctx.ProcessBlock(in);
    ASSERT_TRUE(processBlockRes) << "ERROR:" << processBlockRes.Error().Message();
}

TEST_F(DecryptorPrivateCtx_UT, ProcessBlock_Ok_DEC_RSA_2048_PKCS1_v1_5_WithoutPadding)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::DecryptorPrivateCtx};
    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048_PKCS1_v1_5,
                                nullptr,
                                ipc::Connection::Uptr{ipcEncr.mMock}};

    std::uint8_t message[256] = {0x5c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    CryptoObject::COIdentifier identifier{};
    identifier.mHandleId = 1;

    NiceMock<MockPrivateKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes) << "ERROR:" << setKeyRes.Error().Message();

    ipcEncr.mTargetMem->buffType.inOutSz_2 = 256;
    auto processBlockRes = ctx.ProcessBlock(in, true);
    ASSERT_TRUE(processBlockRes) << "ERROR:" << processBlockRes.Error().Message();
}

TEST_F(DecryptorPrivateCtx_UT, ProcessBlock_Ok_DEC_RSA_2048_PKCS1_v1_5_WithPadding)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::DecryptorPrivateCtx};
    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048_PKCS1_v1_5,
                                nullptr,
                                ipc::Connection::Uptr{ipcEncr.mMock}};

    std::uint8_t message[99] = {0x5c};

    CryptoObject::COIdentifier identifier{};
    identifier.mHandleId = 1;

    ReadOnlyMemRegion in{message, sizeof(message)};

    NiceMock<MockPrivateKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes) << "ERROR:" << setKeyRes.Error().Message();

    ipcEncr.mTargetMem->buffType.inOutSz_2 = 256;
    auto processBlockRes = ctx.ProcessBlock(in);
    ASSERT_TRUE(processBlockRes) << "ERROR:" << processBlockRes.Error().Message();
}

TEST_F(DecryptorPrivateCtx_UT, ProcessBlock_InvalidAlgId)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::DecryptorPrivateCtx};
    DecryptorPrivateCtxImpl ctx{CtxAlgId::kCtxAlgIdEnd,
                                nullptr,
                                ipc::Connection::Uptr{ipcEncr.mMock}};

    std::uint8_t message[256] = {0x5c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    CryptoObject::COIdentifier identifier{};
    identifier.mHandleId = 1;

    NiceMock<MockPrivateKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes) << "ERROR:" << setKeyRes.Error().Message();

    // ipcEncr.mTargetMem->buffType.inOutSz_2 = 256;
    auto processBlockRes = ctx.ProcessBlock(in);
    ASSERT_FALSE(processBlockRes) << "ERROR:" << processBlockRes.Error().Message();
}

TEST_F(DecryptorPrivateCtx_UT, ProcessBlock_SendFails)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::DecryptorPrivateCtx};
    DecryptorPrivateCtxImpl ctx{CtxAlgId::DEC_RSA_2048,
                                nullptr,
                                ipc::Connection::Uptr{ipcEncr.mMock}};

    std::uint8_t message[256] = {0x5c};

    ReadOnlyMemRegion in{message, sizeof(message)};

    CryptoObject::COIdentifier identifier{};
    identifier.mHandleId = 1;

    NiceMock<MockPrivateKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));

    auto setKeyRes = ctx.SetKey(key);
    ASSERT_TRUE(setKeyRes) << "ERROR:" << setKeyRes.Error().Message();

    ipcEncr.Send_SetOnce(false);

    auto processBlockRes = ctx.ProcessBlock(in);
    ASSERT_FALSE(processBlockRes.HasValue());
    ASSERT_TRUE(processBlockRes.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << processBlockRes.Error().Message();
}

TEST_F(DecryptorPrivateCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipcEncr{ipc::CtxID::DecryptorPrivateCtx};
    auto ctx = new DecryptorPrivateCtxImpl{CtxAlgId::DEC_RSA_2048,
                                           nullptr,
                                           ipc::Connection::Uptr{ipcEncr.mMock}};
    ASSERT_TRUE(ctx);
    delete ctx;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
