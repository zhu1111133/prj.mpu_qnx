/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "AuthCipherCtxImpl.hpp"
#include "BlockServiceImpl.hpp"
#include "CryptoProviderImpl.hpp"
#include "IpcHelper.hpp"
#include "MockCryptoProvider.hpp"
#include "MockRestrictedUseObject.hpp"
#include "MockSecretSeed.hpp"
#include "MockSignature.hpp"
#include "MockSymmetricKey.hpp"
#include "ObjectAllocator.hpp"
#include "ara/crypto/common/entry_point.h"
#include <unordered_map>

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
using namespace api::utils;

namespace
{
const std::vector<std::uint8_t> kPlainText{
    0xc3,
    0xb3,
    0xc4,
    0x1f,
    0x11,
    0x3a,
    0x31,
    0xb7,
    0x3d,
    0x9a,
    0x5c,
    0xd4,
    0x32,
    0x10,
    0x30,
    0x69,
};

const std::vector<std::uint8_t> kIv{
    0xb3,
    0xd8,
    0xcc,
    0x01,
    0x7c,
    0xbb,
    0x89,
    0xb3,
    0x9e,
    0x0f,
    0x67,
    0xe2,
};

const std::vector<std::uint8_t> kIvEmpty{};
std::vector<std::uint8_t> kEmpty(16);

const std::vector<std::uint8_t> kAuthenData{
    0x24,
    0x82,
    0x56,
    0x02,
    0xbd,
    0x12,
    0xa9,
    0x84,
    0xe0,
    0x09,
    0x2d,
    0x3e,
    0x44,
    0x8e,
    0xda,
    0x5f,
};

} // namespace

class AuthCipherCtx_UT : public testing::Test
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

TEST_F(AuthCipherCtx_UT, GetDigestService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    ASSERT_TRUE(ctx.GetDigestService());
}

TEST_F(AuthCipherCtx_UT, GetMaxAssociatedDataSize)
{
    std::unordered_map<CryptoAlgId, size_t> inputs{
        {CtxAlgId::GCM_AES_128, 16},
        {CtxAlgId::GCM_AES_192, 24},
        {CtxAlgId::GCM_AES_256, 32},
        {CtxAlgId::RSASSA_PSS_RSA_2048, 0},
    };
    for (const auto& input: inputs)
    {
        ipc::ut::IpcHelper ipc{ipc::CtxID::AuthCipherCtx};
        AuthCipherCtxImpl ctx{input.first, nullptr, ipc::Connection::Uptr{ipc.mMock}};
        ASSERT_EQ(ctx.GetMaxAssociatedDataSize(), input.second);
    }
}

TEST_F(AuthCipherCtx_UT, GetTransformation)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto res = ctx.GetTransformation();
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUninitializedContext)) << res.Error().Message();

    ASSERT_TRUE(ctx.SetKey(key, CryptoTransform::kEncrypt));

    res = ctx.GetTransformation();
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_EQ(CryptoTransform::kEncrypt, *res);
}

TEST_F(AuthCipherCtx_UT, SetKey_kEncrypt)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto res = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, SetKey_kDecrypt)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto res = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, SetKey_Invalid_CryptoTransform)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto res = ctx.SetKey(key, CryptoTransform::kMacGenerate);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument));
    ASSERT_FALSE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, SetKey_InvalidKeyAllowedUsage)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyAgreement));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto res = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUsageViolation));
    ASSERT_FALSE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, SetKey_WrongKeyAlgId)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes192)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleObject)) << result.Error().Message();

    EXPECT_FALSE(ctx.IsInitialized());
}

TEST_F(AuthCipherCtx_UT, SetKey_IpcFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    ipcAuth.Send_SetOnce(false);

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto res = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, Start_Ok)
{
    ipc::ut::IpcHelper ipcIV{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctxIV{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcIV.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto keySet = ctxIV.SetKey(key, CryptoTransform::kEncrypt);
    EXPECT_TRUE(ctxIV.IsInitialized()) << "Error : " << keySet.Error().Message();

    auto isStarted = ctxIV.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();
}

TEST_F(AuthCipherCtx_UT, Start_UninitializedContext)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));

    auto isStarted = ctx.Start(kIv);
    ASSERT_FALSE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.CheckError(CryptoErrc::kUninitializedContext));
}

