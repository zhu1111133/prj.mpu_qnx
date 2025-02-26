/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgIdFuncs.hpp"
#include "IpcHelper.hpp"
#include "MockRestrictedUseObject.hpp"
#include "MockSecretSeed.hpp"
#include "MockSymmetricKey.hpp"
#include "ObjectAllocator.hpp"
#include "SymmetricKeyWrapperCtxImpl.hpp"
#include "ara/crypto/common/entry_point.h"
#include "base_id_types.h"
#include "crypto_error_domain.h"

#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace api::utils;

static const std::vector<std::uint8_t> kWrappedKey{
    0x92, 0xa0, 0x09, 0xa9, 0xf0, 0xd4, 0xca, 0xb8, 0x72, 0x0e, 0x82, 0x0b, 0x5f, 0x64, 0x25, 0x40,
    0xa2, 0xb2, 0x7b, 0x54, 0x16, 0x50, 0x3f, 0x8f, 0xb3, 0x76, 0x22, 0x23, 0xeb, 0xdb, 0x69, 0xda,
    0x08, 0x5a, 0xc1, 0xe4, 0x3e, 0x15, 0x99, 0x6e, 0x45, 0x8f, 0x36, 0x13, 0xd0, 0xf1, 0x1d, 0x8c,
    0x38, 0x7b, 0x2e, 0xae, 0xb4, 0x30, 0x2a, 0xee, 0xb0, 0x0d, 0x29, 0x16, 0x12, 0xbb, 0x0c, 0x00,
};
static const std::vector<std::uint8_t> kMessage{0x72};
static const std::vector<std::uint8_t> kWrappedKeyEmpty{};
static const std::vector<std::uint8_t> kMessageEmpty{};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class SymmetricKeyWrapperCtx_UT : public testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST_F(SymmetricKeyWrapperCtx_UT, IsInitialized_NOk)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());
}

TEST_F(SymmetricKeyWrapperCtx_UT, GetExtensionService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_NE(nullptr, ctx.GetExtensionService());
}

TEST_F(SymmetricKeyWrapperCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipc.mMock}};

    EXPECT_NE(nullptr, ctx.GetCryptoPrimitiveId());
}

//----------------TO DO after implementation----------------
TEST_F(SymmetricKeyWrapperCtx_UT, GetTargetKeyGranularity)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    EXPECT_EQ(0, ctx.GetTargetKeyGranularity());
}

//----------------TO DO after implementation----------------
TEST_F(SymmetricKeyWrapperCtx_UT, GetMaxTargetKeyLength)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    EXPECT_EQ(0, ctx.GetMaxTargetKeyLength());
}

TEST_F(SymmetricKeyWrapperCtx_UT, CalculateWrappedKeySize)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    const std::size_t keyLength = 128;
    const std::size_t keyLengthBytes = keyLength / 8;
    const size_t expected = keyLengthBytes + AES_KEYWRAP_BLOCK_SIZE;
    ASSERT_EQ(expected, ctx.CalculateWrappedKeySize(keyLength));
}

TEST_F(SymmetricKeyWrapperCtx_UT, WrapKeyMaterial)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    NiceMock<MockRestrictedUseObject> keyRes;
    EXPECT_CALL(keyRes, GetObjectId).WillRepeatedly(Return(idr));
    EXPECT_CALL(keyRes, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(keyRes, GetPayloadSize).WillRepeatedly(Return(32));

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }

    ipcKey.mTargetMem->buffType.inOutSz_2 = 32;
    auto result = ctx.WrapKeyMaterial(keyRes);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
}

TEST_F(SymmetricKeyWrapperCtx_UT, WrapKeyMaterial_UsageViolation)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    NiceMock<MockRestrictedUseObject> keyRes;
    EXPECT_CALL(keyRes, GetObjectId).WillRepeatedly(Return(idr));
    EXPECT_CALL(keyRes, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(keyRes, GetPayloadSize).WillRepeatedly(Return(32));

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }
    auto result = ctx.WrapKeyMaterial(keyRes);
    ASSERT_TRUE(result.CheckError(ara::crypto::CryptoErrc::kUsageViolation));
}

