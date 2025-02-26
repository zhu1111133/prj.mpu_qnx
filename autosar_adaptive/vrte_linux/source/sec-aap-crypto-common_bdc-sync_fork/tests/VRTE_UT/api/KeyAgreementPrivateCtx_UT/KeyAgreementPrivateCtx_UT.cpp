#include "AlgId.hpp"
#include "IpcHelper.hpp"
#include "KeyAgreementPrivateCtxImpl.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "MockPrivateKey.hpp"
#include "MockPublicKey.hpp"
#include "MockRestrictedUseObject.hpp"
#include "entry_point.h"

static const uint8_t kMessage[9]{0x00};

ara::crypto::ReadOnlyMemRegion memRegion{kMessage, sizeof(kMessage)};

ara::crypto::ReadOnlyMemRegion memRegionInvalid{};

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{

TEST(KeyAgreementPrivateCtx, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    agreementCtx.MyProvider();
    ASSERT_TRUE(true);
}

TEST(KeyAgreementPrivateCtx, NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto isInit = agreementCtx.IsInitialized();
    ASSERT_FALSE(isInit);
}

TEST(KeyAgreementPrivateCtx, GetExtensionService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto extensionService = agreementCtx.GetExtensionService();
    ASSERT_NE(nullptr, extensionService);
}

TEST(KeyAgreementPrivateCtx, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto primitiveId = agreementCtx.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST(KeyAgreementPrivateCtx, AgreeSeed_NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPublicKey> key{};
    ara::core::Optional<AllowedUsageFlags> allowedUsage = ara::crypto::kAllowKdfMaterialAnyUsage;

    auto isAgreed = agreementCtx.AgreeSeed(key, allowedUsage);

    ASSERT_TRUE(isAgreed.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(isAgreed.HasValue());
}

TEST(KeyAgreementPrivateCtx, AgreeSeed_NullIpcConnectionForSeed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};
    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPublicKey> publicKey{};

    NiceMock<MockPrivateKey> privateKey{};

    ara::core::Optional<AllowedUsageFlags> allowedUsage = ara::crypto::kAllowKdfMaterialAnyUsage;

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    EXPECT_CALL(publicKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    auto isInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();

    ipc::ut::ipcConnectionFactoryWillReturnNull = true;
    auto isAgreed = agreementCtx.AgreeSeed(publicKey, allowedUsage);
    ipc::ut::ipcConnectionFactoryWillReturnNull = false;

    ASSERT_FALSE(isAgreed.HasValue());
    ASSERT_TRUE(isAgreed.CheckError(CryptoErrc::kRuntimeFault)) << isAgreed.Error().Message();
}

TEST(KeyAgreementPrivateCtx, AgreeSeed_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPublicKey> publicKey{};

    NiceMock<MockPrivateKey> privateKey{};

    ara::core::Optional<AllowedUsageFlags> allowedUsage = ara::crypto::kAllowKdfMaterialAnyUsage;

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    EXPECT_CALL(publicKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    auto isInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();

    ipc.Send_SetOnce(false);

    auto isAgreed = agreementCtx.AgreeSeed(publicKey, allowedUsage);
    ASSERT_FALSE(isAgreed.HasValue());
    ASSERT_TRUE(isAgreed.CheckError(CryptoErrc::kRuntimeFault));
}

TEST(KeyAgreementPrivateCtx, AgreeSeed_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPublicKey> publicKey{};

    NiceMock<MockPrivateKey> privateKey{};

    ara::core::Optional<AllowedUsageFlags> allowedUsage = ara::crypto::kAllowKdfMaterialAnyUsage;

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    EXPECT_CALL(publicKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    auto isInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();

    auto isAgreed = agreementCtx.AgreeSeed(publicKey, allowedUsage);
    ASSERT_TRUE(isAgreed) << "Error : " << isAgreed.Error().Message();

    isAgreed = agreementCtx.AgreeSeed(publicKey, {});
    ASSERT_TRUE(isAgreed) << "Error : " << isAgreed.Error().Message();
}

TEST(KeyAgreementPrivateCtx, AgreeSeed_IncompatibleObject)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPublicKey> publicKey{};

    NiceMock<MockPrivateKey> privateKey{};

    ara::core::Optional<AllowedUsageFlags> allowedUsage = ara::crypto::kAllowKdfMaterialAnyUsage;

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    EXPECT_CALL(publicKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
        return aPrimitive;
    }));

    auto isInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();

    auto isAgreed = agreementCtx.AgreeSeed(publicKey, allowedUsage);
    ASSERT_FALSE(isAgreed.HasValue());
    ASSERT_TRUE(isAgreed.CheckError(CryptoErrorDomain::Errc::kIncompatibleObject));
}

TEST(KeyAgreementPrivateCtx, AgreeKeyWithKdf_NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeyDerivFuncCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    KeyDerivationFunctionCtxImpl* derivationFunc =
        new KeyDerivationFunctionCtxImpl(KeyAlgId::kRsa2048,
                                         nullptr,
                                         ipc::Connection::Uptr{ipc2.mMock});

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = derivationFunc->SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = derivationFunc->Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc->IsInitialized());

    NiceMock<MockPublicKey> publicKey{};

    core::Optional<ReadOnlyMemRegion> salt = memRegion;
    core::Optional<ReadOnlyMemRegion> ctxLabel = memRegionInvalid;

    CryptoAlgId targetAlgId = CtxAlgId::ECDH_256;

    ara::core::Optional<AllowedUsageFlags> allowedUsage = ara::crypto::kAllowKdfMaterialAnyUsage;
    ara::crypto::AllowedUsageFlags allow = ara::crypto::kAllowKdfMaterialAnyUsage;

    auto isAgreed =
        agreementCtx.AgreeKey(publicKey, derivationFunc, targetAlgId, allow, salt, ctxLabel);

    ASSERT_TRUE(isAgreed.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(isAgreed.HasValue());
    delete derivationFunc;
}

TEST(KeyAgreementPrivateCtx, AgreeKeyWithKdf_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeyDerivFuncCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    KeyDerivationFunctionCtxImpl* derivationFunc =
        new KeyDerivationFunctionCtxImpl(CtxAlgId::ECDH_256,
                                         nullptr,
                                         ipc::Connection::Uptr{ipc2.mMock});

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = derivationFunc->SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = derivationFunc->Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc->IsInitialized());

    NiceMock<MockPublicKey> publicKey{};
    NiceMock<MockPrivateKey> privateKey{};

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    core::Optional<ReadOnlyMemRegion> salt = memRegion;
    core::Optional<ReadOnlyMemRegion> ctxLabel = memRegionInvalid;

    CryptoAlgId targetAlgId = CtxAlgId::ECDH_256;

    ara::core::Optional<AllowedUsageFlags> allowedUsage = ara::crypto::kAllowKdfMaterialAnyUsage;
    ara::crypto::AllowedUsageFlags allow = ara::crypto::kAllowKdfMaterialAnyUsage;

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    EXPECT_CALL(publicKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    auto agreeInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(agreeInit) << "Error " << agreeInit.Error().Message();

    ipc.Send_SetOnce(false);

    auto isAgreed =
        agreementCtx.AgreeKey(publicKey, derivationFunc, targetAlgId, allow, salt, ctxLabel);
    ASSERT_FALSE(isAgreed.HasValue());
    ASSERT_TRUE(isAgreed.CheckError(CryptoErrc::kRuntimeFault));
    delete derivationFunc;
}

TEST(KeyAgreementPrivateCtx, AgreeKeyWithKdf_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    ipc::ut::IpcHelper ipc2{ipc::CtxID::KeyDerivFuncCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    KeyDerivationFunctionCtxImpl* derivationFunc =
        new KeyDerivationFunctionCtxImpl(CtxAlgId::ECDH_256,
                                         nullptr,
                                         ipc::Connection::Uptr{ipc2.mMock});

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    AllowedUsageFlags initAllowedUsage = kAllowDataEncryption;

    auto keyMaterial = derivationFunc->SetSourceKeyMaterial(restrictedObj);
    ASSERT_TRUE(keyMaterial.HasValue()) << "Error : " << keyMaterial.Error().Message();

    auto isInit = derivationFunc->Init(kMessage, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc->IsInitialized());

    NiceMock<MockPublicKey> publicKey{};
    NiceMock<MockPrivateKey> privateKey{};

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    core::Optional<ReadOnlyMemRegion> ctxLabel = memRegionInvalid;

    CryptoAlgId targetAlgId = CtxAlgId::CTR_AES_256;

    ara::core::Optional<AllowedUsageFlags> allowedUsage = ara::crypto::kAllowKdfMaterialAnyUsage;
    ara::crypto::AllowedUsageFlags allow = ara::crypto::kAllowKdfMaterialAnyUsage;

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    EXPECT_CALL(publicKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    ASSERT_FALSE(agreementCtx.IsInitialized());

    auto agreeInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(agreeInit) << "Error " << agreeInit.Error().Message();

    auto isAgreed = agreementCtx.AgreeKey(publicKey,
                                          derivationFunc,
                                          targetAlgId,
                                          allow,
                                          core::nullopt,
                                          ctxLabel);
    ASSERT_TRUE(isAgreed.HasValue());
    ASSERT_TRUE(isAgreed) << "ERROR : " << isAgreed.Error().Message();
    delete derivationFunc;
}

TEST(KeyAgreementPrivateCtx, AgreeKey_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};
    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};
    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));
    NiceMock<MockPublicKey> publicKey{};
    NiceMock<MockPrivateKey> privateKey{};
    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));
    core::Optional<ReadOnlyMemRegion> salt = memRegion;
    core::Optional<ReadOnlyMemRegion> ctxLabel = memRegionInvalid;
    CryptoAlgId targetAlgId = CtxAlgId::ECDH_256;
    ara::core::Optional<AllowedUsageFlags> allowedUsage = ara::crypto::kAllowKdfMaterialAnyUsage;
    ara::crypto::AllowedUsageFlags allow = ara::crypto::kAllowKdfMaterialAnyUsage;
    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));
    EXPECT_CALL(privateKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));
    EXPECT_CALL(publicKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));
    auto agreeInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(agreeInit) << "Error " << agreeInit.Error().Message();
    ipc.Send_SetOnce(false);
    auto isAgreed =
        agreementCtx.AgreeKey(publicKey, core::nullopt, targetAlgId, allow, salt, ctxLabel);
    ASSERT_FALSE(isAgreed.HasValue());
    ASSERT_TRUE(isAgreed.CheckError(CryptoErrc::kRuntimeFault));
}

