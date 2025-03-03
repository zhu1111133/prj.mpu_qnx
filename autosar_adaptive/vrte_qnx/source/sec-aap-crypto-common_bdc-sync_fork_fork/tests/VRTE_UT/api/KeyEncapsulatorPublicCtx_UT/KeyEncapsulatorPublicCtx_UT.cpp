/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "IpcHelper.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "KeyEncapsulatorPublicCtxImpl.hpp"
#include "MockKeyDerivationFunctionCtx.hpp"
#include "MockPublicKey.hpp"
#include "MockRestrictedUseObject.hpp"
#include "ObjectAllocator.hpp"
#include "ara/crypto/common/entry_point.h"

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
class KeyEncapsulatorPublicCtx_UT : public testing::Test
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

TEST_F(KeyEncapsulatorPublicCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    EXPECT_NE(nullptr, ctx.GetCryptoPrimitiveId());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, IsInitialized)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};
    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    NiceMock<MockPublicKey> key;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.SetKey(key);

    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, GetExtensionService)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    EXPECT_NE(nullptr, ctx.GetExtensionService());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, SetKey)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));
    auto result = ctx.SetKey(key);

    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

    ASSERT_TRUE(ctx.IsInitialized());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, SetKey_FailAboveBoundary)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));
    EXPECT_CALL(key, GetPayloadSize).WillRepeatedly(Return(SIZE_MAX));
    auto result = ctx.SetKey(key);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kAboveBoundary))
        << "ERROR:" << result.Error().Message();
}

TEST_F(KeyEncapsulatorPublicCtx_UT, SetKey_Failed)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));
    ipcEnc.Send_SetOnce(false);

    auto result = ctx.SetKey(key);

    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "ERROR:" << result.Error().Message();

    ASSERT_FALSE(ctx.IsInitialized());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, SetKey_WrongPrimitiveId)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};
    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    auto isSet = ctx.SetKey(key);
    ASSERT_FALSE(isSet);
    ASSERT_TRUE(isSet.CheckError(CryptoErrc::kIncompatibleObject));
}

TEST_F(KeyEncapsulatorPublicCtx_UT, SetKey_UsageViolation)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(ctx.IsInitialized());
    auto result = ctx.SetKey(key);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation))
        << result.Error().Value() << ": " << result.Error().Message();

    ASSERT_FALSE(ctx.IsInitialized());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, Reset)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};
    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    auto result = ctx.Reset();

    ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
}

TEST_F(KeyEncapsulatorPublicCtx_UT, GetKekEntropy)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    EXPECT_EQ(0, ctx.GetKekEntropy());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, GetEncapsulatedSize)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    NiceMock<MockRestrictedUseObject> addKeying;
    NiceMock<MockPublicKey> key;

    EXPECT_CALL(addKeying, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(addKeying, GetObjectId).WillRepeatedly(Return(idr));
    EXPECT_CALL(addKeying, GetPayloadSize).WillRepeatedly(Return(8));

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));
    EXPECT_CALL(key, GetPayloadSize).WillRepeatedly(Return(16));

    auto result = ctx.GetEncapsulatedSize();
    ASSERT_EQ(result, 0);

    {
        auto result = ctx.SetKey(key);
        ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    }

    {
        auto result = ctx.AddKeyingData(addKeying);
        ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
    }

    const auto expected =
        key.GetPayloadSize() + addKeying.GetPayloadSize() + AES_KEYWRAP_BLOCK_SIZE;
    result = ctx.GetEncapsulatedSize();
    ASSERT_EQ(result, expected);
}

TEST_F(KeyEncapsulatorPublicCtx_UT, AddKeyingData_True)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    NiceMock<MockRestrictedUseObject> addKeying;
    NiceMock<MockPublicKey> key;

    EXPECT_CALL(addKeying, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(addKeying, GetObjectId).WillRepeatedly(Return(idr));
    EXPECT_CALL(addKeying, GetPayloadSize).WillRepeatedly(Return(1));

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));
    {
        auto result = ctx.SetKey(key);

        ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

        ASSERT_TRUE(ctx.IsInitialized());
    }

    auto result = ctx.AddKeyingData(addKeying);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, AddKeyingData_False)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    NiceMock<MockRestrictedUseObject> addKeying;
    EXPECT_CALL(addKeying, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(addKeying, GetObjectId).WillRepeatedly(Return(idr));
    EXPECT_CALL(addKeying, GetPayloadSize).WillRepeatedly(Return(1));

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));
    {
        auto result = ctx.SetKey(key);
        ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }
    ipcEnc.Send_SetOnce(false);
    auto result = ctx.AddKeyingData(addKeying);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.Error().Value());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, AddKeyingData_InvalidInputSize)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    NiceMock<MockRestrictedUseObject> addKeying;
    EXPECT_CALL(addKeying, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(addKeying, GetObjectId).WillRepeatedly(Return(idr));
    EXPECT_CALL(addKeying, GetPayloadSize).WillRepeatedly(Return(0));

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));
    {
        auto result = ctx.SetKey(key);
        ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }

    auto result = ctx.AddKeyingData(addKeying);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize));
}

TEST_F(KeyEncapsulatorPublicCtx_UT, AddKeyingData_UsageViolation)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    CryptoObject::COIdentifier idr;
    idr.mCOType = CryptoObjectType::kSecretSeed;

    NiceMock<MockRestrictedUseObject> addKeying;
    EXPECT_CALL(addKeying, GetAllowedUsage).WillRepeatedly(Return(kAllowDataDecryption));
    EXPECT_CALL(addKeying, GetObjectId).WillRepeatedly(Return(idr));
    EXPECT_CALL(addKeying, GetPayloadSize).WillRepeatedly(Return(2));

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));
    {
        auto result = ctx.SetKey(key);
        ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();
        ASSERT_TRUE(ctx.IsInitialized());
    }
    auto result = ctx.AddKeyingData(addKeying);
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation));
}