TEST_F(SymmetricKeyWrapperCtx_UT, WrapKeyMaterial_InvalidInputSize_Size0)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    NiceMock<MockRestrictedUseObject> keyRes;
    EXPECT_CALL(keyRes, GetObjectId).WillRepeatedly(Return(idr));
    EXPECT_CALL(keyRes, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(keyRes, GetPayloadSize).WillRepeatedly(Return(0));

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }
    auto result = ctx.WrapKeyMaterial(keyRes);
    ASSERT_TRUE(result.CheckError(ara::crypto::CryptoErrc::kInvalidInputSize));
}

TEST_F(SymmetricKeyWrapperCtx_UT, WrapKeyMaterial_InvalidInputSize_SizeNotAligned)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    NiceMock<MockRestrictedUseObject> keyRes;
    EXPECT_CALL(keyRes, GetObjectId).WillRepeatedly(Return(idr));
    EXPECT_CALL(keyRes, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(keyRes, GetPayloadSize).WillRepeatedly(Return(42));

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result.HasValue()) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }
    auto result = ctx.WrapKeyMaterial(keyRes);
    ASSERT_TRUE(result.CheckError(ara::crypto::CryptoErrc::kInvalidInputSize));
}

TEST_F(SymmetricKeyWrapperCtx_UT, WrapKeyMaterial_FalseBackendResult)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    NiceMock<MockRestrictedUseObject> keyRes;
    EXPECT_CALL(keyRes, GetObjectId).WillRepeatedly(Return(idr));
    EXPECT_CALL(keyRes, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(keyRes, GetPayloadSize).WillRepeatedly(Return(32));

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }
    ipcKey.Send_SetOnce(false);
    auto result = ctx.WrapKeyMaterial(keyRes);
    ASSERT_FALSE(result);
}