TEST(KeyAgreementPrivateCtx, AgreeKey_Ok)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};
    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    NiceMock<MockPublicKey> publicKey{};

    NiceMock<MockPrivateKey> privateKey{};
    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    core::Optional<ReadOnlyMemRegion> salt = memRegion;
    core::Optional<ReadOnlyMemRegion> ctxLabel = memRegionInvalid;
    CryptoAlgId targetAlgId = CtxAlgId::CTR_AES_256;
    ara::core::Optional<AllowedUsageFlags> allowedUsage = ara::crypto::kAllowKdfMaterialAnyUsage;
    ara::crypto::AllowedUsageFlags allow = ara::crypto::kAllowKdfMaterialAnyUsage;

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    EXPECT_CALL(publicKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    auto agreeInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(agreeInit) << "Error " << agreeInit.Error().Message();

    auto isAgreed =
        agreementCtx.AgreeKey(publicKey, core::nullopt, targetAlgId, allow, salt, ctxLabel);
    ASSERT_TRUE(isAgreed) << "ERROR : " << isAgreed.Error().Message();

    isAgreed = agreementCtx
                   .AgreeKey(publicKey, core::nullopt, targetAlgId, allow, core::nullopt, ctxLabel);
    ASSERT_TRUE(isAgreed) << "ERROR : " << isAgreed.Error().Message();
}