TEST_F(KeyEncapsulatorPublicCtx_UT, Encapsulate)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    CryptoContext::AlgId algId = CtxAlgId::KEYWRAP_AES_128;

    ipc::ut::IpcHelper ipcKDeriv{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctxDeriv{CtxAlgId::PBKDF2_SHA_224,
                                          nullptr,
                                          ipc::Connection::Uptr{ipcKDeriv.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));
    {
        auto result = ctx.SetKey(key);

        ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

        ASSERT_TRUE(ctx.IsInitialized());
    }

    NiceMock<MockPublicKey> kek;
    EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(kek, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(kek, GetPayloadSize).WillRepeatedly(Return(24));

    auto addKeyingDataRes = ctx.AddKeyingData(kek);
    ASSERT_TRUE(addKeyingDataRes.HasValue()) << addKeyingDataRes.Error().Message();

    ipcEnc.mTargetMem->buffType.inOutSz_2 = 32;
    auto result = ctx.Encapsulate(ctxDeriv, algId);
    ASSERT_TRUE(result.HasValue());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, Encapsulate_kInvalidArgument)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    CryptoContext::AlgId algId = CtxAlgId::CTR_AES_128;

    ipc::ut::IpcHelper ipcKDeriv{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctxDeriv{CtxAlgId::PBKDF2_SHA_224,
                                          nullptr,
                                          ipc::Connection::Uptr{ipcKDeriv.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));
    {
        auto result = ctx.SetKey(key);

        ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

        ASSERT_TRUE(ctx.IsInitialized());
    }

    NiceMock<MockPublicKey> kek;
    EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(kek, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(kek, GetPayloadSize).WillRepeatedly(Return(24));

    auto addKeyingDataRes = ctx.AddKeyingData(kek);
    ASSERT_TRUE(addKeyingDataRes.HasValue()) << addKeyingDataRes.Error().Message();

    ipcEnc.mTargetMem->buffType.inOutSz_2 = 32;
    auto result = ctx.Encapsulate(ctxDeriv, algId);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kInvalidArgument));
}

TEST_F(KeyEncapsulatorPublicCtx_UT, Encapsulate_UninitializedCtx)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    CryptoContext::AlgId algId = CtxAlgId::KEM_RSA_2048;

    ipc::ut::IpcHelper ipcKDeriv{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctxDeriv{CtxAlgId::KEM_RSA_2048,
                                          nullptr,
                                          ipc::Connection::Uptr{ipcKDeriv.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(ctx.IsInitialized());

    auto result = ctx.Encapsulate(ctxDeriv, algId);
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(result.HasValue());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, Encapsulate_Failed)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    CryptoContext::AlgId algId = CtxAlgId::KEYWRAP_AES_128;

    ipc::ut::IpcHelper ipcKDeriv{ipc::CtxID::KeyDerivFuncCtx};
    KeyDerivationFunctionCtxImpl ctxDeriv{CtxAlgId::PBKDF2_SHA_224,
                                          nullptr,
                                          ipc::Connection::Uptr{ipcKDeriv.mMock}};

    CryptoObject::COIdentifier id;
    id.mCOType = CryptoObjectType::kPublicKey;

    NiceMock<MockPublicKey> key;
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowKeyExporting));
    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));
    {
        auto result = ctx.SetKey(key);

        ASSERT_TRUE(result) << "ERROR:" << result.Error().Message();

        ASSERT_TRUE(ctx.IsInitialized());
    }

    NiceMock<MockPublicKey> kek;
    EXPECT_CALL(kek, GetAllowedUsage).WillRepeatedly(Return(kAllowExport));
    EXPECT_CALL(kek, GetObjectId).WillRepeatedly(Return(id));
    EXPECT_CALL(kek, GetPayloadSize).WillRepeatedly(Return(24));

    auto addKeyingDataRes = ctx.AddKeyingData(kek);
    ASSERT_TRUE(addKeyingDataRes.HasValue()) << addKeyingDataRes.Error().Message();

    ipcEnc.Send_SetOnce(false);
    auto result = ctx.Encapsulate(ctxDeriv, algId);

    ASSERT_FALSE(result.HasValue());
}

TEST_F(KeyEncapsulatorPublicCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};
    KeyEncapsulatorPublicCtxImpl ctx{CtxAlgId::KEM_RSA_2048,
                                     nullptr,
                                     ipc::Connection::Uptr{ipcEnc.mMock}};

    ctx.MyProvider();
    ASSERT_TRUE(true);
}

TEST_F(KeyEncapsulatorPublicCtx_UT, EncapsulateMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyEncapsulatorCtx};
    KeyEncapsulatorPublicCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_2 = 0;
    auto res = h.encapsulate(1, KeyAlgId::kAes128);
    ASSERT_FALSE(res);
}

TEST_F(KeyEncapsulatorPublicCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipcEnc{ipc::CtxID::KeyEncapsulatorCtx};

    auto ctx = new KeyEncapsulatorPublicCtxImpl{CtxAlgId::KEM_RSA_2048,
                                                nullptr,
                                                ipc::Connection::Uptr{ipcEnc.mMock}};

    ASSERT_TRUE(ctx);
    delete ctx;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
