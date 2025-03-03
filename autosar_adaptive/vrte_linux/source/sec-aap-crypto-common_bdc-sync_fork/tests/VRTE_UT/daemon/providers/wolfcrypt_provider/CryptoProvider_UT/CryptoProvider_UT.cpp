#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "AlgIdFuncs.hpp"
#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "ara/crypto/cryp/cryobj/crypto_object.h"
#include "datastore/DataStore.hpp"
#include "providers/wolfcrypt_provider/CryptoProviderImpl.hpp"
#include "providers/wolfcrypt_provider/SHEImpl.hpp"
#include "util/BytesUtil.hpp"

#include "UT_Utils.hpp"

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
using namespace api::utils;

class DaemonWolfsslCryptoProvider : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
};

TEST_F(DaemonWolfsslCryptoProvider, GenerateSymmetricKeyUnsupportedAlgId)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    cryp::CryptoObject::COIdentifier coid;

    ASSERT_EQ(
        provider
            .GenerateSymmetricKey(16, KeyAlgId::kRsa2048, kAllowDataEncryption, true, true, coid),
        CryptoErrc::kUnsupported);
}

TEST_F(DaemonWolfsslCryptoProvider, GenerateSymmetricKeyAes)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const std::vector<CryptoAlgId> algIds = {
        KeyAlgId::kAes128,
        KeyAlgId::kAes192,
        KeyAlgId::kAes256,
    };

    for (auto algId: algIds)
    {
        const auto keySize = KeySizeFromAlgId(algId);

        keys::KeySlotContentProps expectedContentProps;
        expectedContentProps.mAlgId = algId;
        expectedContentProps.mObjectSize = keySize;
        expectedContentProps.mContentAllowedUsage = kAllowDataEncryption;
        expectedContentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;

        ara::crypto::cryp::CryptoObject::COIdentifier coid;

        std::vector<uint8_t> expectedKeyMaterial;
        expectedKeyMaterial.insert(expectedKeyMaterial.begin(), keySize, uint8_t(1));

        EXPECT_CALL(mWolfssl, wc_RNG_GenerateBlock)
            .WillOnce(Invoke([expectedKeyMaterial, keySize](WC_RNG*, byte* out, word32 sz) -> int {
                if (sz != keySize)
                {
                    return -1;
                }
                std::memcpy(out, expectedKeyMaterial.data(), sz);
                return 0;
            }));

        const std::uint32_t expectedKeyId = 23;

        std::uint8_t keyMaterialFromKsp[keySize];
        ara::crypto::keys::KeySlotContentProps contentPropsFromKsp;
        EXPECT_CALL(mKsp, InsertCryptoObject)
            .WillOnce(
                Invoke([expectedKeyId, keySize, &keyMaterialFromKsp, &contentPropsFromKsp](
                           const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
                               contentProps,
                           const std::uint8_t* keyData,
                           size_t keyDataSize) -> core::Result<ResourceId> {
                    if (keyDataSize != keySize)
                    {
                        return core::Result<ResourceId>::FromError(CryptoErrc::kInvalidInputSize);
                    }
                    std::memcpy(keyMaterialFromKsp, keyData, keyDataSize);
                    contentPropsFromKsp = contentProps;
                    return {expectedKeyId};
                }));

        ASSERT_EQ(provider.GenerateSymmetricKey(expectedContentProps.mObjectSize,
                                                expectedContentProps.mAlgId,
                                                expectedContentProps.mContentAllowedUsage,
                                                true,
                                                true,
                                                coid),
                  CryptoErrc::kNoError)
            << "algId=" << algId;

        ASSERT_EQ(coid.mHandleId, expectedKeyId) << "algId=" << algId;
        ASSERT_FALSE(coid.mCouid.IsNil()) << "algId=" << algId;

        ASSERT_TRUE(bytes::eq(expectedKeyMaterial.data(), keySize, keyMaterialFromKsp, keySize))
            << "algId=" << algId;

        expectedContentProps.mObjectUid = coid.mCouid;
        contentPropsFromKsp.mObjectUid = coid.mCouid;

        ASSERT_EQ(contentPropsFromKsp, expectedContentProps) << "algId=" << algId;
    }
}