TEST_F(AuthCipherCtx_UT, Start_IV_NotProvided)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto keySet = ctx.SetKey(key, CryptoTransform::kEncrypt);
    EXPECT_TRUE(ctx.IsInitialized()) << "Error : " << keySet.Error().Message();

    auto isStarted = ctx.Start();
    ASSERT_FALSE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(isStarted.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST_F(AuthCipherCtx_UT, StartIpcFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    ASSERT_TRUE(ctx.SetKey(key, CryptoTransform::kEncrypt));

    ipcAuth.Send_SetOnce(false);
    auto isStarted = ctx.Start(kIv);
    ASSERT_TRUE(isStarted.CheckError(CryptoErrc::kRuntimeFault))
        << "Error : " << isStarted.Error().Message();
}

TEST_F(AuthCipherCtx_UT, StartWithSecretSeed)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    // kUninitializedContext
    {
        NiceMock<MockSecretSeed> seed;

        auto res = ctx.Start(seed);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(CryptoErrc::kUninitializedContext)) << res.Error().Message();
    }

    // set key
    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));
    {
        auto res = ctx.SetKey(key, CryptoTransform::kEncrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // kUsageViolation
    {
        NiceMock<MockSecretSeed> seed;
        EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(13));
        EXPECT_CALL(seed, GetAllowedUsage).WillRepeatedly(Return(kAllowDerivedSignature));

        ASSERT_TRUE(ctx.SetKey(key, CryptoTransform::kEncrypt));

        auto res = ctx.Start(seed);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(CryptoErrc::kUsageViolation)) << res.Error().Message();
    }

    // IV is needed but no one was provided
    {
        NiceMock<MockSecretSeed> seed;
        EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(0));

        auto res = ctx.Start(seed);
        ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidInputSize)) << res.Error().Message();
    }

    // ok
    {
        NiceMock<MockSecretSeed> seed;
        EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(13));
        EXPECT_CALL(seed, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));

        auto res = ctx.Start(seed);
        ASSERT_TRUE(ctx.GetDigestService()->IsStarted());
        ASSERT_TRUE(res.HasValue()) << res.Error().Message();
    }
}

TEST_F(AuthCipherCtx_UT, StartWithSecretSeed_GetPayloadSizeIs0)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    // set key
    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));
    {
        auto res = ctx.SetKey(key, CryptoTransform::kEncrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    // isIvNeeded is false and GetPayloadSize is 0
    {
        NiceMock<MockSecretSeed> seed;
        // EXPECT_CALL(seed, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));
        EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(0));

        auto res = ctx.Start(seed);
        ASSERT_FALSE(ctx.GetDigestService()->IsStarted());
        ASSERT_FALSE(res.HasValue()) << res.Error().Message();
    }
}

TEST_F(AuthCipherCtx_UT, StartWithSecretSeed_IV_AboveBoundary)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    // set key
    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));
    {
        auto res = ctx.SetKey(key, CryptoTransform::kEncrypt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    std::uint64_t sizeMax = std::numeric_limits<size_t>::max();
    NiceMock<MockSecretSeed> seed{};
    EXPECT_CALL(seed, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));
    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(sizeMax));

    auto res = ctx.Start(seed);
    ASSERT_TRUE(
        res.CheckError(CryptoErrc::kAboveBoundary)); //<< "Error : " << res.Error().Message();
    ASSERT_FALSE(ctx.GetDigestService()->IsStarted());
}

TEST_F(AuthCipherCtx_UT, StartWithSecretSeed_IpcFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit) << isInit.Error().Message();

    NiceMock<MockSecretSeed> seed;
    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(13));
    EXPECT_CALL(seed, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));

    ipcAuth.Send_SetOnce(false);

    auto res = ctx.Start(seed);
    ASSERT_FALSE(ctx.GetDigestService()->IsStarted());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, StartWithSecretSeed_kUnsupported)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit) << isInit.Error().Message();

    NiceMock<MockSecretSeed> seed;
    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(13));

    auto result = ctx.Start(seed);
    ASSERT_FALSE(ctx.GetDigestService()->IsStarted());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnsupported))
        << "Error : " << result.Error().Message();

    auto res = ctx.Start(kIv);
    ASSERT_FALSE(ctx.GetDigestService()->IsStarted());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupported)) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, StartWithSecretSeed_IVNotNeeded_NotEmpty)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::CTR_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit) << isInit.Error().Message();

    NiceMock<MockSecretSeed> seed;
    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(0));

    auto result = ctx.Start(seed);
    ASSERT_FALSE(ctx.GetDigestService()->IsStarted());
    ASSERT_FALSE(result) << "Error : " << result.Error().Message();

    auto res = ctx.Start(kIvEmpty);
    ASSERT_FALSE(ctx.GetDigestService()->IsStarted());
    ASSERT_FALSE(res) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, UpdateAssociatedDataRUObject)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    NiceMock<MockRestrictedUseObject> mockRUO;

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    auto resUpdate = ctx.UpdateAssociatedData(mockRUO);
    EXPECT_FALSE(resUpdate.HasValue()) << "Error : " << resUpdate.Error().Message();
    ASSERT_TRUE(resUpdate.CheckError(CryptoErrc::kProcessingNotStarted));

    auto isStarted = ctx.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    resUpdate = ctx.UpdateAssociatedData(mockRUO);
    EXPECT_TRUE(resUpdate.HasValue()) << "Error : " << resUpdate.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    auto processData = ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);

    ASSERT_TRUE(processData.HasValue()) << "Error : " << processData.Error().Message();

    resUpdate = ctx.UpdateAssociatedData(mockRUO);
    EXPECT_TRUE(resUpdate.CheckError(CryptoErrc::kInvalidUsageOrder));
}

