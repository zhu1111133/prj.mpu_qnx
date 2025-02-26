/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "BytesUtil.hpp"
#include "IpcHelper.hpp"
#include "MessageAuthnCodeCtxImpl.hpp"
#include "MockRestrictedUseObject.hpp"
#include "MockSecretSeed.hpp"
#include "MockSignature.hpp"
#include "MockSymmetricKey.hpp"
#include "ObjectAllocator.hpp"
#include "ObjectLimits.hpp"
#include "SignatureImpl.hpp"
#include "entry_point.h"

static const uint8_t kMessage[12]{0x00};

static const ara::crypto::ReadOnlyMemRegion kMemRegion{kMessage, sizeof(kMessage)};

static const ara::crypto::ReadOnlyMemRegion kMemRegionEmpty{};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
static void TestStartOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv);
static void TestStartSeedOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv);
static void TestUpdateRestrictedObjectOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv);
static void TestUpdateReadOnlyMemOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv);
static void TestFinishOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv);
static void TestFinishWithoutSignOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv);
static void TestGetDigestOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv);
static void TestSetKeyOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId);

class MessageAuthnCodeCtx_UT : public testing::Test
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

TEST_F(MessageAuthnCodeCtx_UT, NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    auto isInit = messageCtx.IsInitialized();
    ASSERT_FALSE(isInit);
}

TEST_F(MessageAuthnCodeCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    messageCtx.MyProvider();
    ASSERT_FALSE(false);
}

TEST_F(MessageAuthnCodeCtx_UT, Check)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};
    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSignature> signature;
    EXPECT_CALL(signature, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        }));

    auto isChecked = messageCtx.Check(signature);
    ASSERT_TRUE(isChecked.CheckError(CryptoErrorDomain::Errc::kProcessingNotFinished));

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = messageCtx.Start(kMemRegion);
    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(kMemRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    auto isFinished = messageCtx.Finish(true);
    ASSERT_TRUE(isFinished) << "Error : " << isFinished.Error().Message();

    isChecked = messageCtx.Check(signature);
    ASSERT_FALSE(isChecked.HasValue());
    ASSERT_TRUE(isChecked.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));

    NiceMock<MockSignature> signatureGmac;
    EXPECT_CALL(signatureGmac, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            return CryptoPrimitiveId::Uptr{new CryptoPrimitiveIdImpl(CtxAlgId::GMAC_AES_128)};
        }));

    isChecked = messageCtx.Check(signatureGmac);

    ASSERT_FALSE(isChecked.HasValue());
    ASSERT_TRUE(isChecked.CheckError(CryptoErrc::kUnsupported));
}

TEST_F(MessageAuthnCodeCtx_UT, GetDigestService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    auto digestService = messageCtx.GetDigestService();
    ASSERT_NE(nullptr, digestService);
}

TEST_F(MessageAuthnCodeCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    auto primitiveId = messageCtx.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST_F(MessageAuthnCodeCtx_UT, Start_UninitializedContext)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());

    auto isStarted = messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
    ASSERT_FALSE(isStarted.HasValue());
}

TEST_F(MessageAuthnCodeCtx_UT, Start_Unsupported)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::CMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
    auto isStarted = messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUnsupported));
}

TEST_F(MessageAuthnCodeCtx_UT, Start_InvalidInputSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
    auto isStarted = messageCtx.Start(kMemRegionEmpty);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
}

TEST_F(MessageAuthnCodeCtx_UT, Start_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    ipc.Send_SetOnce(false);

    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());

    auto isStarted = messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
    ASSERT_FALSE(isStarted.HasValue());
}

static void TestStartOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit.HasValue()) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());

    auto isStarted = emptyIv ? messageCtx.Start(kMemRegionEmpty) : messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted.HasValue()) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());
}