TEST(KeyAgreementPrivateCtx, AgreeKey_NullIpcConnectionForKey)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};
    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockRestrictedUseObject> restrictedObj;
    EXPECT_CALL(restrictedObj, GetAllowedUsage)
        .WillRepeatedly(
            Return(kAllowKdfMaterial | kAllowDerivedDataEncryption | kAllowDataEncryption));

    NiceMock<MockPublicKey> publicKey{};

    NiceMock<MockPrivateKey> privateKey{};
    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    core::Optional<ReadOnlyMemRegion> salt = memRegion;
    core::Optional<ReadOnlyMemRegion> ctxLabel = memRegionInvalid;
    CryptoAlgId targetAlgId = CtxAlgId::CTR_AES_256;
    ara::core::Optional<AllowedUsageFlags> allowedUsage = ara::crypto::kAllowKdfMaterialAnyUsage;
    ara::crypto::AllowedUsageFlags allow = ara::crypto::kAllowKdfMaterialAnyUsage;

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    EXPECT_CALL(publicKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    auto agreeInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(agreeInit) << "Error " << agreeInit.Error().Message();

    ipc::ut::ipcConnectionFactoryWillReturnNull = true;
    auto isAgreed =
        agreementCtx.AgreeKey(publicKey, core::nullopt, targetAlgId, allow, salt, ctxLabel);
    ipc::ut::ipcConnectionFactoryWillReturnNull = false;

    ASSERT_FALSE(isAgreed.HasValue());
    ASSERT_TRUE(isAgreed.CheckError(CryptoErrc::kRuntimeFault)) << isAgreed.Error().Message();
}