TEST_F(AuthCipherCtx_UT, UpdateAssociatedDataRUObjectIpcFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    ctx.SetKey(key, CryptoTransform::kEncrypt);

    auto isStarted = ctx.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error" << isStarted.Error().Message();

    ipcAuth.Send_SetOnce(false);

    NiceMock<MockRestrictedUseObject> mockRUO;

    auto res = ctx.UpdateAssociatedData(mockRUO);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(AuthCipherCtx_UT, UpdateAssociatedDataROMR)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();
    EXPECT_TRUE(ctx.IsInitialized());

    auto res = ctx.UpdateAssociatedData(kAuthenData);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kProcessingNotStarted));

    auto isStarted = ctx.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    res = ctx.UpdateAssociatedData(kAuthenData);
    EXPECT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    auto resProcess = ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);
    ASSERT_TRUE(resProcess.HasValue()) << "Error : " << resProcess.Error().Message();

    auto errRes = ctx.UpdateAssociatedData(kAuthenData);
    EXPECT_FALSE(errRes);
    ASSERT_TRUE(errRes.CheckError(CryptoErrc::kInvalidUsageOrder)) << errRes.Error().Message();
}

TEST_F(AuthCipherCtx_UT, UpdateAssociatedDataROMRIpcFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    ASSERT_TRUE(ctx.SetKey(key, CryptoTransform::kEncrypt));

    auto isStarted = ctx.Start(kIv);

    ASSERT_TRUE(isStarted.HasValue()) << "Error" << isStarted.Error().Message();

    ipcAuth.Send_SetOnce(false);

    auto res = ctx.UpdateAssociatedData(kAuthenData);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(AuthCipherCtx_UT, UpdateAssociatedDataROMRMemCopyFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxHandler h{ipc::Connection::Uptr{ipcAuth.mMock}};

    auto res = h.Update(ReadOnlyMemRegion{});
    ASSERT_FALSE(res.HasValue());
}

TEST_F(AuthCipherCtx_UT, UpdateAssociatedDataInt)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    std::uint8_t in{16};

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();
    EXPECT_TRUE(ctx.IsInitialized());

    auto resUpdate = ctx.UpdateAssociatedData(in);
    ASSERT_FALSE(resUpdate.HasValue()) << "Error : " << resUpdate.Error().Message();
    ASSERT_TRUE(resUpdate.CheckError(CryptoErrc::kProcessingNotStarted));

    auto isStarted = ctx.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    resUpdate = ctx.UpdateAssociatedData(in);
    ASSERT_TRUE(resUpdate.HasValue()) << "Error : " << resUpdate.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    auto resProcess = ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);
    ASSERT_TRUE(resProcess.HasValue());

    auto resErr = ctx.UpdateAssociatedData(in);
    EXPECT_FALSE(resErr.HasValue());
    ASSERT_TRUE(resErr.CheckError(CryptoErrc::kInvalidUsageOrder))
        << resErr.Error().Value() << resErr.Error().Message();
}

TEST_F(AuthCipherCtx_UT, UpdateAssociatedDataIntIpcFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    ASSERT_TRUE(ctx.SetKey(key, CryptoTransform::kEncrypt));

    auto isStarted = ctx.Start(kIv);

    ASSERT_TRUE(isStarted.HasValue()) << "Error" << isStarted.Error().Message();

    ipcAuth.Send_SetOnce(false);

    auto res = ctx.UpdateAssociatedData(42);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(AuthCipherCtx_UT, ProcessEncryptConfidentialDataRoMR_OK)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    auto isStarted = ctx.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    EXPECT_TRUE(ctx.IsInitialized());
    EXPECT_TRUE(ctx.GetDigestService()->IsStarted());

    auto isUpdated = ctx.UpdateAssociatedData(kAuthenData);
    ASSERT_TRUE(isUpdated.HasValue()) << "Error : " << isUpdated.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    auto res = ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);
    EXPECT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessEncryptConfidentialData_Failed)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    auto isStarted = ctx.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    EXPECT_TRUE(ctx.IsInitialized());
    EXPECT_TRUE(ctx.GetDigestService()->IsStarted());

    auto isUpdated = ctx.UpdateAssociatedData(kAuthenData);
    ASSERT_TRUE(isUpdated.HasValue()) << "Error : " << isUpdated.Error().Message();

    ipcAuth.Send_SetOnce(false);

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    auto res = ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(AuthCipherCtx_UT, ProcessEncryptConfidentialDataRoMR_ProcessingNotStarted)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    EXPECT_TRUE(ctx.IsInitialized());

    auto res = ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);
    ASSERT_FALSE(res.HasValue()) << "Error : " << res.Error().Message();
    ASSERT_TRUE(res.CheckError(CryptoErrc::kProcessingNotStarted));
}

