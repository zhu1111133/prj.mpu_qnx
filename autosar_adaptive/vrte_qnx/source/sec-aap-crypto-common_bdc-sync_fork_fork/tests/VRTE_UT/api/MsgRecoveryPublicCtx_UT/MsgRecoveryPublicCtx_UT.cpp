/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "IpcHelper.hpp"
#include "MockPublicKey.hpp"
#include "MsgRecoveryPublicCtxImpl.hpp"
#include "entry_point.h"

static const uint8_t kMessage[9]{0x00};

ara::crypto::ReadOnlyMemRegion memRegion{kMessage, (size_t)256};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
TEST(MsgRecoveryPublicCtx, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto primitiveId = msgRecoveryCtx.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST(MsgRecoveryPublicCtx, GetExtensionService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto extensionService = msgRecoveryCtx.GetExtensionService();
    ASSERT_NE(nullptr, extensionService);
}

TEST(MsgRecoveryPublicCtx, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    msgRecoveryCtx.MyProvider();
    ASSERT_TRUE(true);
}

TEST(MsgRecoveryPublicCtx, SetKey_WrongPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));

    EXPECT_CALL(key, GetCryptoPrimitiveId).WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    auto isSet = msgRecoveryCtx.SetKey(key);
    ASSERT_FALSE(isSet);
    ASSERT_TRUE(isSet.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));
}

TEST(MsgRecoveryPublicCtx, SetKey_NotAllowedUsage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowDataEncryption));

    auto isSet = msgRecoveryCtx.SetKey(key);

    ASSERT_TRUE(isSet.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
    ASSERT_FALSE(msgRecoveryCtx.IsInitialized());
}

TEST(MsgRecoveryPublicCtx, SetKey_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ipc.Send_SetOnce(false);

    auto isSet = msgRecoveryCtx.SetKey(key);

    ASSERT_TRUE(isSet.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
    ASSERT_FALSE(msgRecoveryCtx.IsInitialized());
}

TEST(MsgRecoveryPublicCtx, SetKey_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = msgRecoveryCtx.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(msgRecoveryCtx.IsInitialized());
}

TEST(MsgRecoveryPublicCtx, Reset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    ASSERT_FALSE(msgRecoveryCtx.IsInitialized());

    auto isSet = msgRecoveryCtx.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(msgRecoveryCtx.IsInitialized());

    auto reset = msgRecoveryCtx.Reset();
    ASSERT_FALSE(msgRecoveryCtx.IsInitialized());
    ASSERT_TRUE(reset.HasValue());
}

TEST(MsgRecoveryPublicCtx, GetMaxInputSize_SIG_RSA_2048)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto maxInputSize = msgRecoveryCtx.GetMaxInputSize();
    ASSERT_EQ(maxInputSize, api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16);
}

TEST(MsgRecoveryPublicCtx, GetMaxInputSize_SIG_RSA_3072)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_3072,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto maxInputSize = msgRecoveryCtx.GetMaxInputSize();
    ASSERT_EQ(maxInputSize, api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16);
}

TEST(MsgRecoveryPublicCtx, GetMaxInputSize_SIG_RSA_4096)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_4096,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto maxInputSize = msgRecoveryCtx.GetMaxInputSize();
    ASSERT_EQ(maxInputSize, api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16);
}

TEST(MsgRecoveryPublicCtx, GetMaxOutputSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto maxOutputtSize = msgRecoveryCtx.GetMaxOutputSize();
    ASSERT_EQ(maxOutputtSize, api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16);
}

TEST(MsgRecoveryPublicCtx, DecodeAndVerify_UninitializedContext)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto decoded = msgRecoveryCtx.DecodeAndVerify(memRegion);

    ASSERT_TRUE(decoded.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(decoded.HasValue());
}

TEST(MsgRecoveryPublicCtx, DecodeAndVerify_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = msgRecoveryCtx.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(msgRecoveryCtx.IsInitialized());

    ipc.Send_SetOnce(false);

    auto decoded = msgRecoveryCtx.DecodeAndVerify(memRegion);

    ASSERT_TRUE(decoded.CheckError(CryptoErrc::kRuntimeFault));
    ASSERT_FALSE(decoded.HasValue());
}

TEST(MsgRecoveryPublicCtx, DecodeAndVerify_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = msgRecoveryCtx.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(msgRecoveryCtx.IsInitialized());

    ipc.mTargetMem->buffType.inOutSz_2 = memRegion.size();
    auto decoded = msgRecoveryCtx.DecodeAndVerify(memRegion);
    ASSERT_TRUE(decoded) << "Error : " << decoded.Error().Message();
    ASSERT_TRUE(decoded.HasValue());
}

TEST(MsgRecoveryPublicCtx, DecodeAndVerify_FailedSigSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};

    MsgRecoveryPublicCtxImpl msgRecoveryCtx{CtxAlgId::REC_RSA_2048,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPublicKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kPublicKey;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isSet = msgRecoveryCtx.SetKey(key);

    ASSERT_TRUE(isSet) << "Error : " << isSet.Error().Message();
    ASSERT_TRUE(msgRecoveryCtx.IsInitialized());
    ara::crypto::ReadOnlyMemRegion wrongSig{kMessage, (size_t)128};

    auto decoded = msgRecoveryCtx.DecodeAndVerify(wrongSig);
    ASSERT_TRUE(decoded.CheckError(CryptoErrc::kInvalidInputSize));
    ASSERT_FALSE(decoded.HasValue());
}

TEST(MsgRecoveryPublicCtx, DecodeAndVerifyMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MsgRecoveryCtx};
    MsgRecoveryPublicCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.msgRecovery({});
    ASSERT_FALSE(res);

    ipc.mTargetMem->buffType.inOutSz_2 = 0;
    res = h.msgRecovery(std::array<uint8_t, 32>{});
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