TEST_F(DaemonWolfsslCryptoProvider, GenerateSymmetricKeyAesFailToGenerateKey)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, wc_RNG_GenerateBlock).WillOnce(Return(-1));

    cryp::CryptoObject::COIdentifier coid;
    ASSERT_NE(
        provider
            .GenerateSymmetricKey(16, KeyAlgId::kAes128, kAllowDataEncryption, true, true, coid),
        CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, GenerateSymmetricKeyAesFailToInsertKeyIntoKsp)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    cryp::CryptoObject::COIdentifier coid;
    ASSERT_NE(
        provider
            .GenerateSymmetricKey(16, KeyAlgId::kAes128, kAllowDataEncryption, true, true, coid),
        CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyRsa)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const std::size_t keySize = 256;

    keys::KeySlotContentProps expectedContentProps;
    expectedContentProps.mAlgId = KeyAlgId::kRsa2048;
    expectedContentProps.mObjectSize = keySize;
    expectedContentProps.mContentAllowedUsage = kAllowDataEncryption;

    keys::KeySlotContentProps expectedPrivContentProps = expectedContentProps;
    expectedPrivContentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

    keys::KeySlotContentProps expectedPubContentProps = expectedContentProps;
    expectedPubContentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;

    std::uint8_t
        expectedPrivKeyMaterial[keySize]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    EXPECT_CALL(mWolfssl, wc_RsaKeyToDer)
        .WillOnce(Invoke([expectedPrivKeyMaterial](RsaKey*, byte* output, word32 inLen) -> int {
            inLen /= 8;
            if (inLen != keySize)
            {
                return -1;
            }
            std::memcpy(output, expectedPrivKeyMaterial, inLen);
            return keySize;
        }));

    std::uint8_t
        expectedPubKeyMaterial[keySize]{15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};

    EXPECT_CALL(mWolfssl, wc_RsaKeyToPublicDer)
        .WillOnce(Invoke([expectedPubKeyMaterial](RsaKey*, byte* output, word32 inLen) -> int {
            inLen /= 8;
            if (inLen != keySize)
            {
                return -1;
            }
            std::memcpy(output, expectedPubKeyMaterial, inLen);
            return keySize;
        }));

    const std::uint32_t expectedPrivKeyId = 23;
    const std::uint32_t expectedPubKeyId = 42;

    std::uint8_t privKeyMaterialFromKsp[keySize];
    ara::crypto::keys::KeySlotContentProps privContentPropsFromKsp;

    std::uint8_t pubKeyMaterialFromKsp[keySize];
    ara::crypto::keys::KeySlotContentProps pubContentPropsFromKsp;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillRepeatedly(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
                           contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize) -> core::Result<ResourceId> {
                if (keyDataSize != keySize)
                {
                    return core::Result<ResourceId>::FromError(CryptoErrc::kInvalidInputSize);
                }
                if (contentProps.mObjectType == CryptoObjectType::kPrivateKey)
                {
                    std::memcpy(privKeyMaterialFromKsp, keyData, keyDataSize);
                    privContentPropsFromKsp = contentProps;
                    return {expectedPrivKeyId};
                }
                if (contentProps.mObjectType == CryptoObjectType::kPublicKey)
                {
                    std::memcpy(pubKeyMaterialFromKsp, keyData, keyDataSize);
                    pubContentPropsFromKsp = contentProps;
                    return {expectedPubKeyId};
                }
                return core::Result<ResourceId>::FromError(CryptoErrc::kInvalidArgument);
            }));

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;
    ASSERT_EQ(provider.GeneratePrivateKey(keySize,
                                          expectedContentProps.mAlgId,
                                          expectedContentProps.mContentAllowedUsage,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    ASSERT_EQ(privKeyActualSize, keySize);
    ASSERT_EQ(pubKeyActualSize, keySize);
    ASSERT_EQ(privKeyId, expectedPrivKeyId);
    ASSERT_EQ(pubKeyId, expectedPubKeyId);
    ASSERT_FALSE(couid.IsNil());

    ASSERT_TRUE(
        api::utils::bytes::eq(expectedPrivKeyMaterial, keySize, privKeyMaterialFromKsp, keySize));

    ASSERT_TRUE(
        api::utils::bytes::eq(expectedPubKeyMaterial, keySize, pubKeyMaterialFromKsp, keySize));

    expectedPrivContentProps.mObjectUid = couid;
    privContentPropsFromKsp.mObjectUid = couid;
    ASSERT_EQ(privContentPropsFromKsp, expectedPrivContentProps);

    expectedPubContentProps.mObjectUid = couid;
    pubContentPropsFromKsp.mObjectUid = couid;
    ASSERT_EQ(pubContentPropsFromKsp, expectedPubContentProps);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyRsaWolfsslFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(256,
                                          KeyAlgId::kRsa2048,
                                          kAllowDataEncryption,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_MakeRsaKey).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(256,
                                          KeyAlgId::kRsa2048,
                                          kAllowDataEncryption,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_MakeRsaKey).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_RsaKeyToDer).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(256,
                                          KeyAlgId::kRsa2048,
                                          kAllowDataEncryption,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_RsaKeyToDer).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_RsaKeyToPublicDer).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(256,
                                          KeyAlgId::kRsa2048,
                                          kAllowDataEncryption,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyRsaKspInsertFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&,
                       const std::uint8_t*,
                       size_t) -> core::Result<ResourceId> {
                return core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource);
            }));

    ASSERT_NE(provider.GeneratePrivateKey(256,
                                          KeyAlgId::kRsa2048,
                                          kAllowDataEncryption,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillRepeatedly(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
                           contentProps,
                       const std::uint8_t*,
                       size_t) -> core::Result<ResourceId> {
                if (contentProps.mObjectType == CryptoObjectType::kPublicKey)
                    return core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource);
                return {0};
            }));

    ASSERT_NE(provider.GeneratePrivateKey(256,
                                          KeyAlgId::kRsa2048,
                                          kAllowDataEncryption,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyCurve25519)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const std::size_t keySize = CURVE25519_KEYSIZE;

    keys::KeySlotContentProps expectedContentProps;
    expectedContentProps.mAlgId = KeyAlgId::kCurve25519;
    expectedContentProps.mObjectSize = keySize;
    expectedContentProps.mContentAllowedUsage = kAllowDataEncryption;

    keys::KeySlotContentProps expectedPrivContentProps = expectedContentProps;
    expectedPrivContentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

    keys::KeySlotContentProps expectedPubContentProps = expectedContentProps;
    expectedPubContentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;

    std::uint8_t
        expectedPrivKeyMaterial[keySize]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    EXPECT_CALL(mWolfssl, wc_curve25519_export_private_raw_ex)
        .WillOnce(Invoke([expectedPrivKeyMaterial](curve25519_key*,
                                                   byte* out,
                                                   word32* outLen,
                                                   int endian) -> int {
            if (*outLen < keySize)
            {
                return -1;
            }
            std::memcpy(out, expectedPrivKeyMaterial, keySize);
            *outLen = keySize;
            return 0;
        }));

    std::uint8_t
        expectedPubKeyMaterial[keySize]{15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};

    EXPECT_CALL(mWolfssl, wc_curve25519_export_public_ex)
        .WillOnce(Invoke([expectedPubKeyMaterial](curve25519_key*,
                                                  byte* out,
                                                  word32* outLen,
                                                  int endian) -> int {
            if (*outLen < keySize)
            {
                return -1;
            }
            std::memcpy(out, expectedPubKeyMaterial, keySize);
            *outLen = keySize;
            return 0;
        }));

    const std::uint32_t expectedPrivKeyId = 23;
    const std::uint32_t expectedPubKeyId = 42;

    std::uint8_t privKeyMaterialFromKsp[keySize];
    ara::crypto::keys::KeySlotContentProps privContentPropsFromKsp;

    std::uint8_t pubKeyMaterialFromKsp[keySize];
    ara::crypto::keys::KeySlotContentProps pubContentPropsFromKsp;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillRepeatedly(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
                           contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize) -> core::Result<ResourceId> {
                if (keyDataSize != keySize)
                {
                    return core::Result<ResourceId>::FromError(CryptoErrc::kInvalidInputSize);
                }
                if (contentProps.mObjectType == CryptoObjectType::kPrivateKey)
                {
                    std::memcpy(privKeyMaterialFromKsp, keyData, keyDataSize);
                    privContentPropsFromKsp = contentProps;
                    return {expectedPrivKeyId};
                }
                if (contentProps.mObjectType == CryptoObjectType::kPublicKey)
                {
                    std::memcpy(pubKeyMaterialFromKsp, keyData, keyDataSize);
                    pubContentPropsFromKsp = contentProps;
                    return {expectedPubKeyId};
                }
                return core::Result<ResourceId>::FromError(CryptoErrc::kInvalidArgument);
            }));

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;
    ASSERT_EQ(provider.GeneratePrivateKey(keySize,
                                          expectedContentProps.mAlgId,
                                          expectedContentProps.mContentAllowedUsage,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);
    ASSERT_EQ(privKeyActualSize, keySize);
    ASSERT_EQ(pubKeyActualSize, keySize);
    ASSERT_EQ(privKeyId, expectedPrivKeyId);
    ASSERT_EQ(pubKeyId, expectedPubKeyId);
    ASSERT_FALSE(couid.IsNil());

    ASSERT_TRUE(
        api::utils::bytes::eq(expectedPrivKeyMaterial, keySize, privKeyMaterialFromKsp, keySize));

    ASSERT_TRUE(
        api::utils::bytes::eq(expectedPubKeyMaterial, keySize, pubKeyMaterialFromKsp, keySize));

    expectedPrivContentProps.mObjectUid = couid;
    privContentPropsFromKsp.mObjectUid = couid;
    ASSERT_EQ(privContentPropsFromKsp, expectedPrivContentProps);

    expectedPubContentProps.mObjectUid = couid;
    pubContentPropsFromKsp.mObjectUid = couid;
    ASSERT_EQ(pubContentPropsFromKsp, expectedPubContentProps);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyCurve25519WolfsslFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;

    EXPECT_CALL(mWolfssl, wc_curve25519_init).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(CURVE25519_KEYSIZE,
                                          KeyAlgId::kCurve25519,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_curve25519_init).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_curve25519_make_key).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(CURVE25519_KEYSIZE,
                                          KeyAlgId::kCurve25519,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_curve25519_make_key).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_curve25519_export_private_raw_ex).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(CURVE25519_KEYSIZE,
                                          KeyAlgId::kCurve25519,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_curve25519_export_private_raw_ex).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_curve25519_export_public_ex).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(CURVE25519_KEYSIZE,
                                          KeyAlgId::kCurve25519,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyCurve25519KspInsertFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&,
                       const std::uint8_t*,
                       size_t) -> core::Result<ResourceId> {
                return core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource);
            }));

    ASSERT_NE(provider.GeneratePrivateKey(CURVE25519_KEYSIZE,
                                          KeyAlgId::kCurve25519,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillRepeatedly(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
                           contentProps,
                       const std::uint8_t*,
                       size_t) -> core::Result<ResourceId> {
                if (contentProps.mObjectType == CryptoObjectType::kPublicKey)
                    return core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource);
                return {0};
            }));

    ASSERT_NE(provider.GeneratePrivateKey(CURVE25519_KEYSIZE,
                                          CtxAlgId::ECDH_256,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyEd25519)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const std::size_t keySize = api::utils::ED25519_KEY_SIZE_32;

    keys::KeySlotContentProps expectedContentProps;
    expectedContentProps.mAlgId = KeyAlgId::kEd25519;
    expectedContentProps.mObjectSize = keySize;
    expectedContentProps.mContentAllowedUsage = kAllowDataEncryption;

    keys::KeySlotContentProps expectedPrivContentProps = expectedContentProps;
    expectedPrivContentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

    keys::KeySlotContentProps expectedPubContentProps = expectedContentProps;
    expectedPubContentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;

    std::uint8_t
        expectedPrivKeyMaterial[keySize]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    EXPECT_CALL(mWolfssl, wc_ed25519_export_private)
        .WillOnce(Invoke([expectedPrivKeyMaterial](ed25519_key*, byte* out, word32* outLen) -> int {
            if (*outLen < keySize)
            {
                return -1;
            }
            std::memcpy(out, expectedPrivKeyMaterial, keySize);
            *outLen = keySize;
            return 0;
        }));

    std::uint8_t
        expectedPubKeyMaterial[keySize]{15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};

    EXPECT_CALL(mWolfssl, wc_ed25519_export_public)
        .WillOnce(Invoke([expectedPubKeyMaterial](ed25519_key*, byte* out, word32* outLen) -> int {
            if (*outLen < keySize)
            {
                return -1;
            }
            std::memcpy(out, expectedPubKeyMaterial, keySize);
            *outLen = keySize;
            return 0;
        }));

    const std::uint32_t expectedPrivKeyId = 23;
    const std::uint32_t expectedPubKeyId = 42;

    std::uint8_t privKeyMaterialFromKsp[keySize];
    ara::crypto::keys::KeySlotContentProps privContentPropsFromKsp;

    std::uint8_t pubKeyMaterialFromKsp[keySize];
    ara::crypto::keys::KeySlotContentProps pubContentPropsFromKsp;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillRepeatedly(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
                           contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize) -> core::Result<ResourceId> {
                if (keyDataSize != keySize)
                {
                    return core::Result<ResourceId>::FromError(CryptoErrc::kInvalidInputSize);
                }
                if (contentProps.mObjectType == CryptoObjectType::kPrivateKey)
                {
                    std::memcpy(privKeyMaterialFromKsp, keyData, keyDataSize);
                    privContentPropsFromKsp = contentProps;
                    return {expectedPrivKeyId};
                }
                if (contentProps.mObjectType == CryptoObjectType::kPublicKey)
                {
                    std::memcpy(pubKeyMaterialFromKsp, keyData, keyDataSize);
                    pubContentPropsFromKsp = contentProps;
                    return {expectedPubKeyId};
                }
                return core::Result<ResourceId>::FromError(CryptoErrc::kInvalidArgument);
            }));

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;
    ASSERT_EQ(provider.GeneratePrivateKey(keySize,
                                          expectedContentProps.mAlgId,
                                          expectedContentProps.mContentAllowedUsage,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);
    ASSERT_EQ(privKeyActualSize, keySize);
    ASSERT_EQ(pubKeyActualSize, keySize);
    ASSERT_EQ(privKeyId, expectedPrivKeyId);
    ASSERT_EQ(pubKeyId, expectedPubKeyId);
    ASSERT_FALSE(couid.IsNil());

    ASSERT_TRUE(
        api::utils::bytes::eq(expectedPrivKeyMaterial, keySize, privKeyMaterialFromKsp, keySize));

    ASSERT_TRUE(
        api::utils::bytes::eq(expectedPubKeyMaterial, keySize, pubKeyMaterialFromKsp, keySize));

    expectedPrivContentProps.mObjectUid = couid;
    privContentPropsFromKsp.mObjectUid = couid;
    ASSERT_EQ(privContentPropsFromKsp, expectedPrivContentProps);

    expectedPubContentProps.mObjectUid = couid;
    pubContentPropsFromKsp.mObjectUid = couid;
    ASSERT_EQ(pubContentPropsFromKsp, expectedPubContentProps);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyEd25519WolfsslFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;

    EXPECT_CALL(mWolfssl, wc_ed25519_init).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(api::utils::ED25519_KEY_SIZE_32,
                                          KeyAlgId::kEd25519,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_ed25519_init).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_ed25519_make_key).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(api::utils::ED25519_KEY_SIZE_32,
                                          KeyAlgId::kEd25519,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_ed25519_make_key).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_ed25519_export_private).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(api::utils::ED25519_KEY_SIZE_32,
                                          KeyAlgId::kEd25519,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_ed25519_export_private).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_ed25519_export_public).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(api::utils::ED25519_KEY_SIZE_32,
                                          KeyAlgId::kEd25519,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyEd25519KspInsertFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&,
                       const std::uint8_t*,
                       size_t) -> core::Result<ResourceId> {
                return core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource);
            }));

    ASSERT_NE(provider.GeneratePrivateKey(api::utils::ED25519_KEY_SIZE_32,
                                          KeyAlgId::kEd25519,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillRepeatedly(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
                           contentProps,
                       const std::uint8_t*,
                       size_t) -> core::Result<ResourceId> {
                if (contentProps.mObjectType == CryptoObjectType::kPublicKey)
                    return core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource);
                return {0};
            }));

    ASSERT_NE(provider.GeneratePrivateKey(api::utils::ED25519_KEY_SIZE_32,
                                          CtxAlgId::ECDH_256,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyEcdsaP256)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const std::size_t privKeySize = api::utils::ECC_KEY_SIZE_32;
    const std::size_t pubKeySize = 2 * privKeySize;

    keys::KeySlotContentProps expectedContentProps;
    expectedContentProps.mAlgId = KeyAlgId::kSecp256R1;
    expectedContentProps.mContentAllowedUsage = kAllowDataEncryption;

    keys::KeySlotContentProps expectedPrivContentProps = expectedContentProps;
    expectedPrivContentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
    expectedPrivContentProps.mObjectSize = privKeySize;

    keys::KeySlotContentProps expectedPubContentProps = expectedContentProps;
    expectedPubContentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
    expectedPubContentProps.mObjectSize = pubKeySize;

    std::uint8_t
        expectedPrivKeyMaterial[privKeySize]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    std::uint8_t
        expectedPubKeyMaterial[pubKeySize]{15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};

    EXPECT_CALL(mWolfssl, wc_ecc_export_private_raw)
        .WillOnce(Invoke([expectedPubKeyMaterial, expectedPrivKeyMaterial](ecc_key*,
                                                                           byte* qx,
                                                                           word32* qxLen,
                                                                           byte* qy,
                                                                           word32* qyLen,
                                                                           byte* d,
                                                                           word32* dLen) -> int {
            if (*qxLen < 32 || *qyLen < 32)
            {
                return -1;
            }
            if (*dLen < privKeySize)
            {
                return -1;
            }
            std::memcpy(qx, expectedPubKeyMaterial, 32);
            std::memcpy(qy, expectedPubKeyMaterial + 32, 32);
            std::memcpy(d, expectedPrivKeyMaterial, 32);
            *qxLen = 32;
            *qyLen = 32;
            *dLen = 32;
            return 0;
        }));

    const std::uint32_t expectedPrivKeyId = 23;
    const std::uint32_t expectedPubKeyId = 42;

    std::uint8_t privKeyMaterialFromKsp[privKeySize];
    ara::crypto::keys::KeySlotContentProps privContentPropsFromKsp;

    std::uint8_t pubKeyMaterialFromKsp[pubKeySize];
    ara::crypto::keys::KeySlotContentProps pubContentPropsFromKsp;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillRepeatedly(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
                           contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize) -> core::Result<ResourceId> {
                if (contentProps.mObjectType == CryptoObjectType::kPrivateKey)
                {
                    if (keyDataSize != privKeySize)
                    {
                        return core::Result<ResourceId>::FromError(CryptoErrc::kInvalidInputSize);
                    }
                    std::memcpy(privKeyMaterialFromKsp, keyData, keyDataSize);
                    privContentPropsFromKsp = contentProps;
                    return {expectedPrivKeyId};
                }
                if (contentProps.mObjectType == CryptoObjectType::kPublicKey)
                {
                    if (keyDataSize != pubKeySize)
                    {
                        return core::Result<ResourceId>::FromError(CryptoErrc::kInvalidInputSize);
                    }
                    std::memcpy(pubKeyMaterialFromKsp, keyData, keyDataSize);
                    pubContentPropsFromKsp = contentProps;
                    return {expectedPubKeyId};
                }
                return core::Result<ResourceId>::FromError(CryptoErrc::kInvalidArgument);
            }));

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;
    ASSERT_EQ(provider.GeneratePrivateKey(privKeySize,
                                          expectedContentProps.mAlgId,
                                          expectedContentProps.mContentAllowedUsage,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);
    ASSERT_EQ(privKeyActualSize, privKeySize);
    ASSERT_EQ(pubKeyActualSize, pubKeySize);
    ASSERT_EQ(privKeyId, expectedPrivKeyId);
    ASSERT_EQ(pubKeyId, expectedPubKeyId);
    ASSERT_FALSE(couid.IsNil());

    ASSERT_TRUE(api::utils::bytes::eq(expectedPrivKeyMaterial,
                                      privKeySize,
                                      privKeyMaterialFromKsp,
                                      privKeySize));

    ASSERT_TRUE(api::utils::bytes::eq(expectedPubKeyMaterial,
                                      pubKeySize,
                                      pubKeyMaterialFromKsp,
                                      pubKeySize));

    expectedPrivContentProps.mObjectUid = couid;
    privContentPropsFromKsp.mObjectUid = couid;
    ASSERT_EQ(privContentPropsFromKsp, expectedPrivContentProps);

    expectedPubContentProps.mObjectUid = couid;
    pubContentPropsFromKsp.mObjectUid = couid;
    ASSERT_EQ(pubContentPropsFromKsp, expectedPubContentProps);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyEcdsaP256WolfsslFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;

    EXPECT_CALL(mWolfssl, wc_ecc_init).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(32,
                                          KeyAlgId::kSecp256R1,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_ecc_init).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_ecc_make_key_ex).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(32,
                                          KeyAlgId::kSecp256R1,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_ecc_make_key_ex).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_ecc_check_key).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(32,
                                          KeyAlgId::kSecp256R1,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_ecc_check_key).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_ecc_export_private_raw).WillOnce(Return(-1));
    ASSERT_NE(provider.GeneratePrivateKey(32,
                                          KeyAlgId::kSecp256R1,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_ecc_export_private_raw)
        .WillOnce(Invoke([](ecc_key*, byte*, word32* qxLen, byte*, word32*, byte*, word32*) -> int {
            *qxLen = 1; // anything different than 32
            return 0;
        }));

    ASSERT_EQ(provider.GeneratePrivateKey(32,
                                          KeyAlgId::kSecp256R1,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_ecc_export_private_raw)
        .WillOnce(
            Invoke([](ecc_key*, byte*, word32* qxLen, byte*, word32* qyLen, byte*, word32*) -> int {
                *qxLen = 32;
                *qyLen = 1;
                return 0;
            }));

    ASSERT_EQ(provider.GeneratePrivateKey(32,
                                          KeyAlgId::kSecp256R1,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_ecc_export_private_raw)
        .WillOnce(Invoke(
            [](ecc_key*, byte*, word32* qxLen, byte*, word32* qyLen, byte*, word32* dLen) -> int {
                *qxLen = 32;
                *qyLen = 32;
                *dLen = 1;
                return 0;
            }));

    ASSERT_EQ(provider.GeneratePrivateKey(32,
                                          KeyAlgId::kSecp256R1,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, GeneratePrivateKeyEcdsaP256KspInsertFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    CryptoObjectUid couid;
    std::uint32_t privKeyId;
    std::uint32_t pubKeyId;
    std::size_t privKeyActualSize;
    std::size_t pubKeyActualSize;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&,
                       const std::uint8_t*,
                       size_t) -> core::Result<ResourceId> {
                return core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource);
            }));

    ASSERT_NE(provider.GeneratePrivateKey(32,
                                          KeyAlgId::kSecp256R1,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillRepeatedly(
            Invoke([&](const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType&
                           contentProps,
                       const std::uint8_t*,
                       size_t) -> core::Result<ResourceId> {
                if (contentProps.mObjectType == CryptoObjectType::kPublicKey)
                    return core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource);
                return {0};
            }));

    ASSERT_NE(provider.GeneratePrivateKey(32,
                                          KeyAlgId::kSecp256R1,
                                          kAllowSignature,
                                          true,
                                          true,
                                          privKeyId,
                                          pubKeyId,
                                          couid.mGeneratorUid,
                                          privKeyActualSize,
                                          pubKeyActualSize,
                                          couid.mVersionStamp),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, GenerateSeed)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const std::size_t seedSize = 16;
    const auto algId = CtxAlgId::CBC_AES_128_PKCS7;
    const auto allowedUsageFlags = kAllowSignature;
    cryp::CryptoObject::COIdentifier coid;

    std::uint8_t expectedSeed[seedSize]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    EXPECT_CALL(mWolfssl, wc_RNG_GenerateBlock)
        .WillOnce(Invoke([expectedSeed](WC_RNG*, byte* out, word32 sz) -> int {
            if (sz != seedSize)
            {
                return -1;
            }
            std::memcpy(out, expectedSeed, seedSize);
            return 0;
        }));

    keys::KeySlotContentProps contentPropsFromKsp;
    std::uint8_t seedMaterialFromKsp[seedSize]{0};

    const std::uint32_t expectedSeedId = 42;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Invoke([&](const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize) -> core::Result<ResourceId> {
                if (keyDataSize != seedSize)
                {
                    core::Result<ResourceId>::FromError(CryptoErrc::kInvalidInputSize);
                }
                contentPropsFromKsp = contentProps;
                std::memcpy(seedMaterialFromKsp, keyData, keyDataSize);
                return {expectedSeedId};
            }));

    ASSERT_EQ(provider.GenerateSeed(seedSize, algId, allowedUsageFlags, true, true, coid),
              CryptoErrc::kNoError);

    ASSERT_EQ(coid.mHandleId, expectedSeedId);
    ASSERT_FALSE(coid.mCouid.IsNil());
    ASSERT_EQ(contentPropsFromKsp.mContentAllowedUsage, allowedUsageFlags);
    ASSERT_EQ(contentPropsFromKsp.mObjectType, CryptoObjectType::kSecretSeed);
    ASSERT_EQ(contentPropsFromKsp.mObjectSize, seedSize);
    ASSERT_EQ(contentPropsFromKsp.mAlgId, algId);

    ASSERT_TRUE(api::utils::bytes::eq(expectedSeed, seedSize, seedMaterialFromKsp, seedSize));
}