TEST_F(AuthCipherCtx_UT, ProcessDecryptConfidentialDataRoMR_Ok)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    const std::uint8_t tagExpected[16] = {
        0x00,
        0x32,
        0xa1,
        0xdc,
        0x85,
        0xf1,
        0xc9,
        0x78,
        0x69,
        0x25,
        0xa2,
        0xe7,
        0x1d,
        0x82,
        0x72,
        0xdd,
    };

    ReadOnlyMemRegion tagOut(tagExpected, sizeof(tagExpected));

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    auto isStarted = ctx.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    auto isUpdated = ctx.UpdateAssociatedData(kAuthenData);
    ASSERT_TRUE(isUpdated.HasValue()) << "Error : " << isUpdated.Error().Message();

    auto res = ctx.ProcessConfidentialData(kPlainText, tagOut);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessDecryptConfidentialData_Failed)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    const std::uint8_t tagExpected[16] = {
        0x00,
        0x32,
        0xa1,
        0xdc,
        0x85,
        0xf1,
        0xc9,
        0x78,
        0x69,
        0x25,
        0xa2,
        0xe7,
        0x1d,
        0x82,
        0x72,
        0xdd,
    };

    ReadOnlyMemRegion tagOut(tagExpected, sizeof(tagExpected));

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    auto isStarted = ctx.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    auto isUpdated = ctx.UpdateAssociatedData(kAuthenData);
    ASSERT_TRUE(isUpdated.HasValue()) << "Error : " << isUpdated.Error().Message();

    ipcAuth.Send_SetOnce(false);

    auto res = ctx.ProcessConfidentialData(kPlainText, tagOut);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessDecryptConfidentialDataExpectedTah_Nok)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    const std::uint8_t tagExpected[12] =
        {0x00, 0x32, 0xa1, 0xdc, 0x85, 0xf1, 0xc9, 0x78, 0x69, 0x25, 0xa2, 0xe7};

    ReadOnlyMemRegion tagOut(tagExpected, sizeof(tagExpected));

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    auto isStarted = ctx.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    auto isUpdated = ctx.UpdateAssociatedData(kAuthenData);
    ASSERT_TRUE(isUpdated.HasValue()) << "Error : " << isUpdated.Error().Message();

    std::uint8_t plainText[12] =
        {0x00, 0x32, 0xa1, 0xdc, 0x85, 0xf1, 0xc9, 0x78, 0x69, 0x25, 0xa2, 0xe7};

    ReadOnlyMemRegion plainTextMemRegion(plainText, sizeof(plainText));
    ReadWriteMemRegion plainTextRW(plainText, sizeof(plainText));

    auto resNullTag = ctx.ProcessConfidentialData(plainTextMemRegion, core::nullopt);
    ASSERT_FALSE(resNullTag.HasValue());
    ASSERT_TRUE(resNullTag.CheckError(CryptoErrc::kInvalidArgument));

    auto res = ctx.ProcessConfidentialData(plainTextRW, tagOut);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidInputSize));

    auto resRoMR = ctx.ProcessConfidentialData(plainTextMemRegion, tagOut);
    ASSERT_FALSE(resRoMR.HasValue());
    ASSERT_TRUE(resRoMR.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST_F(AuthCipherCtx_UT, ProcessDecryptConfidentialDataRoMR_ProcessingNotStarted)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    EXPECT_TRUE(ctx.IsInitialized());

    auto res = ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);
    ASSERT_FALSE(res.HasValue()) << "Error : " << res.Error().Message();
    ASSERT_TRUE(res.CheckError(CryptoErrc::kProcessingNotStarted));
}

