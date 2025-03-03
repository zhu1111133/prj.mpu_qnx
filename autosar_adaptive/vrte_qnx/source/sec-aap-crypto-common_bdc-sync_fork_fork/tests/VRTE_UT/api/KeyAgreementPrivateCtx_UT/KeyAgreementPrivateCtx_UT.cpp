/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AlgId.hpp"
#include "IpcHelper.hpp"
#include "KeyAgreementPrivateCtxImpl.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "MockPrivateKey.hpp"
#include "MockPublicKey.hpp"
#include "MockRestrictedUseObject.hpp"
#include "ObjectAllocator.hpp"
#include "entry_point.h"
namespace
{
constexpr std::array<uint8_t, 9> kSalt{};

}

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class KeyAgreementPrivateCtx_UT : public testing::Test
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

TEST_F(KeyAgreementPrivateCtx_UT, MyProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    agreementCtx.MyProvider();
    ASSERT_TRUE(true);
}

TEST_F(KeyAgreementPrivateCtx_UT, NotInitialized)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto isInit = agreementCtx.IsInitialized();
    ASSERT_FALSE(isInit);
}

TEST_F(KeyAgreementPrivateCtx_UT, GetExtensionService)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto extensionService = agreementCtx.GetExtensionService();
    ASSERT_NE(nullptr, extensionService);
}

TEST_F(KeyAgreementPrivateCtx_UT, GetCryptoPrimitiveId)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    auto primitiveId = agreementCtx.GetCryptoPrimitiveId();
    ASSERT_NE(nullptr, primitiveId);
}

TEST_F(KeyAgreementPrivateCtx_UT, AgreeSeed_NotInitialized)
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

TEST_F(KeyAgreementPrivateCtx_UT, AgreeSeed_NullIpcConnectionForSeed)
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

TEST_F(KeyAgreementPrivateCtx_UT, AgreeSeed_Failed)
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

TEST_F(KeyAgreementPrivateCtx_UT, AgreeSeed_OK)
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

TEST_F(KeyAgreementPrivateCtx_UT, AgreeSeed_IncompatibleObject)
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

TEST_F(KeyAgreementPrivateCtx_UT, AgreeKeyWithKdf_NotInitialized)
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

    auto isInit = derivationFunc->Init(kSalt, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc->IsInitialized());

    NiceMock<MockPublicKey> publicKey{};

    CryptoAlgId targetAlgId = CtxAlgId::ECDH_256;

    ara::crypto::AllowedUsageFlags allow = ara::crypto::kAllowKdfMaterialAnyUsage;

    auto isAgreed = agreementCtx.AgreeKey(publicKey, derivationFunc, targetAlgId, allow, kSalt, {});

    ASSERT_TRUE(isAgreed.CheckError(CryptoErrorDomain::Errc::kUninitializedContext));
    ASSERT_FALSE(isAgreed.HasValue());
    delete derivationFunc;
}

TEST_F(KeyAgreementPrivateCtx_UT, AgreeKeyWithKdf_Failed)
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

    auto isInit = derivationFunc->Init(kSalt, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc->IsInitialized());

    NiceMock<MockPublicKey> publicKey{};
    NiceMock<MockPrivateKey> privateKey{};

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    CryptoAlgId targetAlgId = CtxAlgId::ECDH_256;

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

    auto isAgreed = agreementCtx.AgreeKey(publicKey, derivationFunc, targetAlgId, allow, kSalt, {});
    ASSERT_FALSE(isAgreed.HasValue());
    ASSERT_TRUE(isAgreed.CheckError(CryptoErrc::kRuntimeFault));
    delete derivationFunc;
}

TEST_F(KeyAgreementPrivateCtx_UT, AgreeKeyWithKdf_Ok)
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

    auto isInit = derivationFunc->Init(kSalt, KeyAlgId::kAes128, initAllowedUsage);

    ASSERT_TRUE(isInit.HasValue()) << "Error :  " << isInit.Error().Message();
    ASSERT_TRUE(derivationFunc->IsInitialized());

    NiceMock<MockPublicKey> publicKey{};
    NiceMock<MockPrivateKey> privateKey{};

    EXPECT_CALL(privateKey, GetCryptoPrimitiveId)
        .WillRepeatedly(Invoke([]() -> CryptoPrimitiveId::Uptr {
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kCurve25519)};
            return aPrimitive;
        }));

    CryptoAlgId targetAlgId = CtxAlgId::CTR_AES_256;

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

    auto isAgreed =
        agreementCtx.AgreeKey(publicKey, derivationFunc, targetAlgId, allow, core::nullopt, {});
    ASSERT_TRUE(isAgreed.HasValue());
    ASSERT_TRUE(isAgreed) << "ERROR : " << isAgreed.Error().Message();
    delete derivationFunc;
}

