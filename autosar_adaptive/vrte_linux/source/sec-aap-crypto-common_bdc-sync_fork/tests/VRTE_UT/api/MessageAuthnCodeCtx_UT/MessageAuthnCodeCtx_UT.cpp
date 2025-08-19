#include "AlgId.hpp"
#include "BytesUtil.hpp"
#include "IpcHelper.hpp"
#include "MessageAuthnCodeCtxImpl.hpp"
#include "MockRestrictedUseObject.hpp"
#include "MockSecretSeed.hpp"
#include "MockSignature.hpp"
#include "MockSymmetricKey.hpp"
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

TEST(MessageAuthnCodeCtx, NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    auto isInit = messageCtx.IsInitialized();
    ASSERT_FALSE(isInit);
}

TEST(MessageAuthnCodeCtx, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    messageCtx.MyProvider();
    ASSERT_FALSE(false);
}

TEST(MessageAuthnCodeCtx, Check)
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

TEST(MessageAuthnCodeCtx, GetDigestService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    auto digestService = messageCtx.GetDigestService();
    ASSERT_NE(nullptr, digestService);
}

TEST(MessageAuthnCodeCtx, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    auto primitiveId = messageCtx.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST(MessageAuthnCodeCtx, Start_UninitializedContext)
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

TEST(MessageAuthnCodeCtx, Start_Unsupported)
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

TEST(MessageAuthnCodeCtx, Start_InvalidInputSize)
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

TEST(MessageAuthnCodeCtx, Start_Failed)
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

TEST(MessageAuthnCodeCtx, TestAllAlgIDs)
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

TEST(MessageAuthnCodeCtx, Start_Seed_UninitializedContext)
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

TEST(MessageAuthnCodeCtx, Start_Seed_UsageViolation)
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

TEST(MessageAuthnCodeCtx, Start_Seed_Unsupported)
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

TEST(MessageAuthnCodeCtx, Start_Seed_InvalidInputSize)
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

TEST(MessageAuthnCodeCtx, Start_Seed_Failed)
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

TEST(MessageAuthnCodeCtx, Update_RestrictedUseObject_NotStarted)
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

TEST(MessageAuthnCodeCtx, Update_RestrictedUseObject_Failed)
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

TEST(MessageAuthnCodeCtx, Update_ReadOnlyMemRegion_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    auto isUpdated = messageCtx.Update(kMemRegion);

    ASSERT_TRUE(isUpdated.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsStarted());
}

TEST(MessageAuthnCodeCtx, Update_ReadOnlyMemRegion_Failed)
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

TEST(MessageAuthnCodeCtx, Update_uint8t)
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

TEST(MessageAuthnCodeCtx, Finish_NotStarted)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxImpl messageCtx{CtxAlgId::GMAC_AES_128,
                                       nullptr,
                                       ipc::Connection::Uptr{ipc.mMock}};

    auto isFinished = messageCtx.Finish(true);

    ASSERT_TRUE(isFinished.CheckError(CryptoErrorDomain::Errc::kProcessingNotStarted));
    ASSERT_FALSE(messageCtx.GetDigestService()->IsFinished());
}

TEST(MessageAuthnCodeCtx, Finish_NotUpdated)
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

TEST(MessageAuthnCodeCtx, Finish_Failed)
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

TEST(MessageAuthnCodeCtx, GetDigest_NotFinished)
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

TEST(MessageAuthnCodeCtx, GetDigest_UsageViolation)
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

TEST(MessageAuthnCodeCtx, GetDigest_Failed)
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

TEST(MessageAuthnCodeCtx, SetKey_WrongPrimitiveId)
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

TEST(MessageAuthnCodeCtx, SetKey_InvalidCryptoTransform)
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

TEST(MessageAuthnCodeCtx, SetKey_UsageViolation)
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

TEST(MessageAuthnCodeCtx, SetKey_Failed)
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

TEST(MessageAuthnCodeCtx, SetKey_Ok_Transform_kMacVerify)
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

TEST(MessageAuthnCodeCtx, Reset)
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

TEST(MessageAuthnCodeCtx, StartMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    auto res = h.setIV(ipc::ReqID::GmacSetIV, {});
    ASSERT_FALSE(res);
}

TEST(MessageAuthnCodeCtx, GetDigestMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::MacCtx};

    MessageAuthnCodeCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    ipc.mTargetMem->buffType.inOutSz_2 = 0;
    auto res = h.digest(ipc::ReqID::GmacDigest);
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