TEST_F(AuthCipherCtx_UT, ProcessEncryptConfidentialDataReadWriteMemRegion_OK)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctxAuth{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctxAuth.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    auto isStarted = ctxAuth.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    auto isUpdated = ctxAuth.UpdateAssociatedData(kAuthenData);
    ASSERT_TRUE(isUpdated.HasValue()) << "Error : " << isUpdated.Error().Message();

    uint8_t plaintext[16]{1};
    ReadWriteMemRegion plaintextMem{plaintext, sizeof(plaintext)};

    ipcAuth.mTargetMem->buffType.inOutSz_2 = plaintextMem.size();
    ipcAuth.mTargetMem->ErrorCode = CryptoErrc::kNoError;
    auto res = ctxAuth.ProcessConfidentialData(plaintextMem, ara::core::nullopt);
    EXPECT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessEncryptConfidentialDataReadWriteMemRegion_Failed)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctxAuth{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctxAuth.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    auto isStarted = ctxAuth.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    auto isUpdated = ctxAuth.UpdateAssociatedData(kAuthenData);
    ASSERT_TRUE(isUpdated.HasValue()) << "Error : " << isUpdated.Error().Message();

    uint8_t plaintext[16]{0};
    ReadWriteMemRegion plaintextMem{plaintext, sizeof(plaintext)};

    ipcAuth.mTargetMem->buffType.inOutSz_2 = plaintextMem.size();

    ipcAuth.Send_SetOnce(false);

    auto res = ctxAuth.ProcessConfidentialData(plaintextMem, ara::core::nullopt);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessEncryptConfidentialDataReadWriteMemRegion_ProcessingNotStarted)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    EXPECT_TRUE(ctx.IsInitialized());

    uint8_t plaintext[16]{0};
    ReadWriteMemRegion plaintextMem{plaintext, sizeof(plaintext)};

    auto res = ctx.ProcessConfidentialData(plaintextMem, ara::core::nullopt);
    ASSERT_FALSE(res.HasValue()) << "Error : " << res.Error().Message();
    ASSERT_TRUE(res.CheckError(CryptoErrc::kProcessingNotStarted));
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_Encrypt)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    ipcAuth.mTargetMem->buffType.inOutSz_4 = 16;
    std::uint8_t outBuff[32];
    ReadWriteMemRegion output{outBuff, sizeof(outBuff)};

    auto res = ctx.ProcessSingleShot(kPlainText, output, kEmpty, kAuthenData, kIv);
    EXPECT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_Encrypt_Not_Init)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};


    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    ipcAuth.mTargetMem->buffType.inOutSz_4 = 16;
    std::uint8_t outBuff[32];
    ReadWriteMemRegion output{outBuff, sizeof(outBuff)};

    auto res = ctx.ProcessSingleShot(kPlainText, output, kEmpty, kAuthenData, kIv);
    EXPECT_FALSE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_Encrypt_NoAssociatedData)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    ipcAuth.mTargetMem->buffType.inOutSz_4 = 16;
    std::uint8_t outBuff[32];
    ReadWriteMemRegion output{outBuff, sizeof(outBuff)};
    ReadOnlyMemRegion emptyData{};

    auto res = ctx.ProcessSingleShot(kPlainText, output, kEmpty, emptyData, kIv);
    EXPECT_TRUE(res.HasValue());
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_Encrypt_CopyTag_Fails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};
    AuthCipherCtxHandler handler{ipc::Connection::Uptr{ipcAuth.mMock}};

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    ipcAuth.mTargetMem->buffType.inOutSz_4 = 0;

    std::uint8_t outBuff[32];
    ReadWriteMemRegion output{outBuff, sizeof(outBuff)};

    auto res = handler.ProcessSingleShotEnc(kPlainText, output, kAuthenData, {}, kIv);
    EXPECT_FALSE(res.HasValue());
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_Encrypt_AssociatedData_FailsCopy)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = 0;
    ipcAuth.mTargetMem->buffType.inOutSz_4 = 16;
    std::uint8_t outBuff[32];
    ReadWriteMemRegion output{outBuff, sizeof(outBuff)};
    std::vector<uint8_t> oversizeAssociatedData(ara::crypto::ipc::MAX_SHM_SIZE + 1);

    auto res = ctx.ProcessSingleShot(kPlainText, output, kEmpty, oversizeAssociatedData, kIv);
    EXPECT_FALSE(res.HasValue());
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_EncFailtoCopyTag)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    // std::uint8_t tag[16];

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    ipcAuth.mTargetMem->buffType.inOutSz_4 = 0;
    auto res = ctx.ProcessSingleShot(kPlainText, kEmpty, {}, kAuthenData, kIv);
    ASSERT_FALSE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_EncCopyOutput_tagHasValue)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    std::array<uint8_t, 16> output{};
    std::vector<std::uint8_t> tag(16);

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    ipcAuth.mTargetMem->buffType.inOutSz_4 = output.size();
    ReadWriteMemRegion tagOut(tag.data(), tag.size());
    ReadWriteMemRegion out(output.data(), output.size());
    auto res = ctx.ProcessSingleShot(kPlainText, out, kEmpty, tagOut, kIv);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_EncryptIVhasnovalue)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    auto res = ctx.ProcessSingleShot(kPlainText, kEmpty, kEmpty, kAuthenData, ara::core::nullopt);
    ASSERT_FALSE(res.HasValue()) << "Error : " << res.Error().Message();
    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kMissingArgument));
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_Encrypt_IVhasvalue_empty)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    auto res = ctx.ProcessSingleShot(kPlainText, kEmpty, kEmpty, kAuthenData, kIvEmpty);
    ASSERT_FALSE(res.HasValue()) << "Error : " << res.Error().Message();
    ASSERT_TRUE(res.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_Decrypt_IVhasvalue_WrongSize)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    std::uint8_t tagExpected[12] =
        {0x00, 0x32, 0xa1, 0xdc, 0x85, 0xf1, 0xc9, 0x78, 0x69, 0x25, 0xa2, 0xe7};

    ReadWriteMemRegion tagOut(tagExpected, sizeof(tagExpected));
    auto res = ctx.ProcessSingleShot(kPlainText, kEmpty, tagOut, kAuthenData, kIvEmpty);
    ASSERT_FALSE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_Decrypt_IVhasvalue_Ok)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    std::uint8_t tagExpected[16] = {
        0x00,
        0x32,
        0xa1,
        0xdc,
        0x85,
        0xf1,
        0xc9,
        0x78,
        0x69,
        0x25,
        0xa2,
        0xe7,
        0x1d,
        0x82,
        0x72,
        0xdd,
    };

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();

    ReadWriteMemRegion tagOut(tagExpected, sizeof(tagExpected));
    auto res = ctx.ProcessSingleShot(kPlainText, kEmpty, tagOut, kAuthenData, kIv);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_Decrypt_NoAssocData_Ok)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    std::uint8_t tagExpected[16] = {
        0x00,
        0x32,
        0xa1,
        0xdc,
        0x85,
        0xf1,
        0xc9,
        0x78,
        0x69,
        0x25,
        0xa2,
        0xe7,
        0x1d,
        0x82,
        0x72,
        0xdd,
    };

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();

    ReadWriteMemRegion tagOut(tagExpected, sizeof(tagExpected));
    auto res = ctx.ProcessSingleShot(kPlainText, {}, tagOut, kAuthenData, kIv);
    ASSERT_FALSE(res.HasValue());
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_Decrypt_NoAssocData_NOk)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    std::uint8_t tagExpected[16] = {
        0x00,
        0x32,
        0xa1,
        0xdc,
        0x85,
        0xf1,
        0xc9,
        0x78,
        0x69,
        0x25,
        0xa2,
        0xe7,
        0x1d,
        0x82,
        0x72,
        0xdd,
    };

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();

    ReadWriteMemRegion tagOut(tagExpected, sizeof(tagExpected));
    auto res = ctx.ProcessSingleShot(kPlainText, {}, {}, tagOut, kIv);
    ASSERT_FALSE(res.HasValue());
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_DecryptAssocData_FailedCopy)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    std::uint8_t tagExpected[16] = {
        0x00,
        0x32,
        0xa1,
        0xdc,
        0x85,
        0xf1,
        0xc9,
        0x78,
        0x69,
        0x25,
        0xa2,
        0xe7,
        0x1d,
        0x82,
        0x72,
        0xdd,
    };

    ipcAuth.mTargetMem->buffType.inOutSz_2 = 0;

    ReadWriteMemRegion tagOut(tagExpected, sizeof(tagExpected));
    std::vector<uint8_t> oversizeAssociatedData(ara::crypto::ipc::MAX_SHM_SIZE + 1);
    auto res = ctx.ProcessSingleShot(kPlainText, kEmpty, tagOut, oversizeAssociatedData, kIv);
    ASSERT_FALSE(res.HasValue());
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_DecryptFailed_ReqNotSent)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    std::uint8_t tagExpected[16] = {
        0x00,
        0x32,
        0xa1,
        0xdc,
        0x85,
        0xf1,
        0xc9,
        0x78,
        0x69,
        0x25,
        0xa2,
        0xe7,
        0x1d,
        0x82,
        0x72,
        0xdd,
    };

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    ipcAuth.Send_SetOnce(false);

    ReadWriteMemRegion tagOut(tagExpected, sizeof(tagExpected));
    auto res = ctx.ProcessSingleShot(kPlainText, kEmpty, tagOut, kAuthenData, kIv);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_EncryptFailed_ReqNotSent)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    std::uint8_t tagExpected[16] = {
        0x00,
        0x32,
        0xa1,
        0xdc,
        0x85,
        0xf1,
        0xc9,
        0x78,
        0x69,
        0x25,
        0xa2,
        0xe7,
        0x1d,
        0x82,
        0x72,
        0xdd,
    };

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kEncrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    ipcAuth.Send_SetOnce(false);

    ReadWriteMemRegion tagOut(tagExpected, sizeof(tagExpected));
    auto res = ctx.ProcessSingleShot(kPlainText, kEmpty, tagOut, kAuthenData, kIv);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_Decrypt_NoAssociatedData)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    ipcAuth.mTargetMem->buffType.inOutSz_4 = 16;
    std::uint8_t outBuff[32];
    ReadWriteMemRegion output{outBuff, sizeof(outBuff)};
    std::uint8_t tagBuff[16];
    ReadWriteMemRegion outputTag{tagBuff, sizeof(tagBuff)};
    ReadOnlyMemRegion emptyData{};

    auto res = ctx.ProcessSingleShot(kPlainText, output, outputTag, emptyData, kIv);
    EXPECT_TRUE(res.HasValue());
}