TEST_F(DaemonWolfsslCryptoProvider, GenerateSeedRngFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const std::size_t seedSize = 16;
    const auto algId = CtxAlgId::CBC_AES_128_PKCS7;
    const auto allowedUsageFlags = kAllowSignature;
    cryp::CryptoObject::COIdentifier coid;

    EXPECT_CALL(mWolfssl, wc_RNG_GenerateBlock).WillOnce(Return(-1));

    ASSERT_NE(provider.GenerateSeed(seedSize, algId, allowedUsageFlags, true, true, coid),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, GenerateSeedKspInsertFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const std::size_t seedSize = 16;
    const auto algId = CtxAlgId::CBC_AES_128_PKCS7;
    const auto allowedUsageFlags = kAllowSignature;
    cryp::CryptoObject::COIdentifier coid;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.GenerateSeed(seedSize, algId, allowedUsageFlags, true, true, coid),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, CreateSignature)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const std::size_t signatureSize = 16;
    const auto algId = CtxAlgId::CBC_AES_128_PKCS7;
    std::uint32_t signatureId;

    std::uint8_t signature[signatureSize]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    keys::KeySlotContentProps contentPropsFromKsp;
    std::uint8_t signatureFromKsp[signatureSize]{0};

    const std::uint32_t expectedSignatureId = 42;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Invoke([&](const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize) -> core::Result<ResourceId> {
                if (keyDataSize != signatureSize)
                {
                    core::Result<ResourceId>::FromError(CryptoErrc::kInvalidInputSize);
                }
                contentPropsFromKsp = contentProps;
                std::memcpy(signatureFromKsp, keyData, keyDataSize);
                return {expectedSignatureId};
            }));

    ASSERT_EQ(provider.GenerateSignature(signature, signatureSize, algId, signatureId),
              CryptoErrc::kNoError);

    ASSERT_EQ(signatureId, expectedSignatureId);
    ASSERT_EQ(contentPropsFromKsp.mContentAllowedUsage, kAllowPrototypedOnly);
    ASSERT_EQ(contentPropsFromKsp.mObjectType, CryptoObjectType::kSignature);
    ASSERT_EQ(contentPropsFromKsp.mObjectSize, signatureSize);
    ASSERT_EQ(contentPropsFromKsp.mAlgId, algId);

    ASSERT_TRUE(api::utils::bytes::eq(signature, signatureSize, signatureFromKsp, signatureSize));
}