TEST_F(SymmetricKeyWrapperCtx_UT, WrapKeyMaterial_UninitializedContext)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    NiceMock<MockRestrictedUseObject> keyRes;
    EXPECT_CALL(keyRes, GetObjectId).WillRepeatedly(Return(idr));
    EXPECT_CALL(keyRes, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(keyRes, GetPayloadSize).WillRepeatedly(Return(1));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.WrapKeyMaterial(keyRes);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(result.HasValue());
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapSeed)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kDecrypt;
    AllowedUsageFlags allowedUsage{kAllowKeyImporting};

    CryptoAlgId targetAlgId = CtxAlgId::KEYWRAP_AES_128;

    NiceMock<MockSecretSeed> seed{};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }

    auto result = ctx.UnwrapSeed(kWrappedKey, targetAlgId, allowedUsage);

    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapSeed_NullNewIpcConnectionForSeed)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    {
        auto result = ctx.SetKey(key, CryptoTransform::kDecrypt);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    }

    ipc::ut::ipcConnectionFactoryWillReturnNull = true;
    auto result = ctx.UnwrapSeed(kWrappedKey, CtxAlgId::KEYWRAP_AES_128, kAllowKeyImporting);
    ipc::ut::ipcConnectionFactoryWillReturnNull = false;

    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "ERROR:" << result.Error().Message();
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapSeed_UnitializedCtx)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;
    id.mHandleId = 1;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    AllowedUsageFlags allowedUsage{kAllowKeyExporting};

    CryptoAlgId targetAlgId = CtxAlgId::KEYWRAP_AES_192;

    NiceMock<MockSecretSeed> seed{};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));

    ASSERT_FALSE(ctx.IsInitialized());

    auto resultSeed = ctx.WrapKeyMaterial(seed);
    ASSERT_TRUE(resultSeed.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    auto result = ctx.UnwrapSeed(kWrappedKey, targetAlgId, allowedUsage);
    ASSERT_FALSE(result.HasValue());
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapSeed_InvalidInputSize)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;
    id.mHandleId = 1;

    CryptoAlgId targetAlgId = CtxAlgId::KEYWRAP_AES_192;

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto resultSetKey = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(resultSetKey) << "Error : " << resultSetKey.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    const std::array<uint8_t, 42> wrappedDataWithInvalidSize{};
    auto result = ctx.UnwrapSeed(wrappedDataWithInvalidSize, targetAlgId, kAllowKeyImporting);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize)) << result.Error().Message();
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapSeed_FalseBackendResult)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;
    id.mHandleId = 1;

    CryptoAlgId targetAlgId = CtxAlgId::KEYWRAP_AES_192;

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto resultSetKey = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(resultSetKey) << "Error : " << resultSetKey.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());

    ipcKey.Send_SetOnce(false);
    auto result = ctx.UnwrapSeed(kWrappedKey, targetAlgId, kAllowKeyImporting);

    ASSERT_FALSE(result.HasValue());
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapSeed_EmptyData)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kDecrypt;

    ReadOnlyMemRegion emptySeed{};
    CryptoAlgId algId = CtxAlgId::KEYWRAP_AES_192;
    ara::crypto::AllowedUsageFlags usage = ara::crypto::kAllowKeyImporting;

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }
    auto result = ctx.UnwrapSeed(emptySeed, algId, usage);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapSeed_UsageViolation)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kEncrypt;
    AllowedUsageFlags allowedUsage{kAllowKeyImporting};

    CryptoAlgId targetAlgId = CtxAlgId::KEYWRAP_AES_128;

    NiceMock<MockSecretSeed> seed{};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }

    auto result = ctx.UnwrapSeed(kWrappedKey, targetAlgId, allowedUsage);

    ASSERT_TRUE(result.CheckError(ara::crypto::CryptoErrc::kUsageViolation));
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapKey_SymmetricKey)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kDecrypt;

    CryptoAlgId algId = CtxAlgId::KEYWRAP_AES_192;
    ara::crypto::AllowedUsageFlags usage = ara::crypto::kAllowKeyImporting;

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }
    auto result = ctx.UnwrapKey(kWrappedKey, algId, usage);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapKey_SymmetricKey_EmptyKeyData)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kDecrypt;

    ReadOnlyMemRegion emptyWrappedKey{};
    CryptoAlgId algId = CtxAlgId::KEYWRAP_AES_192;
    ara::crypto::AllowedUsageFlags usage = ara::crypto::kAllowKeyImporting;

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }
    auto result = ctx.UnwrapKey(emptyWrappedKey, algId, usage);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));

    ipcKey.Send_SetOnce(false);
    result = ctx.UnwrapKey(kWrappedKey, algId, usage);
    ASSERT_FALSE(result) << "Expected error, got value";
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapKey_SymKey_UninitializedCtx)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoAlgId algId = CtxAlgId::KEYWRAP_AES_192;
    ara::crypto::AllowedUsageFlags usage = ara::crypto::kAllowKeyImporting;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.UnwrapKey(kWrappedKey, algId, usage);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(result.HasValue());
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapKey_SymKey_FalseBackendResult)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoAlgId algId = CtxAlgId::KEYWRAP_AES_192;

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        auto result = ctx.SetKey(key, CryptoTransform::kDecrypt);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }

    ipcKey.Send_SetOnce(false);

    auto result = ctx.UnwrapKey(kWrappedKey, algId, kAllowKeyImporting);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault)) << result.Error().Message();
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapKey_SymKey_ConnFailed)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoAlgId algId = CtxAlgId::KEYWRAP_AES_192;

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        auto result = ctx.SetKey(key, CryptoTransform::kDecrypt);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }

    ipc::ut::IpcConnectionFactoryWillReturnNull conn;
    auto result = ctx.UnwrapKey(kWrappedKey, algId, kAllowKeyImporting);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault)) << result.Error().Message();
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapKey_UsageViolation)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    CryptoAlgId algId = CtxAlgId::KEYWRAP_AES_192;
    ara::crypto::AllowedUsageFlags usage = ara::crypto::kAllowKeyImporting;

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }
    auto result = ctx.UnwrapKey(kWrappedKey, algId, usage);
    ASSERT_TRUE(result.CheckError(ara::crypto::CryptoErrc::kUsageViolation));
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapKey_InvalidInputSize)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoAlgId algId = CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048;

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        auto result = ctx.SetKey(key, CryptoTransform::kDecrypt);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }

    const std::array<uint8_t, 42> wrappedDataWithInvalidSize{};

    auto result = ctx.UnwrapKey(wrappedDataWithInvalidSize, algId, kAllowKeyImporting);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize)) << result.Error().Message();
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapKey_PrivKey_FalseBackendResult)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoAlgId algId = CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048;

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        auto result = ctx.SetKey(key, CryptoTransform::kDecrypt);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }

    ipcKey.Send_SetOnce(false);

    auto result = ctx.UnwrapKey(kWrappedKey, algId, kAllowKeyImporting);
    ASSERT_FALSE(result.HasValue()) << "Error:" << result.Error().Message();
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault)) << result.Error().Message();
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapKey_PrivateKey)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoTransform transform = CryptoTransform::kDecrypt;

    CryptoAlgId algId = CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048;
    ara::crypto::AllowedUsageFlags usage = ara::crypto::kAllowKeyImporting;

    NiceMock<MockSymmetricKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    {
        ASSERT_FALSE(ctx.IsInitialized());
        auto result = ctx.SetKey(key, transform);
        ASSERT_TRUE(result) << "Error : " << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }

    ipcKey.mTargetMem->RefKeyHandleId = 23;

    auto result = ctx.UnwrapKey(kWrappedKey, algId, usage);
    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapKey_PrivKey_UninitializedCtx)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoAlgId algId = CtxAlgId::KEYWRAP_AES_192;
    ara::crypto::AllowedUsageFlags usage = ara::crypto::kAllowKeyImporting;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.UnwrapKey(kWrappedKey, algId, usage);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(result.HasValue());
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapKey_kUndefined_UninitializedCtx)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::ECDH_256,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    CryptoAlgId algId = CtxAlgId::KEYWRAP_AES_192;
    ara::crypto::AllowedUsageFlags usage = ara::crypto::kAllowKeyImporting;

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.UnwrapKey(kWrappedKey, algId, usage);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(result.HasValue());
}