TEST_F(AuthCipherCtx_UT, ProcessSingleShot_MemCopyFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxHandler h{ipc::Connection::Uptr{ipcAuth.mMock}};

    std::array<uint8_t, 16> plaintext{};
    std::array<uint8_t, 16> ciphertext{};

    {
        // failed to copy input to shm
        auto res = h.ProcessSingleShotEnc(ReadOnlyMemRegion{},
                                          ReadWriteMemRegion{},
                                          kEmpty,
                                          kEmpty,
                                          ReadOnlyMemRegion{});
        ASSERT_FALSE(res);

        // failed to copy iV to shm
        res = h.ProcessSingleShotEnc(ReadOnlyMemRegion{plaintext},
                                     ReadWriteMemRegion{},
                                     kEmpty,
                                     kEmpty,
                                     ReadOnlyMemRegion{});
        ASSERT_FALSE(res);

        // failed to copy output from shm
        res = h.ProcessSingleShotEnc(ReadOnlyMemRegion{plaintext},
                                     ReadWriteMemRegion{},
                                     kEmpty,
                                     kEmpty,
                                     ReadOnlyMemRegion{kIv});
        ASSERT_FALSE(res);
    }

    {
        // failed to copy input to shm
        auto res = h.ProcessSingleShotDec(ReadOnlyMemRegion{},
                                          ReadWriteMemRegion{},
                                          kEmpty,
                                          ReadWriteMemRegion{},
                                          ReadOnlyMemRegion{});
        ASSERT_FALSE(res);

        // failed to copy iV to shm
        res = h.ProcessSingleShotDec(ReadOnlyMemRegion{ciphertext},
                                     ReadWriteMemRegion{},
                                     kEmpty,
                                     ReadWriteMemRegion{},
                                     ReadOnlyMemRegion{});
        ASSERT_FALSE(res);

        // failed to copy tag to shm
        res = h.ProcessSingleShotDec(ReadOnlyMemRegion{ciphertext},
                                     ReadWriteMemRegion{},
                                     kEmpty,
                                     ReadWriteMemRegion{},
                                     ReadOnlyMemRegion{kIv});
        ASSERT_FALSE(res);

        // failed to copy output from shm
        res = h.ProcessSingleShotDec(ReadOnlyMemRegion{plaintext},
                                     ReadWriteMemRegion{},
                                     kEmpty,
                                     kEmpty,
                                     ReadOnlyMemRegion{kIv});
        ASSERT_FALSE(res);
    }
}