TEST(KeyAgreementPrivateCtx, SetKey_InvalidAllowedUsage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> privateKey{};

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyDiversify));

    ASSERT_FALSE(agreementCtx.IsInitialized());

    auto isInit = agreementCtx.SetKey(privateKey);

    ASSERT_TRUE(isInit.CheckError(CryptoErrorDomain::Errc::kUsageViolation));
    ASSERT_FALSE(agreementCtx.IsInitialized());
}

TEST(KeyAgreementPrivateCtx, SetKey_IncompatibleObject)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> privateKey{};

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa2048)};
            return aPrimitive;
        }));

    auto isInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(isInit.CheckError(CryptoErrc::kIncompatibleObject));
}

TEST(KeyAgreementPrivateCtx, SetKey_Failed)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> privateKey{};

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    ipc.Send_SetOnce(false);

    auto isInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(isInit.CheckError(CryptoErrc::kRuntimeFault));
}

TEST(KeyAgreementPrivateCtx, SetKey_OK)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> privateKey{};

    EXPECT_CALL(privateKey, GetAllowedUsage)
        .WillRepeatedly(Return(ara::crypto::kAllowKeyAgreement));

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId).WillOnce(Invoke([]() -> CryptoPrimitiveId::Uptr {
        CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
        return aPrimitive;
    }));

    ASSERT_FALSE(agreementCtx.IsInitialized());

    auto isInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(isInit) << "Error : " << isInit.Error().Message();
}

TEST(KeyAgreementPrivateCtx, Reset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> privateKey{};

    auto reset = agreementCtx.Reset();
    ASSERT_TRUE(reset.HasValue());
}

TEST(KeyAgreementPrivateCtx, AgreeKeyWithKdfMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    std::vector<uint8_t> salt;
    salt.resize(ipc::MAX_SHM_SIZE + 1);

    std::uint32_t keyId{0};
    ara::crypto::Guid generator;
    std::uint64_t version{0};
    auto res = h.AgreeKeyWithKdf(CtxAlgId::ECDH_256,
                                 KeyAlgId::kAes128,
                                 CtxAlgId::PBKDF2,
                                 kAllowDataEncryption,
                                 salt,
                                 1,
                                 2,
                                 keyId,
                                 generator,
                                 version);
    ASSERT_FALSE(res);
}

TEST(KeyAgreementPrivateCtx, AgreeKeyMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    std::vector<uint8_t> salt;
    salt.resize(ipc::MAX_SHM_SIZE + 1);

    std::uint32_t keyId{0};
    ara::crypto::Guid generator;
    std::uint64_t version{0};
    auto res = h.AgreeKey(CtxAlgId::ECDH_256,
                          KeyAlgId::kAes128,
                          kAllowDataEncryption,
                          salt,
                          1,
                          keyId,
                          generator,
                          version);
    ASSERT_FALSE(res);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