TEST_F(DaemonWolfsslCryptoProvider, CreateSignatureKspInsertFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const std::size_t signatureSize = 16;
    const auto algId = CtxAlgId::CBC_AES_128_PKCS7;
    std::uint32_t signatureId;

    std::uint8_t signature[signatureSize]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.GenerateSignature(signature, signatureSize, algId, signatureId),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, CreateHashDigest)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const auto algId = CtxAlgId::SHA_1;
    const auto digest = api::utils::bytes::fromHex("00112233445566778899aabbccddeeff00112233");
    cryp::CryptoObject::COIdentifier coid;

    keys::KeySlotContentProps contentPropsFromKsp;
    std::uint8_t digestFromKsp[20]{0};

    const std::uint32_t expectedSignatureId = 42;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Invoke([&](const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize) -> core::Result<ResourceId> {
                if (keyDataSize != digest.size())
                {
                    core::Result<ResourceId>::FromError(CryptoErrc::kInvalidInputSize);
                }
                contentPropsFromKsp = contentProps;
                std::memcpy(digestFromKsp, keyData, keyDataSize);
                return {expectedSignatureId};
            }));

    ASSERT_EQ(provider.CreateHashDigest(algId, digest, coid), CryptoErrc::kNoError);

    ASSERT_EQ(coid.mHandleId, expectedSignatureId);
    ASSERT_EQ(contentPropsFromKsp.mContentAllowedUsage, kAllowPrototypedOnly);
    ASSERT_EQ(contentPropsFromKsp.mObjectType, CryptoObjectType::kSignature);
    ASSERT_EQ(contentPropsFromKsp.mObjectSize, digest.size());
    ASSERT_EQ(contentPropsFromKsp.mAlgId, algId);

    ASSERT_TRUE(api::utils::bytes::eq(digest.data(), digest.size(), digestFromKsp, digest.size()));
}

TEST_F(DaemonWolfsslCryptoProvider, CreateHashDigestKspInsertFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const auto algId = CtxAlgId::SHA_1;
    const auto digest = api::utils::bytes::fromHex("00112233445566778899aabbccddeeff00112233");
    cryp::CryptoObject::COIdentifier coid;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.CreateHashDigest(algId, digest, coid), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslCryptoProvider, AllocVolatileContainer)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle;
    ara::crypto::IOIVersion ioiVersion;

    IOInterfaceHandleType expectedIoi;
    expectedIoi.Id = 42;
    expectedIoi.RuntimeVersion = 23;

    EXPECT_CALL(mKsp, AllocVolatileContainer)
        .WillOnce(Return(core::Result<IOInterfaceHandleType>{expectedIoi}));

    ASSERT_TRUE(provider.AllocVolatileContainer(123, ioiHandle, ioiVersion));

    ASSERT_EQ(ioiHandle, expectedIoi.Id);
    ASSERT_EQ(ioiVersion, expectedIoi.RuntimeVersion);
}

TEST_F(DaemonWolfsslCryptoProvider, AllocVolatileContainerKspFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle;
    ara::crypto::IOIVersion ioiVersion;

    EXPECT_CALL(mKsp, AllocVolatileContainer)
        .WillOnce(Return(
            core::Result<IOInterfaceHandleType>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_FALSE(provider.AllocVolatileContainer(123, ioiHandle, ioiVersion));
}

TEST_F(DaemonWolfsslCryptoProvider, Unsupported)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    std::size_t sz = 0;

    ASSERT_TRUE(
        provider.ExportSecuredObjectFromIOI(1, 2, 3, nullptr, sz, Serializable::kFormatDerEncoded)
            .CheckError(CryptoErrc::kUnsupported));
}

TEST_F(DaemonWolfsslCryptoProvider, LoadObject)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const IOIHandle ioiHandle{1};
    const IOIVersion ioiVersion{1};
    const IOIInstanceHandle coHandle{2};
    const CryptoObjectType expectedType{CryptoObjectType::kSymmetricKey};
    bool isSession = false;
    bool isExportable = false;
    keys::KeySlotContentProps contentProps;
    size_t contentPropsSize = sizeof(contentProps);
    IOIInstanceHandle instanceHandle = 0;
    keys::KeySlotContentProps pubKeyContentProps;
    bool hasPublicKey = false;
    IOIInstanceHandle pubKeyInstanceHandle = 0;

    IOIInstanceHandle expectedInstanceHandle = 42;
    EXPECT_CALL(mKsp, LoadFromIOInterface).WillOnce(Return(expectedInstanceHandle));

    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
    contentPropsFromKsp.mObjectUid = CryptoObjectUid{{1, 2}, 3};
    contentPropsFromKsp.mObjectSize = 16;
    contentPropsFromKsp.mAlgId = CtxAlgId::ECB_AES_128_PKCS7;
    contentPropsFromKsp.mIsSession = true;
    contentPropsFromKsp.mIsExportable = true;
    contentPropsFromKsp.mContentAllowedUsage = kAllowDataEncryption;
    contentProps.mObjectType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    auto res = provider.LoadObject(ioiHandle,
                                   ioiVersion,
                                   coHandle,
                                   expectedType,
                                   isSession,
                                   isExportable,
                                   contentProps,
                                   instanceHandle,
                                   pubKeyContentProps,
                                   hasPublicKey,
                                   pubKeyInstanceHandle);
    ASSERT_TRUE(res) << res.Error().Message();

    ASSERT_EQ(isSession, contentPropsFromKsp.mIsSession);
    ASSERT_EQ(isExportable, contentPropsFromKsp.mIsExportable);
    ASSERT_EQ(contentPropsSize, sizeof(keys::KeySlotContentProps));
    ASSERT_EQ(contentProps, contentPropsFromKsp);
    ASSERT_EQ(instanceHandle, expectedInstanceHandle);
}