TEST_F(MessageAuthnCodeCtx_UT, TestAllAlgIDs)
{
    struct Input
    {
        CryptoAlgId keyAlgId;
        CryptoAlgId ctxAlgId;
        bool emptyIv;
    };
    const auto inputs = std::vector<Input>{
        {KeyAlgId::kAes128, CtxAlgId::GMAC_AES_128, false},
        {KeyAlgId::kAes192, CtxAlgId::GMAC_AES_192, false},
        {KeyAlgId::kAes256, CtxAlgId::GMAC_AES_256, false},
        {KeyAlgId::kAes128, CtxAlgId::CMAC_AES_128, true},
        {KeyAlgId::kAes192, CtxAlgId::CMAC_AES_192, true},
        {KeyAlgId::kAes256, CtxAlgId::CMAC_AES_256, true},
    };
    for (const auto input: inputs)
    {
        TestSetKeyOk(input.keyAlgId, input.ctxAlgId);
        TestStartOk(input.keyAlgId, input.ctxAlgId, input.emptyIv);
        TestStartSeedOk(input.keyAlgId, input.ctxAlgId, input.emptyIv);
        TestUpdateReadOnlyMemOk(input.keyAlgId, input.ctxAlgId, input.emptyIv);
        TestUpdateRestrictedObjectOk(input.keyAlgId, input.ctxAlgId, input.emptyIv);
        TestFinishOk(input.keyAlgId, input.ctxAlgId, input.emptyIv);
        TestFinishWithoutSignOk(input.keyAlgId, input.ctxAlgId, input.emptyIv);
        TestGetDigestOk(input.keyAlgId, input.ctxAlgId, input.emptyIv);
    }
}

TEST_F(MessageAuthnCodeCtx_UT, Start_Seed_UninitializedContext)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSecretSeed> seed{};

    auto isStarted = messageCtx.Start(seed);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
    ASSERT_FALSE(isStarted.HasValue());
}

TEST_F(MessageAuthnCodeCtx_UT, Start_Seed_UsageViolation)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSecretSeed> seed{};
    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(16));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    EXPECT_CALL(seed, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));
    auto isStarted = messageCtx.Start(seed);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
    ASSERT_FALSE(isStarted.HasValue());
}

TEST_F(MessageAuthnCodeCtx_UT, Start_Seed_Unsupported)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::CMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSecretSeed> seed{};
    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(16));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    EXPECT_CALL(seed, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));
    auto isStarted = messageCtx.Start(seed);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kUnsupported));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
    ASSERT_FALSE(isStarted.HasValue());
}

TEST_F(MessageAuthnCodeCtx_UT, Start_Seed_InvalidInputSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSecretSeed> seed{};
    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));
    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(0));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    EXPECT_CALL(seed, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));
    auto isStarted = messageCtx.Start(seed);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kInvalidInputSize));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
    ASSERT_FALSE(isStarted.HasValue());
}

TEST_F(MessageAuthnCodeCtx_UT, Start_Seed_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSecretSeed> seed{};
    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    EXPECT_CALL(seed, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(seed, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(16));

    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());

    ipc.Send_SetOnce(false);

    auto isStarted = messageCtx.Start(seed);

    ASSERT_TRUE(isStarted.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
    ASSERT_FALSE(isStarted.HasValue());
}

static void TestStartSeedOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSecretSeed> seed{};
    NiceMock<MockSecretSeed> emptySeed{};
    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    EXPECT_CALL(seed, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(seed, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(seed, GetPayloadSize).WillRepeatedly(Return(16));

    EXPECT_CALL(emptySeed, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(emptySeed, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(emptySeed, GetPayloadSize).WillRepeatedly(Return(0));

    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());

    auto isStarted = emptyIv ? messageCtx.Start(emptySeed) : messageCtx.Start(seed);

    ASSERT_TRUE(isStarted) << "Error : " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());
    ASSERT_TRUE(isStarted.HasValue());
}

TEST_F(MessageAuthnCodeCtx_UT, Update_RestrictedUseObject_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockRestrictedUseObject> object;

    auto isUpdated = messageCtx.Update(object);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(isUpdated.HasValue());
}

TEST_F(MessageAuthnCodeCtx_UT, Update_RestrictedUseObject_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockRestrictedUseObject> object;
    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    ipc.Send_SetOnce(false);

    auto isUpdated = messageCtx.Update(object);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
    ASSERT_FALSE(isUpdated.HasValue());
}

static void TestUpdateRestrictedObjectOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockRestrictedUseObject> object;
    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = emptyIv ? messageCtx.Start(kMemRegionEmpty) : messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(object);

    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());
}

TEST_F(MessageAuthnCodeCtx_UT, Update_ReadOnlyMemRegion_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    auto isUpdated = messageCtx.Update(kMemRegion);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
}

TEST_F(MessageAuthnCodeCtx_UT, Update_ReadOnlyMemRegion_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    ipc.Send_SetOnce(false);

    auto isUpdated = messageCtx.Update(kMemRegion);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
    ASSERT_FALSE(isUpdated.HasValue());
}

static void TestUpdateReadOnlyMemOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = emptyIv ? messageCtx.Start(kMemRegionEmpty) : messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(kMemRegion);

    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());
}