TEST_F(SymmetricKeyWrapperCtx_UT, SetKey_kEncrypt)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(SymmetricKeyWrapperCtx_UT, SetKey_kDecrypt)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoTransform transform = CryptoTransform::kDecrypt;

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result) << "Error : " << result.Error().Message();
    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(SymmetricKeyWrapperCtx_UT, SetKey_UsageViolation)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDerivedSignature));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation))
        << result.Error().Value() << ": " << result.Error().Message();

    EXPECT_FALSE(ctx.IsInitialized());
}

TEST_F(SymmetricKeyWrapperCtx_UT, SetKey_InvalidArgument)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidArgument))
        << result.Error().Value() << ": " << result.Error().Message();
    ASSERT_FALSE(ctx.IsInitialized());
}

TEST_F(SymmetricKeyWrapperCtx_UT, SetKey_IncompatibleObject)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                   nullptr,
                                   ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key, transform);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleObject))
        << result.Error().Value() << ": " << result.Error().Message();
    ASSERT_FALSE(ctx.IsInitialized());
}

TEST_F(SymmetricKeyWrapperCtx_UT, SetKey_BackendFailed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyWrapperCtx};

    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyImporting));

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kSymmetricKey;
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    ipc.Send_SetOnce(false);

    auto result = ctx.SetKey(key, CryptoTransform::kDecrypt);
    ASSERT_FALSE(result);
}

TEST_F(SymmetricKeyWrapperCtx_UT, Reset)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    ASSERT_FALSE(ctx.IsInitialized());
    auto result = ctx.Reset();
    ASSERT_TRUE(result.HasValue());
}

TEST_F(SymmetricKeyWrapperCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};

    ctx.MyProvider();
    ASSERT_TRUE(true);
}

TEST_F(SymmetricKeyWrapperCtx_UT, GetConnectionID)
{
    ipc::ut::IpcHelper ipcKey{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxImpl ctx{CtxAlgId::KEYWRAP_AES_128,
                                   nullptr,
                                   ipc::Connection::Uptr{ipcKey.mMock}};
    ASSERT_EQ(0x00, ctx.GetConnectionID());
}

TEST_F(SymmetricKeyWrapperCtx_UT, WrapMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_2 = 0;
    auto res = h.Wrap(42);
    ASSERT_FALSE(res);
}

TEST_F(SymmetricKeyWrapperCtx_UT, UnwrapMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyWrapperCtx};
    SymmetricKeyWrapperCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    std::size_t oKeyActualSz1{0};
    CryptoObject ::COIdentifier coid;

    auto res = h.UnwrapSeed({}, 0, 0, coid, oKeyActualSz1);
    ASSERT_FALSE(res);
}

TEST_F(SymmetricKeyWrapperCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyWrapperCtx};
    auto ctx = new SymmetricKeyWrapperCtxImpl{CtxAlgId::KEYWRAP_AES_128,
                                              nullptr,
                                              ipc::Connection::Uptr{ipc.mMock}};
    ASSERT_TRUE(ctx);
    delete ctx;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