TEST_F(AuthCipherCtx_UT, ProcessDecryptConfidentialDataReadWriteMemRegion_OK)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctxAuth{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    std::uint8_t plainText[16] = {0xc3,
                                  0xb3,
                                  0xc4,
                                  0x1f,
                                  0x11,
                                  0x3a,
                                  0x31,
                                  0xb7,
                                  0x3d,
                                  0x9a,
                                  0x5c,
                                  0xd4,
                                  0x32,
                                  0x10,
                                  0x30,
                                  0x69};

    ReadWriteMemRegion plainTextMem(plainText, sizeof(plainText));

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctxAuth.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    auto isStarted = ctxAuth.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    auto isUpdated = ctxAuth.UpdateAssociatedData(kAuthenData);
    ASSERT_TRUE(isUpdated.HasValue()) << "Error : " << isUpdated.Error().Message();

    std::uint8_t plainTextErr[16]{};

    ReadOnlyMemRegion memErr(plainTextErr, sizeof(plainTextErr));

    auto res = ctxAuth.ProcessConfidentialData(plainTextMem, memErr);
    ASSERT_TRUE(res.HasValue()) << "Error : " << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessDecryptConfidentialDataReadWriteMemRegion_Failed)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctxAuth{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    std::uint8_t plainText[16] = {0xc3,
                                  0xb3,
                                  0xc4,
                                  0x1f,
                                  0x11,
                                  0x3a,
                                  0x31,
                                  0xb7,
                                  0x3d,
                                  0x9a,
                                  0x5c,
                                  0xd4,
                                  0x32,
                                  0x10,
                                  0x30,
                                  0x69};

    ReadWriteMemRegion plainTextMem(plainText, sizeof(plainText));

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctxAuth.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    auto isStarted = ctxAuth.Start(kIv);
    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();

    auto isUpdated = ctxAuth.UpdateAssociatedData(kAuthenData);
    ASSERT_TRUE(isUpdated.HasValue()) << "Error : " << isUpdated.Error().Message();

    std::uint8_t plainTextErr[16]{};

    ReadOnlyMemRegion memErr(plainTextErr, sizeof(plainTextErr));

    ipcAuth.Send_SetOnce(false);

    auto res = ctxAuth.ProcessConfidentialData(plainTextMem, memErr);
    ASSERT_FALSE(res.HasValue());
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault)) << res.Error().Message();
}

TEST_F(AuthCipherCtx_UT, ProcessDecryptConfidentialDataReadWriteMemRegion_ProcessingNotStarted)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    auto isInit = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();

    EXPECT_TRUE(ctx.IsInitialized());

    uint8_t plaintext[16]{0};
    ReadWriteMemRegion plaintextMem{plaintext, sizeof(plaintext)};

    auto res = ctx.ProcessConfidentialData(plaintextMem, ara::core::nullopt);
    ASSERT_FALSE(res.HasValue()) << "Error : " << res.Error().Message();
    ASSERT_TRUE(res.CheckError(CryptoErrc::kProcessingNotStarted));
}

TEST_F(AuthCipherCtx_UT, GetDigest)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    ctx.SetKey(key, CryptoTransform::kEncrypt);
    ctx.Start(kIv);
    ctx.UpdateAssociatedData(kAuthenData);

    auto resErr = ctx.GetDigest();
    EXPECT_FALSE(resErr);
    ASSERT_TRUE(resErr.CheckError(CryptoErrc::kProcessingNotFinished))
        << resErr.Error().Value() << resErr.Error().Message();

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);

    auto res = ctx.GetDigest();
    ASSERT_TRUE(res);
}

TEST_F(AuthCipherCtx_UT, GetDigestOffsetTooBig)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};
    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    ctx.SetKey(key, CryptoTransform::kEncrypt);
    ctx.Start(kIv);

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);

    auto res = ctx.GetDigest(4321);
    ASSERT_TRUE(res) << res.Error().Message();
    ASSERT_TRUE(res->empty());
}

TEST_F(AuthCipherCtx_UT, GetDigestMemCopyFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxHandler h{ipc::Connection::Uptr{ipcAuth.mMock}};

    // this makes safemem::Copy() fail since count will be 0
    ipcAuth.mTargetMem->buffType.inOutSz_2 = 0;

    auto res = h.GetDigest(0);
    ASSERT_FALSE(res);
}

TEST_F(AuthCipherCtx_UT, GetDigestIpcCopyFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    ctx.SetKey(key, CryptoTransform::kEncrypt);
    ctx.Start(kIv);
    ctx.UpdateAssociatedData(kAuthenData);

    ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
    ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);

    ipcAuth.Send_SetOnce(false);

    auto res = ctx.GetDigest();
    ASSERT_FALSE(res);
}