TEST_F(DaemonWolfsslCryptoProvider, LoadObjectLoadPrivateKey)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const IOIHandle ioiHandle{1};
    const IOIVersion ioiVersion{1};
    const IOIInstanceHandle coHandle{2};
    const CryptoObjectType expectedType{CryptoObjectType::kSymmetricKey};
    bool isSession = false;
    bool isExportable = false;
    keys::KeySlotContentProps contentProps;

    IOIInstanceHandle instanceHandle = 0;
    keys::KeySlotContentProps pubKeyContentProps;
    bool hasPublicKey = false;
    IOIInstanceHandle pubKeyInstanceHandle = 0;

    IOIInstanceHandle expectedInstanceHandle = 42;
    EXPECT_CALL(mKsp, LoadFromIOInterface).WillOnce(Return(expectedInstanceHandle));

    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
    contentPropsFromKsp.mObjectUid = CryptoObjectUid{{1, 2}, 3};
    contentPropsFromKsp.mObjectSize = 16;
    contentPropsFromKsp.mAlgId = CtxAlgId::ECB_AES_128_PKCS7;
    contentPropsFromKsp.mIsSession = true;
    contentPropsFromKsp.mIsExportable = true;
    contentPropsFromKsp.mContentAllowedUsage = kAllowDataEncryption;
    contentProps.mObjectType = CryptoObjectType::kPrivateKey;

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    auto res = provider.LoadObject(ioiHandle,
                                   ioiVersion,
                                   coHandle,
                                   expectedType,
                                   isSession,
                                   isExportable,
                                   contentProps,
                                   instanceHandle,
                                   pubKeyContentProps,
                                   hasPublicKey,
                                   pubKeyInstanceHandle);
    ASSERT_TRUE(res) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, LoadObjectKspFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const IOIHandle ioiHandle{1};
    const IOIVersion ioiVersion{1};
    const IOIInstanceHandle coHandle{2};
    const CryptoObjectType expectedType{CryptoObjectType::kSymmetricKey};
    bool isSession = false;
    bool isExportable = false;
    keys::KeySlotContentProps contentProps;
    IOIInstanceHandle instanceHandle = 0;
    keys::KeySlotContentProps pubKeyContentProps;
    bool hasPublicKey = false;
    IOIInstanceHandle pubKeyInstanceHandle = 0;

    EXPECT_CALL(mKsp, LoadFromIOInterface)
        .WillOnce(Return(
            core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kUnreservedResource)));

    auto res = provider.LoadObject(ioiHandle,
                                   ioiVersion,
                                   coHandle,
                                   expectedType,
                                   isSession,
                                   isExportable,
                                   contentProps,
                                   instanceHandle,
                                   pubKeyContentProps,
                                   hasPublicKey,
                                   pubKeyInstanceHandle);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnreservedResource)) << res.Error().Message();

    EXPECT_CALL(mKsp, LoadFromIOInterface).WillRepeatedly(Return(1));

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                CryptoErrc::kUnreservedResource)));

    res = provider.LoadObject(ioiHandle,
                              ioiVersion,
                              coHandle,
                              expectedType,
                              isSession,
                              isExportable,
                              contentProps,
                              instanceHandle,
                              pubKeyContentProps,
                              hasPublicKey,
                              pubKeyInstanceHandle);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnreservedResource)) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, ImportSecuredObject)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle{1};
    ara::crypto::IOIVersion ioiVersion{1};
    const ara::crypto::CryptoObjectType expectedObject{CryptoObjectType::kSymmetricKey};
    const std::uint64_t symmetricWrapperCtxId{2};
    ara::crypto::ReadOnlyMemRegion data;
    bool isExportable = false;
    bool isSession = false;
    keys::KeySlotContentProps contentProps;

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
    contentPropsFromKsp.mObjectType = CryptoObjectType::kSymmetricKey;
    contentPropsFromKsp.mObjectUid = CryptoObjectUid{{1, 2}, 3};
    contentPropsFromKsp.mContentAllowedUsage = kAllowDataEncryption;
    contentPropsFromKsp.mObjectSize = 16;
    contentPropsFromKsp.mAlgId = CtxAlgId::CBC_AES_128_PKCS7;
    contentPropsFromKsp.mIsExportable = true;
    contentPropsFromKsp.mIsSession = true;
    EXPECT_CALL(mKsp, GetIOInterfaceContentProps).WillOnce(Return(contentPropsFromKsp));

    IKeyStorageProvider::CryptoMaterialContentPropertiesType kekContentProps;
    kekContentProps.mContentAllowedUsage = kAllowKeyImporting;

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(
                kekContentProps)));

    auto res = provider.ImportSecuredObject(ioiHandle,
                                            ioiVersion,
                                            expectedObject,
                                            symmetricWrapperCtxId,
                                            data,
                                            isExportable,
                                            isSession,
                                            contentProps);
    ASSERT_TRUE(res) << res.Error().Message();

    ASSERT_EQ(contentProps, static_cast<keys::KeySlotContentProps>(contentPropsFromKsp));
    ASSERT_EQ(isExportable, contentPropsFromKsp.mIsExportable);
    ASSERT_EQ(isSession, contentPropsFromKsp.mIsSession);
}

TEST_F(DaemonWolfsslCryptoProvider, ImportSecuredObjectWrongKeyWrapperId)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle{1};
    ara::crypto::IOIVersion ioiVersion{1};
    const ara::crypto::CryptoObjectType expectedObject{CryptoObjectType::kSymmetricKey};
    const std::uint64_t symmetricWrapperCtxId{4321};
    ara::crypto::ReadOnlyMemRegion data;
    bool isExportable = false;
    bool isSession = false;
    keys::KeySlotContentProps contentProps;

    auto res = provider.ImportSecuredObject(ioiHandle,
                                            ioiVersion,
                                            expectedObject,
                                            symmetricWrapperCtxId,
                                            data,
                                            isExportable,
                                            isSession,
                                            contentProps);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompleteArgState));
}

TEST_F(DaemonWolfsslCryptoProvider, ImportSecuredObjectUnwrapFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle{1};
    ara::crypto::IOIVersion ioiVersion{1};
    const ara::crypto::CryptoObjectType expectedObject{CryptoObjectType::kSymmetricKey};
    const std::uint64_t symmetricWrapperCtxId{1};
    ara::crypto::ReadOnlyMemRegion data;
    bool isExportable = false;
    bool isSession = false;
    keys::KeySlotContentProps contentProps;

    IKeyStorageProvider::CryptoMaterialContentPropertiesType kekContentProps;
    kekContentProps.mContentAllowedUsage = kAllowKeyImporting;

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(
                kekContentProps)));

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap).WillOnce(Return(-1));

    auto res = provider.ImportSecuredObject(ioiHandle,
                                            ioiVersion,
                                            expectedObject,
                                            symmetricWrapperCtxId,
                                            data,
                                            isExportable,
                                            isSession,
                                            contentProps);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, ImportSecuredObjectKspFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle{1};
    ara::crypto::IOIVersion ioiVersion{1};
    const ara::crypto::CryptoObjectType expectedObject{CryptoObjectType::kSymmetricKey};
    const std::uint64_t symmetricWrapperCtxId{1};
    ara::crypto::ReadOnlyMemRegion data;
    bool isExportable = false;
    bool isSession = false;
    keys::KeySlotContentProps contentProps;

    IKeyStorageProvider::CryptoMaterialContentPropertiesType kekContentProps;
    kekContentProps.mContentAllowedUsage = kAllowKeyImporting;

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(
                kekContentProps)));

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    EXPECT_CALL(mKsp, ImportToIOInterface)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    auto res = provider.ImportSecuredObject(ioiHandle,
                                            ioiVersion,
                                            expectedObject,
                                            symmetricWrapperCtxId,
                                            data,
                                            isExportable,
                                            isSession,
                                            contentProps);
    ASSERT_FALSE(res);

    EXPECT_CALL(mKsp, ImportToIOInterface).WillRepeatedly(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(mKsp, GetIOInterfaceContentProps)
        .WillOnce(Return(
            core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                CryptoErrc::kUnreservedResource)));

    res = provider.ImportSecuredObject(ioiHandle,
                                       ioiVersion,
                                       expectedObject,
                                       symmetricWrapperCtxId,
                                       data,
                                       isExportable,
                                       isSession,
                                       contentProps);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, ImportPublicObject)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    keystore::IOInterfaceHandleType ioi;
    const ara::crypto::CryptoObjectType expectedObject = CryptoObjectType::kSymmetricKey;
    const std::uint8_t data[16]{0};
    const std::size_t dataSize = sizeof(data);
    bool isSession = false;
    bool isExportable = false;
    keys::KeySlotContentProps contentProps;

    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
    contentPropsFromKsp.mObjectType = CryptoObjectType::kSymmetricKey;
    contentPropsFromKsp.mObjectUid = CryptoObjectUid{{1, 2}, 3};
    contentPropsFromKsp.mContentAllowedUsage = kAllowDataEncryption;
    contentPropsFromKsp.mObjectSize = 16;
    contentPropsFromKsp.mAlgId = CtxAlgId::CBC_AES_128_PKCS7;
    contentPropsFromKsp.mIsExportable = true;
    contentPropsFromKsp.mIsSession = true;
    EXPECT_CALL(mKsp, GetIOInterfaceContentProps).WillOnce(Return(contentPropsFromKsp));

    auto res = provider.ImportPublicObject(ioi,
                                           expectedObject,
                                           data,
                                           dataSize,
                                           isSession,
                                           isExportable,
                                           contentProps);
    ASSERT_TRUE(res) << res.Error().Message();

    ASSERT_EQ(contentProps, static_cast<keys::KeySlotContentProps>(contentPropsFromKsp));
    ASSERT_EQ(isExportable, contentPropsFromKsp.mIsExportable);
    ASSERT_EQ(isSession, contentPropsFromKsp.mIsSession);
}