TEST_F(MessageAuthnCodeCtx_UT, Update_uint8t)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};
    std::uint8_t unit = 0x00;

    auto isUpdated = messageCtx.Update(unit);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(isUpdated.HasValue());

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    isUpdated = messageCtx.Update(unit);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kUnsupported));
    ASSERT_FALSE(isUpdated.HasValue());
}

TEST_F(MessageAuthnCodeCtx_UT, Finish_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    auto isFinished = messageCtx.Finish(true);

    ASSERT_TRUE(isFinished.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsFinished());
}

TEST_F(MessageAuthnCodeCtx_UT, Finish_NotUpdated)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());
    ASSERT_FALSE(messageCtx.GetDigestService()->IsFinished());

    auto isFinished = messageCtx.Finish(true);

    ASSERT_TRUE(isFinished.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsFinished());
}

TEST_F(MessageAuthnCodeCtx_UT, Finish_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(kMemRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    ASSERT_FALSE(messageCtx.GetDigestService()->IsFinished());

    ipc.Send_SetOnce(false);

    auto isFinished = messageCtx.Finish(true);

    ASSERT_TRUE(isFinished.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsFinished());
    ASSERT_FALSE(isFinished.HasValue());
}

TEST_F(MessageAuthnCodeCtx_UT, Finish_ConnFailed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(kMemRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    ASSERT_FALSE(messageCtx.GetDigestService()->IsFinished());

    ipc::ut::ipcConnectionFactoryWillReturnNull = true;
    auto isFinished = messageCtx.Finish(true);
    ipc::ut::ipcConnectionFactoryWillReturnNull = false;

    ASSERT_FALSE(isFinished.HasValue());
    ASSERT_TRUE(isFinished.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

static void TestFinishOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = emptyIv ? messageCtx.Start(kMemRegionEmpty) : messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(kMemRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    ASSERT_FALSE(messageCtx.GetDigestService()->IsFinished());

    auto isFinished = messageCtx.Finish(true);

    ASSERT_TRUE(isFinished) << "Error : " << isFinished.Error().Message();
    ASSERT_NE(nullptr, isFinished.Value());

    ASSERT_TRUE(messageCtx.GetDigestService()->IsFinished());
    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
}

static void TestFinishWithoutSignOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = emptyIv ? messageCtx.Start(kMemRegionEmpty) : messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(kMemRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    ASSERT_FALSE(messageCtx.GetDigestService()->IsFinished());

    auto isFinished = messageCtx.Finish();
    ASSERT_TRUE(isFinished) << "Error : " << isFinished.Error().Message();

    ASSERT_TRUE(messageCtx.GetDigestService()->IsFinished());
    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
}

TEST_F(MessageAuthnCodeCtx_UT, GetDigest_NotFinished)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    auto digest = messageCtx.GetDigest();

    ASSERT_TRUE(digest.CheckError(CryptoErrorDomain::Errc::kProcessingNotFinished));
    ASSERT_FALSE(digest.HasValue());
}

static void TestGetDigestOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId, bool emptyIv)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacGenerate;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowSignature));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = emptyIv ? messageCtx.Start(kMemRegionEmpty) : messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(kMemRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    auto isFinished = messageCtx.Finish(true);

    ASSERT_TRUE(isFinished) << "Error : " << isFinished.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsFinished());

    ipc.mTargetMem->buffType.inOutSz_2 = sizeof(kMessage);
    std::memcpy(ipc.mTargetMem->buffType.inOut_2.data(),
                &kMessage[0],
                ipc.mTargetMem->buffType.inOutSz_2);

    auto digest = messageCtx.GetDigest();

    ASSERT_TRUE(digest) << "Error : " << digest.Error().Message();
    ASSERT_EQ(digest.Value().size(), sizeof(kMessage));
    ASSERT_TRUE(api::utils::bytes::eq((const std::uint8_t*)digest->data(),
                                      digest->size(),
                                      kMessage,
                                      sizeof(kMessage)));
}

TEST_F(MessageAuthnCodeCtx_UT, GetDigest_OffsetTooBig)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::CMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowSignature));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, CryptoTransform::kMacGenerate);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();

    auto isStarted = messageCtx.Start(kMemRegionEmpty);
    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();

    auto isUpdated = messageCtx.Update(kMemRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();

    auto isFinished = messageCtx.Finish(true);
    ASSERT_TRUE(isFinished) << "Error : " << isFinished.Error().Message();

    ipc.mTargetMem->buffType.inOutSz_2 = sizeof(kMessage);
    std::memcpy(ipc.mTargetMem->buffType.inOut_2.data(),
                &kMessage[0],
                ipc.mTargetMem->buffType.inOutSz_2);

    auto digest = messageCtx.GetDigest(4321);
    ASSERT_TRUE(digest) << "Error : " << digest.Error().Message();
    ASSERT_TRUE(digest->empty());
}