TEST_F(KeyAgreementPrivateCtx_UT, AgreeKey_Failed)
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

    CryptoAlgId targetAlgId = CtxAlgId::ECDH_256;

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

    auto isAgreed = agreementCtx.AgreeKey(publicKey, core::nullopt, targetAlgId, allow, kSalt, {});
    ASSERT_FALSE(isAgreed.HasValue());
    ASSERT_TRUE(isAgreed.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(KeyAgreementPrivateCtx_UT, AgreeKey_Ok)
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

    CryptoAlgId targetAlgId = CtxAlgId::CTR_AES_256;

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

    auto isAgreed = agreementCtx.AgreeKey(publicKey, core::nullopt, targetAlgId, allow, kSalt, {});
    ASSERT_TRUE(isAgreed) << "ERROR : " << isAgreed.Error().Message();

    isAgreed =
        agreementCtx.AgreeKey(publicKey, core::nullopt, targetAlgId, allow, core::nullopt, {});
    ASSERT_TRUE(isAgreed) << "ERROR : " << isAgreed.Error().Message();
}

TEST_F(KeyAgreementPrivateCtx_UT, AgreeKey_IncompatibleObject)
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

    CryptoAlgId targetAlgId = CtxAlgId::CTR_AES_256;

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
            CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(KeyAlgId::kRsa4096)};
            return aPrimitive;
        }));

    auto agreeInit = agreementCtx.SetKey(privateKey);
    ASSERT_TRUE(agreeInit) << "Error " << agreeInit.Error().Message();

    auto isAgreed = agreementCtx.AgreeKey(publicKey, core::nullopt, targetAlgId, allow, kSalt, {});
    ASSERT_TRUE(isAgreed.CheckError(CryptoErrc::kIncompatibleObject))
        << "ERROR : " << isAgreed.Error().Message();
}

TEST_F(KeyAgreementPrivateCtx_UT, AgreeKey_NullIpcConnectionForKey)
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

    CryptoAlgId targetAlgId = CtxAlgId::CTR_AES_256;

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
    auto isAgreed = agreementCtx.AgreeKey(publicKey, core::nullopt, targetAlgId, allow, kSalt, {});
    ipc::ut::ipcConnectionFactoryWillReturnNull = false;

    ASSERT_FALSE(isAgreed.HasValue());
    ASSERT_TRUE(isAgreed.CheckError(CryptoErrc::kRuntimeFault)) << isAgreed.Error().Message();
}

TEST_F(KeyAgreementPrivateCtx_UT, SetKey_InvalidAllowedUsage)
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

TEST_F(KeyAgreementPrivateCtx_UT, SetKey_IncompatibleObject)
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

TEST_F(KeyAgreementPrivateCtx_UT, SetKey_Failed)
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

TEST_F(KeyAgreementPrivateCtx_UT, SetKey_OK)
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

TEST_F(KeyAgreementPrivateCtx_UT, Reset)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxImpl agreementCtx{CtxAlgId::ECDH_256,
                                            nullptr,
                                            ipc::Connection::Uptr{ipc.mMock}};

    NiceMock<MockPrivateKey> privateKey{};

    auto reset = agreementCtx.Reset();
    ASSERT_TRUE(reset.HasValue());
}

TEST_F(KeyAgreementPrivateCtx_UT, AgreeKeyWithKdfMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    std::vector<uint8_t> salt;
    salt.resize(ipc::MAX_SHM_SIZE + 1);

    ara::crypto::Guid generator;

    CryptoObject::COIdentifier coid;
    coid.mHandleId = 0U;
    coid.mCouid.mGeneratorUid = generator;
    coid.mCouid.mVersionStamp = 0U;

    auto res = h.AgreeKeyWithKdf(KeyAlgId::kAes128,
                                 CtxAlgId::PBKDF2,
                                 kAllowDataEncryption,
                                 salt,
                                 1,
                                 2,
                                 coid);
    ASSERT_FALSE(res);
}

TEST_F(KeyAgreementPrivateCtx_UT, AgreeKeyMemCopyFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};

    KeyAgreementPrivateCtxHandler h{ipc::Connection::Uptr{ipc.mMock}};

    std::vector<uint8_t> salt;
    salt.resize(ipc::MAX_SHM_SIZE + 1);

    ara::crypto::Guid generator;

    CryptoObject::COIdentifier coid;
    coid.mHandleId = 0U;
    coid.mCouid.mGeneratorUid = generator;
    coid.mCouid.mVersionStamp = 0U;

    auto res = h.AgreeKey(KeyAlgId::kAes128, kAllowDataEncryption, salt, 1, coid);
    ASSERT_FALSE(res);
}

TEST_F(KeyAgreementPrivateCtx_UT, OperatorNewDelete)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::KeyAgreeCtx};
    auto ctx = new KeyAgreementPrivateCtxImpl{CtxAlgId::ECDH_256,
                                              nullptr,
                                              ipc::Connection::Uptr{ipc.mMock}};
    ASSERT_TRUE(ctx);
    delete ctx;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