TEST_F(DaemonWolfsslCryptoProvider, ImportPublicObjectKspFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    keystore::IOInterfaceHandleType ioi;
    const ara::crypto::CryptoObjectType expectedObject = CryptoObjectType::kSymmetricKey;
    const std::uint8_t data[16]{0};
    const std::size_t dataSize = sizeof(data);
    bool isSession = false;
    bool isExportable = false;
    keys::KeySlotContentProps contentProps;

    EXPECT_CALL(mKsp, ImportToIOInterface)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    auto res = provider.ImportPublicObject(ioi,
                                           expectedObject,
                                           data,
                                           dataSize,
                                           isSession,
                                           isExportable,
                                           contentProps);
    ASSERT_FALSE(res);

    EXPECT_CALL(mKsp, ImportToIOInterface).WillOnce(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(mKsp, GetIOInterfaceContentProps)
        .WillOnce(Return(
            core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                CryptoErrc::kUnreservedResource)));

    res = provider.ImportPublicObject(ioi,
                                      expectedObject,
                                      data,
                                      dataSize,
                                      isSession,
                                      isExportable,
                                      contentProps);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, SHELoadKey)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle = 1;
    ara::crypto::IOIVersion ioiVersion = 1;

    const ara::crypto::CryptoObjectType expectedObject = CryptoObjectType::kSymmetricKey;

    const std::uint64_t symmetricWrapperCtxId = 12;

    bool isExportable = false;
    bool isSession = false;

    const std::uint8_t data[64]{0};

    keys::KeySlotContentProps contentProps;

    std::uint8_t out[48]{};
    std::size_t outSize = sizeof(out);

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    const std::uint8_t srcKm[64]{0};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
                {srcKm, sizeof(srcKm)})));

    EXPECT_CALL(mWolfssl, wc_CmacFinal)
        .WillRepeatedly(Invoke([data](Cmac*, byte* out, word32*) -> int {
            memcpy(out, data + 48, 16);
            return 0;
        }));

    EXPECT_CALL(mWolfssl, wc_AesEncryptDirect)
        .WillRepeatedly(Invoke([](Aes* aes, byte* out, const byte* in) { memset(out, 42, 16); }));

    EXPECT_CALL(mWolfssl, wc_AesCbcDecrypt)
        .WillRepeatedly(Invoke([](Aes* aes, byte* out, const byte* in, word32 sz) -> int {
            memset(out, 42, sz);
            return 0;
        }));

    auto res = provider.SHELoadKey(ioiHandle,
                                   ioiVersion,
                                   expectedObject,
                                   symmetricWrapperCtxId,
                                   isExportable,
                                   isSession,
                                   data,
                                   sizeof(data),
                                   contentProps,
                                   out,
                                   outSize);
    ASSERT_TRUE(res) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, SHELoadKeyFailed)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle = 1;
    ara::crypto::IOIVersion ioiVersion = 1;

    const ara::crypto::CryptoObjectType expectedObject = CryptoObjectType::kSymmetricKey;

    const std::uint64_t symmetricWrapperCtxId = 12;

    bool isExportable = false;
    bool isSession = false;

    const std::uint8_t data[64]{0};

    keys::KeySlotContentProps contentProps;

    std::uint8_t out[48]{};
    std::size_t outSize = sizeof(out);

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    auto res = provider.SHELoadKey(ioiHandle,
                                   ioiVersion,
                                   expectedObject,
                                   symmetricWrapperCtxId,
                                   isExportable,
                                   isSession,
                                   data,
                                   sizeof(data),
                                   contentProps,
                                   out,
                                   outSize);
    ASSERT_FALSE(res) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_DeriveK2Fails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle = 1;
    ara::crypto::IOIVersion ioiVersion = 1;

    const ara::crypto::CryptoObjectType expectedObject = CryptoObjectType::kSymmetricKey;

    const std::uint64_t symmetricWrapperCtxId = 12;

    bool isExportable = false;
    bool isSession = false;

    const std::uint8_t data[64]{0};

    keys::KeySlotContentProps contentProps;

    std::uint8_t out[48]{};
    std::size_t outSize = sizeof(out);

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    const std::uint8_t srcKm[64]{0};
    int callCount = 0;

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Invoke([&srcKm, &callCount](ResourceId resourceId)
                                   -> core::Result<
                                       const IKeyStorageProvider::CryptoMaterialDataType> {
            auto oldCount = callCount++;
            if (oldCount == 2)
            {
                // fails 3rd call, i.e. the one for K2 derive
                return core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                    CryptoErrc::kUnreservedResource);
            }
            return core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
                {srcKm, sizeof(srcKm)});
        }));

    auto res = provider.SHELoadKey(ioiHandle,
                                   ioiVersion,
                                   expectedObject,
                                   symmetricWrapperCtxId,
                                   isExportable,
                                   isSession,
                                   data,
                                   sizeof(data),
                                   contentProps,
                                   out,
                                   outSize);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_SetIOInterfaceDataFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle = 1;
    ara::crypto::IOIVersion ioiVersion = 1;

    const ara::crypto::CryptoObjectType expectedObject = CryptoObjectType::kSymmetricKey;

    const std::uint64_t symmetricWrapperCtxId = 12;

    bool isExportable = false;
    bool isSession = false;

    const std::uint8_t data[64]{0};

    keys::KeySlotContentProps contentProps;

    std::uint8_t out[48]{};
    std::size_t outSize = sizeof(out);

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    const std::uint8_t srcKm[64]{0};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
                {srcKm, sizeof(srcKm)})));

    EXPECT_CALL(mWolfssl, wc_CmacFinal)
        .WillRepeatedly(Invoke([data](Cmac*, byte* out, word32*) -> int {
            memcpy(out, data + 48, 16);
            return 0;
        }));

    EXPECT_CALL(mWolfssl, wc_AesEncryptDirect)
        .WillRepeatedly(Invoke([](Aes* aes, byte* out, const byte* in) { memset(out, 42, 16); }));

    EXPECT_CALL(mWolfssl, wc_AesCbcDecrypt)
        .WillRepeatedly(Invoke([](Aes* aes, byte* out, const byte* in, word32 sz) -> int {
            memset(out, 42, sz);
            return 0;
        }));

    EXPECT_CALL(mKsp, SetIOInterfaceData)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    auto res = provider.SHELoadKey(ioiHandle,
                                   ioiVersion,
                                   expectedObject,
                                   symmetricWrapperCtxId,
                                   isExportable,
                                   isSession,
                                   data,
                                   sizeof(data),
                                   contentProps,
                                   out,
                                   outSize);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_LoadFromIOInterfaceFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle = 1;
    ara::crypto::IOIVersion ioiVersion = 1;

    const ara::crypto::CryptoObjectType expectedObject = CryptoObjectType::kSymmetricKey;

    const std::uint64_t symmetricWrapperCtxId = 12;

    bool isExportable = false;
    bool isSession = false;

    const std::uint8_t data[64]{0};

    keys::KeySlotContentProps contentProps;

    std::uint8_t out[48]{};
    std::size_t outSize = sizeof(out);

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    const std::uint8_t srcKm[64]{0};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
                {srcKm, sizeof(srcKm)})));

    EXPECT_CALL(mWolfssl, wc_CmacFinal)
        .WillRepeatedly(Invoke([data](Cmac*, byte* out, word32*) -> int {
            memcpy(out, data + 48, 16);
            return 0;
        }));

    EXPECT_CALL(mWolfssl, wc_AesEncryptDirect)
        .WillRepeatedly(Invoke([](Aes* aes, byte* out, const byte* in) { memset(out, 42, 16); }));

    EXPECT_CALL(mWolfssl, wc_AesCbcDecrypt)
        .WillRepeatedly(Invoke([](Aes* aes, byte* out, const byte* in, word32 sz) -> int {
            memset(out, 42, sz);
            return 0;
        }));

    EXPECT_CALL(mKsp, LoadFromIOInterface)
        .WillOnce(Return(
            core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kUnreservedResource)));

    auto res = provider.SHELoadKey(ioiHandle,
                                   ioiVersion,
                                   expectedObject,
                                   symmetricWrapperCtxId,
                                   isExportable,
                                   isSession,
                                   data,
                                   sizeof(data),
                                   contentProps,
                                   out,
                                   outSize);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_Update_InvalidInputSize)
{
    providers::wolfcrypt_provider::SHEImpl s{mKsp};

    constexpr uint64_t wrapperCtxId = 1;
    IOInterfaceHandleType ioi{};
    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    auto res = s.Update({}, wrapperCtxId, ioi, {}, contentProps);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidInputSize)) << res.Error().Message();

    const uint8_t input[64]{0};

    res = s.Update(input, wrapperCtxId, ioi, {}, contentProps);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidInputSize)) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_IOInterfaceIsInvalid)
{
    providers::wolfcrypt_provider::SHEImpl s{mKsp};

    constexpr uint64_t wrapperCtxId = 1;
    IOInterfaceHandleType ioi{};
    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};

    const uint8_t input[64]{0};

    uint8_t output[48]{0};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    EXPECT_CALL(mKsp, IsIOInterfaceValid)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));

    auto res = s.Update(input, wrapperCtxId, ioi, output, contentProps);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kModifiedResource)) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_IOInterfaceIsUnreservedResource)
{
    providers::wolfcrypt_provider::SHEImpl s{mKsp};

    constexpr uint64_t wrapperCtxId = 1;
    IOInterfaceHandleType ioi{};
    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};

    const uint8_t input[64]{0};

    uint8_t output[48]{0};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    EXPECT_CALL(mKsp, IsIOInterfaceValid)
        .WillOnce(Return(ara::core::Result<bool>::FromError(CryptoErrc::kUnreservedResource)));

    auto res = s.Update(input, wrapperCtxId, ioi, output, contentProps);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnreservedResource)) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_WrapperCtxNotFound)
{
    providers::wolfcrypt_provider::SHEImpl s{mKsp};

    constexpr uint64_t wrapperCtxId = 1;
    IOInterfaceHandleType ioi{};
    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};

    const uint8_t input[64]{0};

    uint8_t output[48]{0};

    datastore::GetInstance().KeyWrapper.Remove(wrapperCtxId);

    auto res = s.Update(input, wrapperCtxId, ioi, output, contentProps);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kIncompleteArgState)) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_WrapperCtxKeyNotSet)
{
    providers::wolfcrypt_provider::SHEImpl s{mKsp};

    constexpr uint64_t wrapperCtxId = 1;
    IOInterfaceHandleType ioi{};
    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};

    const uint8_t input[64]{0};

    uint8_t output[48]{0};

    datastore::GetInstance().KeyWrapper.Add(wrapperCtxId);

    constexpr auto expectedErr = CryptoErrc::kUnreservedResource;
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(
            core::Result<const keystore::IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                expectedErr)));

    auto res = s.Update(input, wrapperCtxId, ioi, output, contentProps);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(expectedErr)) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_VerifyM3Fails)
{
    providers::wolfcrypt_provider::SHEImpl s{mKsp};

    constexpr uint64_t wrapperCtxId = 1;
    IOInterfaceHandleType ioi{};
    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};

    const uint8_t input[64]{0};

    uint8_t output[48]{0};

    datastore::GetInstance().KeyWrapper.Add(wrapperCtxId);

    const std::uint8_t srcKm[64]{0};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
                {srcKm, sizeof(srcKm)})));

    // mac.SetKey fails
    EXPECT_CALL(mWolfssl, wc_InitCmac).WillOnce(Return(-1));

    auto res = s.Update(input, wrapperCtxId, ioi, output, contentProps);
    ASSERT_FALSE(res);

    EXPECT_CALL(mWolfssl, wc_InitCmac).WillRepeatedly(Return(0));

    // mac.Update fails
    EXPECT_CALL(mWolfssl, wc_CmacUpdate).WillOnce(Return(-1));

    res = s.Update(input, wrapperCtxId, ioi, output, contentProps);
    ASSERT_FALSE(res);

    EXPECT_CALL(mWolfssl, wc_CmacUpdate).WillRepeatedly(Return(0));

    // mac.Finish fails
    EXPECT_CALL(mWolfssl, wc_CmacFinal).WillOnce(Return(-1));

    res = s.Update(input, wrapperCtxId, ioi, output, contentProps);
    ASSERT_FALSE(res);

    EXPECT_CALL(mWolfssl, wc_CmacFinal).WillRepeatedly(Invoke([](Cmac*, byte* out, word32*) -> int {
        memset(out, 42, 16);
        return 0;
    }));

    // mac tag check fails
    res = s.Update(input, wrapperCtxId, ioi, output, contentProps);
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kAuthTagNotValid)) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_GenerateM5Fails)
{
    providers::wolfcrypt_provider::SHEImpl s{mKsp};

    constexpr uint64_t wrapperCtxId = 1;
    IOInterfaceHandleType ioi{};
    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};

    const uint8_t input[64]{0};

    uint8_t output[48]{0};

    datastore::GetInstance().KeyWrapper.Add(wrapperCtxId);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    const std::uint8_t srcKm[64]{0};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
                {srcKm, sizeof(srcKm)})));

    EXPECT_CALL(mWolfssl, wc_CmacFinal)
        .WillRepeatedly(Invoke([input](Cmac*, byte* out, word32*) -> int {
            memcpy(out, input + 48, 16);
            return 0;
        }));

    // mac.SetKey fails
    int callCount = 0;
    EXPECT_CALL(mWolfssl, wc_InitCmac)
        .WillRepeatedly(Invoke(
            [&callCount](Cmac* cmac, const byte* key, word32 keySz, int type, void* unused) -> int {
                printf("count %d\n", callCount);
                int ret = 0;
                if (callCount == 1)
                    ret = -1; // fail second call
                ++callCount;
                return ret;
            }));

    auto res = s.Update(input, wrapperCtxId, ioi, output, contentProps);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_DecryptM2Fails)
{
    providers::wolfcrypt_provider::SHEImpl s{mKsp};

    constexpr uint64_t wrapperCtxId = 1;
    IOInterfaceHandleType ioi{};
    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};

    const uint8_t input[64]{0};

    uint8_t output[48]{0};

    datastore::GetInstance().KeyWrapper.Add(wrapperCtxId);

    // make kdf work
    const std::uint8_t srcKm[64]{0};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
                {srcKm, sizeof(srcKm)})));

    // pass cmac check
    EXPECT_CALL(mWolfssl, wc_CmacFinal)
        .WillRepeatedly(Invoke([input](Cmac*, byte* out, word32*) -> int {
            memcpy(out, input + 48, 16);
            return 0;
        }));

    // make CbcSetIV fail
    EXPECT_CALL(mWolfssl, wc_AesSetKey).WillOnce(Return(-1));

    auto res = s.Update(input, wrapperCtxId, ioi, output, contentProps);
    ASSERT_FALSE(res);

    EXPECT_CALL(mWolfssl, wc_AesSetKey).WillRepeatedly(Return(0));

    // make CbcDecrypt fail
    EXPECT_CALL(mWolfssl, wc_AesCbcDecrypt).WillOnce(Return(-1));

    res = s.Update(input, wrapperCtxId, ioi, output, contentProps);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, ExportSecuredObjectFromCO)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const ara::crypto::CryptoObjectHandle coHandle = 1;
    const std::uint64_t symmetricWrapperCtxId = 2;
    std::uint8_t out[16]{0};
    std::size_t outSize = sizeof(out);

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType kekContentProps;
    kekContentProps.mContentAllowedUsage = kAllowKeyExporting;

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(
                kekContentProps)));

    auto res = provider.ExportSecuredObjectFromCO(coHandle,
                                                  symmetricWrapperCtxId,
                                                  out,
                                                  outSize,
                                                  Serializable::kFormatDerEncoded);
    ASSERT_TRUE(res) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, ExportSecuredObjectFromCOWrongKeyWrapperId)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const ara::crypto::CryptoObjectHandle coHandle = 1;
    const std::uint64_t symmetricWrapperCtxId = 2323;
    std::uint8_t out[16]{0};
    std::size_t outSize = sizeof(out);

    auto res = provider.ExportSecuredObjectFromCO(coHandle,
                                                  symmetricWrapperCtxId,
                                                  out,
                                                  outSize,
                                                  Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, ExportSecuredObjectFromCOKspFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const ara::crypto::CryptoObjectHandle coHandle = 1;
    const std::uint64_t symmetricWrapperCtxId = 1;
    std::uint8_t out[16]{0};
    std::size_t outSize = sizeof(out);

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType kekContentProps;
    kekContentProps.mContentAllowedUsage = kAllowKeyExporting;

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(
                kekContentProps)));

    EXPECT_CALL(mKsp, ExportCryptoObject)
        .WillOnce(Return(
            core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kUnreservedResource)));

    auto res = provider.ExportSecuredObjectFromCO(coHandle,
                                                  symmetricWrapperCtxId,
                                                  out,
                                                  outSize,
                                                  Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, ExportSecuredObjectFromCOWrapFails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const ara::crypto::CryptoObjectHandle coHandle = 1;
    const std::uint64_t symmetricWrapperCtxId = 1;
    std::uint8_t out[16]{0};
    std::size_t outSize = sizeof(out);

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType kekContentProps;
    kekContentProps.mContentAllowedUsage = kAllowKeyExporting;

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(
                kekContentProps)));

    EXPECT_CALL(mWolfssl, wc_AesKeyWrap).WillOnce(Return(-1));

    auto res = provider.ExportSecuredObjectFromCO(coHandle,
                                                  symmetricWrapperCtxId,
                                                  out,
                                                  outSize,
                                                  Serializable::kFormatDerEncoded);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, ExportSecuredObjectFromCOWithPadding)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const ara::crypto::CryptoObjectHandle coHandle = 1;
    const std::uint64_t symmetricWrapperCtxId = 1;
    std::uint8_t out[16]{0};
    std::size_t outSize = sizeof(out);

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType kekContentProps;
    kekContentProps.mContentAllowedUsage = kAllowKeyExporting;

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(
                kekContentProps)));

    EXPECT_CALL(mKsp, ExportCryptoObject)
        .WillOnce(Invoke([]() -> core::Result<core::Vector<core::Byte>> {
            uint8_t v[] = {1, 2, 3, 4, 5, 6, 7};
            core::Vector<core::Byte> r;
            r.assign((core::Byte*)v, (core::Byte*)v + sizeof(v));
            return r;
        }));

    auto res = provider.ExportSecuredObjectFromCO(coHandle,
                                                  symmetricWrapperCtxId,
                                                  out,
                                                  outSize,
                                                  Serializable::kFormatDerEncoded);
    ASSERT_TRUE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, ExportPublicObject)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const keystore::IOInterfaceHandleType ioiHandle;
    const ara::crypto::Serializable::FormatId formatId = 42;
    std::uint8_t out[8]{0, 1, 2, 3, 4, 5, 6, 7};
    std::size_t outSize = sizeof(out);

    std::uint8_t resultData[4] = {0, 1, 2, 3};
    core::Vector<core::Byte> result;

    result.resize(4);
    memcpy(resultData, result.data(), result.size());

    EXPECT_CALL(mKsp, ExportFromIOInterface)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(result)));

    auto res = provider.ExportPublicObject(ioiHandle, formatId, out, outSize);

    ASSERT_TRUE(res) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, ExportPublicObjectFailedOutSize)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const keystore::IOInterfaceHandleType ioiHandle;
    const ara::crypto::Serializable::FormatId formatId = 42;
    std::uint8_t out[8]{0, 1, 2, 3, 4, 5, 6, 7};
    std::size_t outSize = 2;

    std::uint8_t resultData[4] = {0, 1, 2, 3};
    core::Vector<core::Byte> result;

    result.resize(4);
    memcpy(resultData, result.data(), result.size());

    EXPECT_CALL(mKsp, ExportFromIOInterface)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(result)));

    auto res = provider.ExportPublicObject(ioiHandle, formatId, out, outSize);

    ASSERT_FALSE(res) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, ExportPublicObjectFailed)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const keystore::IOInterfaceHandleType ioiHandle;
    const ara::crypto::Serializable::FormatId formatId = 42;
    std::uint8_t out[8]{0, 1, 2, 3, 4, 5, 6, 7};
    std::size_t outSize = 2;

    EXPECT_CALL(mKsp, ExportFromIOInterface)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            CryptoErrc::kUnreservedResource)));

    auto res = provider.ExportPublicObject(ioiHandle, formatId, out, outSize);

    ASSERT_FALSE(res) << res.Error().Message();
}