TEST_F(MessageAuthnCodeCtx_UT, GetDigest_UsageViolation)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = messageCtx.Start(kMemRegion);
    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(kMemRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    auto isFinished = messageCtx.Finish(true);
    ASSERT_TRUE(isFinished) << "Error : " << isFinished.Error().Message();

    auto digest = messageCtx.GetDigest();
    ASSERT_TRUE(digest.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
}

TEST_F(MessageAuthnCodeCtx_UT, GetDigest_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacGenerate;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowSignature));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(kMemRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();

    auto isFinished = messageCtx.Finish(true);

    ASSERT_TRUE(isFinished) << "Error : " << isFinished.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsFinished());

    ipc.Send_SetOnce(false);

    auto digest = messageCtx.GetDigest();

    ASSERT_TRUE(digest.Error() == CryptoErrc::kRuntimeFault)
        << "Error : " << digest.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, SetKey_WrongPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key);
    ASSERT_FALSE(isInit);
    ASSERT_TRUE(isInit.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));
}

TEST_F(MessageAuthnCodeCtx_UT, SetKey_InvalidCryptoTransform)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kEncrypt;

    ASSERT_FALSE(messageCtx.IsInitialized());

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    ASSERT_FALSE(messageCtx.IsInitialized());

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit.CheckError(CryptoErrorDomain::Errc::kInvalidArgument));
    ASSERT_FALSE(messageCtx.IsInitialized());
}

TEST_F(MessageAuthnCodeCtx_UT, SetKey_UsageViolation)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacGenerate;

    ASSERT_FALSE(messageCtx.IsInitialized());

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    ASSERT_FALSE(messageCtx.IsInitialized());

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
    ASSERT_FALSE(messageCtx.IsInitialized());
}

TEST_F(MessageAuthnCodeCtx_UT, SetKey_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacGenerate;

    ASSERT_FALSE(messageCtx.IsInitialized());

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowSignature));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    ASSERT_FALSE(messageCtx.IsInitialized());

    ipc.Send_SetOnce(false);

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
    ASSERT_FALSE(messageCtx.IsInitialized());
}

TEST_F(MessageAuthnCodeCtx_UT, SetKey_Ok_Transform_kMacVerify)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::CMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    ASSERT_FALSE(messageCtx.IsInitialized());

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
}

static void TestSetKeyOk(CryptoAlgId keyAlgId, CryptoAlgId ctxAlgId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{ctxAlgId, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;

    CryptoTransform transform = CryptoTransform::kMacGenerate;

    ASSERT_FALSE(messageCtx.IsInitialized());

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowSignature));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
        return aPrimitive;
    }));

    ASSERT_FALSE(messageCtx.IsInitialized());

    auto isInit = messageCtx.SetKey(key, transform);

    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());
}

TEST_F(MessageAuthnCodeCtx_UT, Reset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kAes128)};
        return aPrimitive;
    }));

    auto isInit = messageCtx.SetKey(key, transform);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
    ASSERT_TRUE(messageCtx.IsInitialized());

    auto isStarted = messageCtx.Start(kMemRegion);
    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(kMemRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    ASSERT_FALSE(messageCtx.GetDigestService()->IsFinished());

    auto isFinished = messageCtx.Finish(true);
    ASSERT_TRUE(isFinished) << "Error : " << isFinished.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsFinished());
    ASSERT_NE(nullptr, isFinished.Value());

    auto reset = messageCtx.Reset();
    ASSERT_TRUE(reset) << "Error : " << reset.Error().Message();
    ASSERT_FALSE(messageCtx.IsInitialized());
    ASSERT_FALSE(messageCtx.IsInitialized());
    ASSERT_FALSE(messageCtx.GetDigestService()->IsFinished());
}

TEST_F(MessageAuthnCodeCtx_UT, StartMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    std::vector<std::uint8_t> data;
    data.resize(ipc::MAX_SHM_SIZE + 1);

    auto res = h.setIV(ipc::ReqID::Start, data);
    ASSERT_FALSE(res);
}

TEST_F(MessageAuthnCodeCtx_UT, StartNoIV)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.setIV(ipc::ReqID::Start, {});
    ASSERT_TRUE(res);
}

