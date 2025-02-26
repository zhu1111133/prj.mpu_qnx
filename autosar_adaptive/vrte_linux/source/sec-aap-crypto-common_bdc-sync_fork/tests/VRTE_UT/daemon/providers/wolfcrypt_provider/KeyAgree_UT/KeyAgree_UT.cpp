#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "MockIRamKeyContainer.hpp"
#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "datastore/DataStore.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/KeyAgreeImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto;

class DaemonWolfsslKeyAgree : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
};

TEST_F(DaemonWolfsslKeyAgree, SetKey)
{
    std::uint32_t privKeyId = 1;
    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, ContentPropsFails)
{
    std::uint32_t privKeyId = 1;
    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::DUMMY_CP;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(ara::core::Result<CryptoMaterialContentProps>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto setKeyRes = keyAgree.SetKey(privKeyId);
    ASSERT_EQ(setKeyRes, CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslKeyAgree, SetKeyDifferentProvider)
{
    std::uint32_t privKeyId = 1;
    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kIncompatibleObject);
}

TEST_F(DaemonWolfsslKeyAgree, SetInvalidIdForKey)
{
    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(keyAgree.SetKey(42), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeKeyECDH256)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algIdEcdh256 = CtxAlgId::ECDH_256;
    ara::crypto::CryptoAlgId kdfAlgId = CtxAlgId::PBKDF2_SHA_1;
    std::uint64_t kdfId = 0;
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterial};
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    std::uint32_t keyId;
    ara::crypto::CryptoAlgId incorrectAlgId = KeyAlgId::kRsa2048;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    datastore::GetInstance().Kdf.Add(kdfId);

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    ASSERT_NE(keyAgree.AgreeKeyWithKdf(incorrectAlgId,
                                       incorrectAlgId,
                                       kdfAlgId,
                                       allowedUsage,
                                       nullptr,
                                       0,
                                       pubKeyId,
                                       kdfId,
                                       keyId,
                                       keyGeneratorGuid,
                                       keyVersionStamp),
              CryptoErrc::kNoError);

    ASSERT_EQ(keyAgree.AgreeKeyWithKdf(algIdEcdh256,
                                       algIdEcdh256,
                                       kdfAlgId,
                                       allowedUsage,
                                       nullptr,
                                       0,
                                       pubKeyId,
                                       kdfId,
                                       keyId,
                                       keyGeneratorGuid,
                                       keyVersionStamp),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeKeyFailedDefault)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId kdfAlgId = CtxAlgId::PBKDF2_SHA_1;
    std::uint64_t kdfId = 0;
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterial};
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    std::uint32_t keyId;
    ara::crypto::CryptoAlgId incorrectAlgId = KeyAlgId::kRsa2048;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    datastore::GetInstance().Kdf.Add(kdfId);

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    ASSERT_NE(keyAgree.AgreeKeyWithKdf(incorrectAlgId,
                                       incorrectAlgId,
                                       kdfAlgId,
                                       allowedUsage,
                                       nullptr,
                                       0,
                                       pubKeyId,
                                       kdfId,
                                       keyId,
                                       keyGeneratorGuid,
                                       keyVersionStamp),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeKeyECDHWithSalt)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algIdEcdh256 = CtxAlgId::ECDH_256;
    ara::crypto::CryptoAlgId kdfAlgId = CtxAlgId::PBKDF2_SHA_1;
    std::uint64_t kdfId = 0;
    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterial};
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    std::uint32_t keyId;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    ASSERT_EQ(keyAgree.AgreeKeyWithKdf(algIdEcdh256,
                                       algIdEcdh256,
                                       kdfAlgId,
                                       allowedUsage,
                                       salt,
                                       sizeof(salt),
                                       pubKeyId,
                                       kdfId,
                                       keyId,
                                       keyGeneratorGuid,
                                       keyVersionStamp),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeKeyFailedSetPublicKey)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algIdEcdh256 = CtxAlgId::ECDH_256;
    ara::crypto::CryptoAlgId kdfAlgId = CtxAlgId::PBKDF2_SHA_1;
    std::uint64_t kdfId = 0;
    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterial};
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    std::uint32_t keyId;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource)));

    auto res = keyAgree.AgreeKeyWithKdf(algIdEcdh256,
                                        algIdEcdh256,
                                        kdfAlgId,
                                        allowedUsage,
                                        salt,
                                        sizeof(salt),
                                        pubKeyId,
                                        kdfId,
                                        keyId,
                                        keyGeneratorGuid,
                                        keyVersionStamp);
    ASSERT_NE(res, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeKeyFailedCurve)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algIdEcdh256 = CtxAlgId::ECDH_256;
    ara::crypto::CryptoAlgId kdfAlgId = CtxAlgId::PBKDF2_SHA_1;
    std::uint64_t kdfId = 0;
    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterial};
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    std::uint32_t keyId;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));

    auto res = keyAgree.AgreeKeyWithKdf(algIdEcdh256,
                                        algIdEcdh256,
                                        kdfAlgId,
                                        allowedUsage,
                                        salt,
                                        sizeof(salt),
                                        pubKeyId,
                                        kdfId,
                                        keyId,
                                        keyGeneratorGuid,
                                        keyVersionStamp);
    ASSERT_NE(res, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeKeyFailedAlgId)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId wrongAlgId = CtxAlgId::ECB_AES_128_PKCS7;
    ara::crypto::CryptoAlgId kdfAlgId = CtxAlgId::PBKDF2_SHA_1;
    std::uint64_t kdfId = 0;
    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterial};
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    std::uint32_t keyId;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource)));

    auto res = keyAgree.AgreeKeyWithKdf(wrongAlgId,
                                        wrongAlgId,
                                        kdfAlgId,
                                        allowedUsage,
                                        salt,
                                        sizeof(salt),
                                        pubKeyId,
                                        kdfId,
                                        keyId,
                                        keyGeneratorGuid,
                                        keyVersionStamp);
    ASSERT_NE(res, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeSeedECDH)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algIdEcdh256 = CtxAlgId::ECDH_256;
    ara::crypto::CryptoAlgId incorrectAlgId = KeyAlgId::kRsa2048;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    ASSERT_NE(keyAgree.AgreeSeed(incorrectAlgId, pubKeyId, kAllowKdfMaterial, pubKeyId),
              CryptoErrc::kNoError);

    ASSERT_EQ(keyAgree.AgreeSeed(algIdEcdh256, pubKeyId, kAllowKdfMaterial, pubKeyId),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeSeedECDHKspError)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algIdEcdh256 = CtxAlgId::ECDH_256;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));

    ASSERT_EQ(keyAgree.AgreeSeed(algIdEcdh256, pubKeyId, kAllowKdfMaterial, pubKeyId),
              CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeSeedFailedCurvePrivateKey)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algId = CtxAlgId::ECDH_256;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));

    ASSERT_NE(keyAgree.AgreeSeed(algId, pubKeyId, kAllowKdfMaterial, pubKeyId),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeSeedFailedCurvePublicKey)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algId = CtxAlgId::ECDH_256;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    ON_CALL(mKsp, GetCryptoObjectData)
        .WillByDefault(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .Times(2)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>(
            IKeyStorageProvider::CryptoMaterialDataType())));

    ASSERT_NE(keyAgree.AgreeSeed(algId, pubKeyId, kAllowKdfMaterial, pubKeyId),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeSeedFailedCurveInitPublicKey)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algId = CtxAlgId::ECDH_256;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>(
            IKeyStorageProvider::CryptoMaterialDataType())));

    EXPECT_CALL(mWolfssl, wc_curve25519_init).WillOnce(Return(-1));

    ASSERT_NE(keyAgree.AgreeSeed(algId, pubKeyId, kAllowKdfMaterial, pubKeyId),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeSeedFailedCurveInitPrivateKey)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algId = CtxAlgId::ECDH_256;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>(
            IKeyStorageProvider::CryptoMaterialDataType())));

    ON_CALL(mWolfssl, wc_curve25519_init).WillByDefault(Return(-1));

    Expectation defaultCurve25519Init =
        EXPECT_CALL(mWolfssl, wc_curve25519_init).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_curve25519_init).After(defaultCurve25519Init);

    ASSERT_NE(keyAgree.AgreeSeed(algId, pubKeyId, kAllowKdfMaterial, pubKeyId),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeSeedFailedCurveImportPublicKey)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algId = CtxAlgId::ECDH_256;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>(
            IKeyStorageProvider::CryptoMaterialDataType())));

    EXPECT_CALL(mWolfssl, wc_curve25519_import_public_ex).WillOnce(Return(-1));

    ASSERT_NE(keyAgree.AgreeSeed(algId, pubKeyId, kAllowKdfMaterial, pubKeyId),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeSeedFailedCurveImportPrivateKey)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algId = CtxAlgId::ECDH_256;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>(
            IKeyStorageProvider::CryptoMaterialDataType())));

    EXPECT_CALL(mWolfssl, wc_curve25519_import_private_ex).WillOnce(Return(-1));

    ASSERT_NE(keyAgree.AgreeSeed(algId, pubKeyId, kAllowKdfMaterial, pubKeyId),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeSeedFailedCurveSharedSecret)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algId = CtxAlgId::ECDH_256;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>(
            IKeyStorageProvider::CryptoMaterialDataType())));

    EXPECT_CALL(mWolfssl, wc_curve25519_shared_secret_ex).WillOnce(Return(-1));

    ASSERT_NE(keyAgree.AgreeSeed(algId, pubKeyId, kAllowKdfMaterial, pubKeyId),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyAgree, AgreeSeedFailedCurveInsertCryptoObject)
{
    std::uint32_t privKeyId = 1;
    std::uint32_t pubKeyId = 2;
    ara::crypto::CryptoAlgId algId = CtxAlgId::ECDH_256;

    providers::wolfcrypt_provider::KeyAgreeImpl keyAgree{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(keyAgree.SetKey(privKeyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>(
            IKeyStorageProvider::CryptoMaterialDataType())));

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(keyAgree.AgreeSeed(algId, pubKeyId, kAllowKdfMaterial, pubKeyId),
              CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