TEST_F(DaemonWolfsslCryptoProvider, LoadObjectFailedLoadPublicFromPrivate)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const IOIHandle ioiHandle{1};
    const IOIVersion ioiVersion{1};
    const IOIInstanceHandle coHandle{2};
    const CryptoObjectType expectedType{CryptoObjectType::kSymmetricKey};
    bool isSession = false;
    bool isExportable = false;
    keys::KeySlotContentProps contentProps;
    IOIInstanceHandle instanceHandle = 0;
    keys::KeySlotContentProps pubKeyContentProps;
    bool hasPublicKey = false;
    IOIInstanceHandle pubKeyInstanceHandle = 0;

    IOIInstanceHandle expectedInstanceHandle = 42;
    EXPECT_CALL(mKsp, LoadFromIOInterface).WillOnce(Return(expectedInstanceHandle));

    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
    contentPropsFromKsp.mObjectUid = CryptoObjectUid{{1, 2}, 3};
    contentPropsFromKsp.mObjectSize = 16;
    contentPropsFromKsp.mAlgId = CtxAlgId::ECB_AES_128_PKCS7;
    contentPropsFromKsp.mIsSession = true;
    contentPropsFromKsp.mIsExportable = true;
    contentPropsFromKsp.mContentAllowedUsage = kAllowDataEncryption;
    contentPropsFromKsp.mObjectType = CryptoObjectType::kPrivateKey;
    contentProps.mObjectType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));
    EXPECT_CALL(mKsp, FindPublicKey)
        .WillOnce(Return(ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto res = provider.LoadObject(ioiHandle,
                                   ioiVersion,
                                   coHandle,
                                   expectedType,
                                   isSession,
                                   isExportable,
                                   contentProps,
                                   instanceHandle,
                                   pubKeyContentProps,
                                   hasPublicKey,
                                   pubKeyInstanceHandle);
    ASSERT_TRUE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, LoadObjectFailedIncrementRefCount)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const IOIHandle ioiHandle{1};
    const IOIVersion ioiVersion{1};
    const IOIInstanceHandle coHandle{2};
    const CryptoObjectType expectedType{CryptoObjectType::kSymmetricKey};
    bool isSession = false;
    bool isExportable = false;
    keys::KeySlotContentProps contentProps;
    IOIInstanceHandle instanceHandle = 0;
    keys::KeySlotContentProps pubKeyContentProps;
    bool hasPublicKey = false;
    IOIInstanceHandle pubKeyInstanceHandle = 0;

    IOIInstanceHandle expectedInstanceHandle = 42;
    EXPECT_CALL(mKsp, LoadFromIOInterface).WillOnce(Return(expectedInstanceHandle));

    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
    contentPropsFromKsp.mObjectUid = CryptoObjectUid{{1, 2}, 3};
    contentPropsFromKsp.mObjectSize = 16;
    contentPropsFromKsp.mAlgId = CtxAlgId::ECB_AES_128_PKCS7;
    contentPropsFromKsp.mIsSession = true;
    contentPropsFromKsp.mIsExportable = true;
    contentPropsFromKsp.mContentAllowedUsage = kAllowDataEncryption;
    contentPropsFromKsp.mObjectType = CryptoObjectType::kPrivateKey;
    contentProps.mObjectType = CryptoObjectType::kSymmetricKey;

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));
    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    auto res = provider.LoadObject(ioiHandle,
                                   ioiVersion,
                                   coHandle,
                                   expectedType,
                                   isSession,
                                   isExportable,
                                   contentProps,
                                   instanceHandle,
                                   pubKeyContentProps,
                                   hasPublicKey,
                                   pubKeyInstanceHandle);
    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, LoadObjectFailedLoadPublicFromPrivatePubKeyContentProps)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    const IOIHandle ioiHandle{1};
    const IOIVersion ioiVersion{1};
    const IOIInstanceHandle coHandle{2};
    const CryptoObjectType expectedType{CryptoObjectType::kSymmetricKey};
    bool isSession = false;
    bool isExportable = false;
    keys::KeySlotContentProps contentProps;
    IOIInstanceHandle instanceHandle = 0;
    keys::KeySlotContentProps pubKeyContentProps;
    bool hasPublicKey = false;
    IOIInstanceHandle pubKeyInstanceHandle = 0;

    IOIInstanceHandle expectedInstanceHandle = 42;

    EXPECT_CALL(mKsp, LoadFromIOInterface)
        .WillOnce(
            Return(ara::core::Result<CryptoObjectHandleType>::FromValue(expectedInstanceHandle)));

    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
    contentPropsFromKsp.mObjectUid = CryptoObjectUid{{1, 2}, 3};
    contentPropsFromKsp.mObjectSize = 16;
    contentPropsFromKsp.mAlgId = CtxAlgId::ECB_AES_128_PKCS7;
    contentPropsFromKsp.mIsSession = true;
    contentPropsFromKsp.mIsExportable = true;
    contentPropsFromKsp.mContentAllowedUsage = kAllowDataEncryption;
    contentPropsFromKsp.mObjectType = CryptoObjectType::kPrivateKey;
    contentProps.mObjectType = CryptoObjectType::kSymmetricKey;

    keys::KeySlotContentProps dummy{};

    ON_CALL(mKsp, GetCryptoObjectContentProps)
        .WillByDefault(Return(
            ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));

    Expectation defaultContentProps =
        EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).After(defaultContentProps);

    auto res = provider.LoadObject(ioiHandle,
                                   ioiVersion,
                                   coHandle,
                                   expectedType,
                                   isSession,
                                   isExportable,
                                   contentProps,
                                   instanceHandle,
                                   dummy,
                                   hasPublicKey,
                                   pubKeyInstanceHandle);

    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslCryptoProvider, SHEImpl_GenerateM4Fails)
{
    providers::wolfcrypt_provider::CryptoProviderImpl provider{mKsp};

    ara::crypto::IOIHandle ioiHandle = 1;
    ara::crypto::IOIVersion ioiVersion = 1;

    const ara::crypto::CryptoObjectType expectedObject = CryptoObjectType::kSymmetricKey;

    const std::uint64_t symmetricWrapperCtxId = 12;

    bool isExportable = false;
    bool isSession = false;

    const std::uint8_t data[64]{0};

    keys::KeySlotContentProps contentProps;

    std::uint8_t out[48]{};
    std::size_t outSize = sizeof(out);

    datastore::GetInstance().KeyWrapper.Add(symmetricWrapperCtxId);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    const std::uint8_t srcKm[64]{0};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
                {srcKm, sizeof(srcKm)})));

    EXPECT_CALL(mWolfssl, wc_CmacFinal)
        .WillRepeatedly(Invoke([data](Cmac*, byte* out, word32*) -> int {
            memcpy(out, data + 48, 16);
            return 0;
        }));

    EXPECT_CALL(mWolfssl, wc_AesEncryptDirect)
        .WillRepeatedly(Invoke([](Aes* aes, byte* out, const byte* in) { memset(out, 42, 16); }));

    EXPECT_CALL(mWolfssl, wc_AesCbcDecrypt)
        .WillRepeatedly(Invoke([](Aes* aes, byte* out, const byte* in, word32 sz) -> int {
            memset(out, 42, sz);
            return 0;
        }));

    int callCount = 0;
    EXPECT_CALL(mWolfssl, wc_AesSetKeyDirect)
        .WillRepeatedly(Invoke(
            [&callCount](Aes* aes, const byte* key, word32 len, const byte* iv, int dir) -> int {
                int oldCount = callCount++;
                printf("callcount %d %d\n", oldCount, callCount);
                if (oldCount == 8)
                    return -1;
                return 0;
            }));

    auto res = provider.SHELoadKey(ioiHandle,
                                   ioiVersion,
                                   expectedObject,
                                   symmetricWrapperCtxId,
                                   isExportable,
                                   isSession,
                                   data,
                                   sizeof(data),
                                   contentProps,
                                   out,
                                   outSize);
    ASSERT_FALSE(res);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