TEST_F(MessageAuthnCodeCtx_UT, GetDigestMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_2 = 0;
    auto res = h.digest(0);
    ASSERT_FALSE(res);
}

TEST_F(MessageAuthnCodeCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};
    auto ctx = new MessageAuthnCodeCtxImpl{CtxAlgId::GMAC_AES_128,
                                           nullptr,
                                           ipc::Connection::Uptr{ipc.mMock}};

    ASSERT_TRUE(ctx);
    delete ctx;
}

TEST_F(MessageAuthnCodeCtx_UT, FinishBytesMaxAllocationFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};
    CryptoAlgId keyAlgId{KeyAlgId::kAes128};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    CryptoObject::COIdentifier identifier;
    identifier.mCOType = CryptoObjectType::kSymmetricKey;
    identifier.mHandleId = 1;

    CryptoTransform transform = CryptoTransform::kMacVerify;

    EXPECT_CALL(key, GetObjectId).WillRepeatedly(Return(identifier));
    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(ara::crypto::kAllowVerification));
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    std::vector<Signature::Uptrc> sigs;
    for (uint i = 0; i < kCryptoObjectsCount; i++)
    {
        auto isInit = messageCtx.SetKey(key, transform);
        ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();

        auto isStarted = messageCtx.Start(kMemRegion);

        ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
        ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

        auto isUpdated = messageCtx.Update(kMemRegion);
        ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
        ASSERT_TRUE(isUpdated.HasValue());

        auto res = messageCtx.Finish(true);
        if (res.HasValue())
        {
            sigs.push_back(std::move(res).Value());
        }
    }
    auto isInit = messageCtx.SetKey(key, transform);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();

    auto isStarted = messageCtx.Start(kMemRegion);

    ASSERT_TRUE(isStarted) << "Error " << isStarted.Error().Message();
    ASSERT_TRUE(messageCtx.GetDigestService()->IsStarted());

    auto isUpdated = messageCtx.Update(kMemRegion);
    ASSERT_TRUE(isUpdated) << "Error : " << isUpdated.Error().Message();
    ASSERT_TRUE(isUpdated.HasValue());

    auto res = messageCtx.Finish(true);
    ASSERT_FALSE(res);
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_KeyNotAvailable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const auto result = ctx.Verify({}, 0, {}, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidUsageOrder)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_Missing_kAllowVerification)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage)
        .WillOnce(Return(kAllowVerification))
        .WillOnce(Return(kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    const auto result = ctx.Verify({}, 0, {}, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_TransformIsNot_kMacVerify)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification | kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    const auto result = ctx.Verify({}, 0, {}, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_ExpectedMacSmallerThanTruncation)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    const auto result = ctx.Verify({}, 32, {}, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kIncompatibleArguments)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_IvNeededButNotProvided)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    constexpr core::Array<uint8_t, 4> mac{};
    const auto result = ctx.Verify({}, 28, mac, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kMissingArgument)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_InvalidIvSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    constexpr core::Array<uint8_t, 4> iv{};
    const auto result = ctx.Verify({}, 0, {}, iv);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_KeyNotAvailable)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    const auto result = ctx.Generate({}, 0, {}, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidUsageOrder)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_Missing_kAllowSignature)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage)
        .WillOnce(Return(kAllowSignature))
        .WillOnce(Return(kAllowVerification));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    const auto result = ctx.Generate({}, 0, {}, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_TransformIsNot_kMacGenerate)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification | kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    const auto result = ctx.Generate({}, 0, {}, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUsageViolation)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_OutSmallerThanTruncation)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    const auto result = ctx.Generate({}, 32, {}, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInsufficientCapacity)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_IvNeededButNotProvided)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    core::Array<uint8_t, 4> out{};
    const auto result = ctx.Generate({}, 28, out, core::nullopt);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kMissingArgument)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_InvalidIvSize)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    constexpr core::Array<uint8_t, 4> iv{};
    const auto result = ctx.Generate({}, 0, {}, iv);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize)) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_WithoutIv_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::CMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    constexpr core::Array<uint8_t, 32> msg{};
    constexpr core::Array<uint8_t, 4> expectedMac{};
    const auto result = ctx.Verify(msg, expectedMac.size() * 8, expectedMac, core::nullopt);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_WithoutIv_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::CMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    ipc.mTargetMem->buffType.inOutSz_3 = 16;

    constexpr core::Array<uint8_t, 32> msg{};
    core::Array<uint8_t, 32> out{};
    const auto result = ctx.Generate(msg, 32, out, core::nullopt);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_EQ(*result, 16);
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_WithIv_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    ipc.mTargetMem->buffType.inOutSz_3 = 16;

    constexpr core::Array<uint8_t, 32> msg{};
    constexpr core::Array<uint8_t, 4> expectedMac{};
    constexpr core::Array<uint8_t, 12> iv{};
    const auto result = ctx.Verify(msg, expectedMac.size() * 8, expectedMac, iv);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_WithIv_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    ipc.mTargetMem->buffType.inOutSz_3 = 16;

    constexpr core::Array<uint8_t, 32> msg{};
    core::Array<uint8_t, 32> out{};
    constexpr core::Array<uint8_t, 12> iv{};
    const auto result = ctx.Generate(msg, 32, out, iv);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_EQ(*result, 16);
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_Ok_OutSizeIsZero)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    ipc.mTargetMem->buffType.inOutSz_3 = 0;

    constexpr core::Array<uint8_t, 32> msg{};
    core::Array<uint8_t, 32> out{};
    constexpr core::Array<uint8_t, 12> iv{};
    const auto result = ctx.Generate(msg, 32, out, iv);
    ASSERT_TRUE(result) << result.Error().Message();
    ASSERT_EQ(*result, 0);
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_FailToCopyInput)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    constexpr core::Array<uint8_t, 4> expectedMac{};
    constexpr core::Array<uint8_t, 12> iv{};
    const auto result = ctx.Verify({}, expectedMac.size() * 8, expectedMac, iv);
    ASSERT_FALSE(result);
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_FailToCopyExpectedMac)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    constexpr core::Array<uint8_t, 4> msg{};
    constexpr core::Array<uint8_t, 12> iv{};
    const auto result = ctx.Verify(msg, 0, {}, iv);
    ASSERT_FALSE(result);
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_FailToCopyIv)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    constexpr core::Array<uint8_t, 4> msg{};
    constexpr core::Array<uint8_t, 12> expectedMac{};
    const auto result =
        ctx.Verify(msg, expectedMac.size() * 8, expectedMac, ReadOnlyMemRegion{nullptr, 12});
    ASSERT_FALSE(result);
}