TEST_F(AuthCipherCtx_UT, Reset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    ctx.SetKey(key, CryptoTransform::kEncrypt);

    ctx.Start(kIv);

    ctx.UpdateAssociatedData(kAuthenData);
    ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);
    ctx.Reset();

    EXPECT_FALSE(ctx.IsInitialized());
}

TEST_F(AuthCipherCtx_UT, Check)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    ctx.SetKey(key, CryptoTransform::kEncrypt);
    ctx.Start(kIv);
    ctx.UpdateAssociatedData(kAuthenData);

    NiceMock<MockSignature> sign;

    {
        auto res = ctx.Check(sign);
        EXPECT_FALSE(res);
        ASSERT_TRUE(res.CheckError(CryptoErrc::kProcessingNotFinished)) << res.Error().Message();
    }

    {
        ipcAuth.mTargetMem->buffType.inOutSz_2 = kPlainText.size();
        auto res = ctx.ProcessConfidentialData(kPlainText, ara::core::nullopt);
        ASSERT_TRUE(res) << res.Error().Message();
    }

    {
        const auto expectedErr = CryptoErrc::kBruteForceRisk;
        EXPECT_CALL(sign, ExportPublicly)
            .WillOnce(Return(core::Result<core::Vector<core::Byte>>::FromError(expectedErr)));

        auto res = ctx.Check(sign);
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
    }

    {
        core::Vector<core::Byte> exportedSignature{};
        exportedSignature.resize(32);
        EXPECT_CALL(sign, ExportPublicly)
            .WillOnce(Return(core::Result<core::Vector<core::Byte>>::FromValue(exportedSignature)));

        auto res = ctx.Check(sign);
        ASSERT_TRUE(res) << res.Error().Message();
    }
}

TEST_F(AuthCipherCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_NE(nullptr, ctx.GetCryptoPrimitiveId());
}

TEST_F(AuthCipherCtx_UT, IsInitialized)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillOnce(Return(kAllowDataEncryption));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
    }));

    ASSERT_TRUE(ctx.SetKey(key, CryptoTransform::kEncrypt));

    EXPECT_TRUE(ctx.IsInitialized());
}

TEST_F(AuthCipherCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};
    NiceMock<MockCryptoProvider> cp;
    AuthCipherCtxImpl ctx{CtxAlgId::GCM_AES_128, &cp, ipc::Connection::Uptr{ipcAuth.mMock}};

    ctx.MyProvider();
}

TEST_F(AuthCipherCtx_UT, IpcFailures)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::AuthCipherCtx};
    AuthCipherCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_CALL(*ipc.mMock, Send).WillRepeatedly(Return(false));

    std::array<uint8_t, 16> input{};

    ASSERT_FALSE(h.Encrypt(ReadOnlyMemRegion{input}));
    ASSERT_FALSE(h.Encrypt(ReadWriteMemRegion{input}));

    constexpr std::array<uint8_t, 16> tag{};

    ASSERT_FALSE(h.Decrypt(ReadOnlyMemRegion{input}, tag));
    ASSERT_FALSE(h.Decrypt(ReadWriteMemRegion{input}, tag));
}

TEST_F(AuthCipherCtx_UT, EncryptMemCopyFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxHandler h{ipc::Connection::Uptr{ipcAuth.mMock}};

    std::array<uint8_t, 16> plaintext{};

    // ROMR
    {
        // fail first call
        auto res = h.Encrypt(ReadOnlyMemRegion{});
        ASSERT_FALSE(res);

        // fail second call
        ipcAuth.mTargetMem->buffType.inOutSz_2 = 0;
        res = h.Encrypt(ReadOnlyMemRegion{plaintext});
        ASSERT_FALSE(res);
    }

    // RWMR
    {
        // fail first call
        auto res = h.Encrypt(ReadWriteMemRegion{});
        ASSERT_FALSE(res);

        // fail second call
        ipcAuth.mTargetMem->buffType.inOutSz_2 = 0;
        res = h.Encrypt(ReadWriteMemRegion{plaintext});
        ASSERT_FALSE(res);
    }
}

TEST_F(AuthCipherCtx_UT, DecryptMemCopyFails)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};

    AuthCipherCtxHandler h{ipc::Connection::Uptr{ipcAuth.mMock}};

    std::array<uint8_t, 16> ciphertext{};
    std::array<uint8_t, 16> tag{};

    // ROMR
    {
        // fail first call
        auto res = h.Decrypt(ReadOnlyMemRegion{}, tag);
        ASSERT_FALSE(res);

        // fail second call
        res = h.Decrypt(ReadOnlyMemRegion{ciphertext}, ReadOnlyMemRegion{});
        ASSERT_FALSE(res);
    }

    // ROMR
    {
        // fail first call
        auto res = h.Decrypt(ReadWriteMemRegion{}, tag);
        ASSERT_FALSE(res);

        // fail second call
        res = h.Decrypt(ReadWriteMemRegion{ciphertext}, ReadOnlyMemRegion{});
        ASSERT_FALSE(res);
    }
}

TEST_F(AuthCipherCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipcAuth{ipc::CtxID::AuthCipherCtx};
    auto ctx =
        new AuthCipherCtxImpl{CtxAlgId::GCM_AES_128, nullptr, ipc::Connection::Uptr{ipcAuth.mMock}};

    ASSERT_TRUE(ctx);
    delete ctx;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