TEST_F(MessageAuthnCodeCtx_UT, Verify_IpcRequestFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::CMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowVerification));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacVerify);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    ipc.Send_SetOnce(false);

    constexpr core::Array<uint8_t, 4> msg{};
    constexpr core::Array<uint8_t, 16> expectedMac{};
    const auto result = ctx.Verify(msg, expectedMac.size() * 8, expectedMac, core::nullopt);
    ASSERT_FALSE(result);
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_FailToCopyInput)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    core::Array<uint8_t, 32> out{};
    constexpr core::Array<uint8_t, 12> iv{};
    const auto result = ctx.Generate({}, 32, out, iv);
    ASSERT_FALSE(result);
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_FailToCopyIv)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::GMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    constexpr core::Array<uint8_t, 32> msg{};
    core::Array<uint8_t, 32> out{};
    const auto result = ctx.Generate(msg, 32, out, ReadOnlyMemRegion{nullptr, 12});
    ASSERT_FALSE(result);
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_FailToCopyOutput)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::CMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    ipc.mTargetMem->buffType.inOutSz_3 = 16;

    constexpr core::Array<uint8_t, 32> msg{};
    core::Array<uint8_t, 2> out{};
    const auto result = ctx.Generate(msg, 16, out, core::nullopt);
    ASSERT_FALSE(result);
}

TEST_F(MessageAuthnCodeCtx_UT, Generate_IpcRequestFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl ctx{CtxAlgId::CMAC_AES_128, nullptr, ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockSymmetricKey> key{};

    EXPECT_CALL(key, GetAllowedUsage).WillRepeatedly(Return(kAllowSignature));

    CryptoAlgId keyAlgId{KeyAlgId::kAes128};
    EXPECT_CALL(key, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([keyAlgId]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(keyAlgId)};
            return aPrimitive;
        }));

    {
        const auto result = ctx.SetKey(key, CryptoTransform::kMacGenerate);
        ASSERT_TRUE(result) << result.Error().Message();
    }

    ipc.Send_SetOnce(false);

    constexpr core::Array<uint8_t, 32> msg{};
    core::Array<uint8_t, 32> out{};
    constexpr core::Array<uint8_t, 12> iv{};
    const auto result = ctx.Generate(msg, 32, out, iv);
    ASSERT_FALSE(result);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
