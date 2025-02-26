#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "providers/wolfcrypt_provider/KeyDecapsulatorImpl.hpp"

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

class DaemonWolfsslKeyDecapsulator : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
};

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateSeed)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    const std::uint8_t in[16]{0};
    std::uint32_t keyId;
    size_t keySize;
    ara::crypto::Guid generatorGuid;
    std::uint64_t versionStamp;

    const std::uint32_t expectedKeyId = 23;
    EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(expectedKeyId));

    const std::size_t expectedKeySize = 16;
    auto rsaFunction =
        [](const byte*, word32, byte*, word32* outLen, int, RsaKey*, WC_RNG*) -> int {
        *outLen = expectedKeySize;
        return 0;
    };
    EXPECT_CALL(mWolfssl, wc_RsaFunction).WillOnce(Invoke(rsaFunction));

    ASSERT_EQ(
        decapsulator.DecapsulateSeed(in, sizeof(in), keyId, keySize, generatorGuid, versionStamp),
        CryptoErrc::kNoError);

    ASSERT_EQ(keyId, expectedKeyId);
    ASSERT_EQ(keySize, expectedKeySize);
    ASSERT_FALSE(generatorGuid.IsNil());
    ASSERT_NE(versionStamp, 0);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateSeedInsertFails)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    const std::uint8_t in[16]{0};
    std::uint32_t keyId;
    size_t keySize;
    ara::crypto::Guid generatorGuid;
    std::uint64_t versionStamp;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(
        decapsulator.DecapsulateSeed(in, sizeof(in), keyId, keySize, generatorGuid, versionStamp),
        CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, SetKeyInvalidKeyId)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));
    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(decapsulator.SetKey(42), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, SetKeyInvalidProvider)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_NE(decapsulator.SetKey(42), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, SetKeyGetCryptoObjectContentPropsFails)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                CryptoErrc::kUnexpectedValue)));

    ASSERT_NE(decapsulator.SetKey(42), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKey)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::uint8_t in[api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE]{0};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId;
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    size_t keySize;

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);

    const std::uint32_t expectedKeyId = 23;
    EXPECT_CALL(mKsp, InsertCryptoObject).WillRepeatedly(Return(expectedKeyId));

    const std::size_t expectedKeySize = 16;
    const std::uint8_t dummyData[expectedKeySize]{0};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(IKeyStorageProvider::CryptoMaterialDataType{dummyData, expectedKeySize}));

    ASSERT_EQ(decapsulator.DecapsulateKey(in,
                                          sizeof(in),
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keyGeneratorGuid,
                                          keyVersionStamp,
                                          keySize),
              CryptoErrc::kNoError);

    ASSERT_EQ(keyId, expectedKeyId);
    ASSERT_EQ(keySize, expectedKeySize);
    ASSERT_FALSE(keyGeneratorGuid.IsNil());
    ASSERT_NE(keyVersionStamp, 0);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyFailedSetMaterial)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::uint8_t in[api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE]{0};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId;
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    size_t keySize;

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);

    const std::uint32_t expectedKeyId = 23;
    EXPECT_CALL(mKsp, InsertCryptoObject).WillRepeatedly(Return(expectedKeyId));

    const std::size_t expectedKeySize = 16;
    const std::uint8_t dummyData[expectedKeySize]{0};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(IKeyStorageProvider::CryptoMaterialDataType{dummyData, expectedKeySize}));

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          sizeof(in),
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keyGeneratorGuid,
                                          keyVersionStamp,
                                          keySize),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyAesKeyUnwrapFails)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::uint8_t in[api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE]{0};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId;
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    size_t keySize;

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap).WillOnce(Return(-1));

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          sizeof(in),
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keyGeneratorGuid,
                                          keyVersionStamp,
                                          keySize),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyInputBufferTooSmall)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    const std::uint8_t in[2]{0};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId;
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    size_t keySize;

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          sizeof(in),
                                          0,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keyGeneratorGuid,
                                          keyVersionStamp,
                                          keySize),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateSeedFailedProcessBlockWithoutPadding)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    const std::uint8_t in[16]{0};
    std::uint32_t keyId;
    size_t keySize;
    ara::crypto::Guid generatorGuid;
    std::uint64_t versionStamp;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(-1));

    ASSERT_NE(
        decapsulator.DecapsulateSeed(in, sizeof(in), keyId, keySize, generatorGuid, versionStamp),
        CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyFailedKdf)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::uint8_t in[api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE]{0};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId;
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    size_t keySize;

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);

    const std::uint32_t expectedKeyId = 23;
    EXPECT_CALL(mKsp, InsertCryptoObject).WillRepeatedly(Return(expectedKeyId));

    const std::size_t expectedKeySize = 16;
    const std::uint8_t dummyData[expectedKeySize]{0};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(IKeyStorageProvider::CryptoMaterialDataType{dummyData, expectedKeySize}));
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          sizeof(in),
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keyGeneratorGuid,
                                          keyVersionStamp,
                                          keySize),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateFailedInsertCryptoObject)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::uint8_t in[api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE]{0};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId;
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    size_t keySize;

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);

    const std::size_t expectedKeySize = 16;
    const std::uint8_t dummyData[expectedKeySize]{0};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(IKeyStorageProvider::CryptoMaterialDataType{dummyData, expectedKeySize}));

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Return(ara::core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          sizeof(in),
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keyGeneratorGuid,
                                          keyVersionStamp,
                                          keySize),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyFailedDecapsulateMaterial)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::uint8_t in[api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE]{0};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId;
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    size_t keySize;

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);

    const std::size_t expectedKeySize = 16;
    const std::uint8_t dummyData[expectedKeySize]{0};

    ON_CALL(mKsp, GetCryptoObjectData)
        .WillByDefault(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));
    Expectation defaultCorrectResult =
        EXPECT_CALL(mKsp, GetCryptoObjectData)
            .Times(2)
            .WillRepeatedly(
                Return(IKeyStorageProvider::CryptoMaterialDataType{dummyData, expectedKeySize}));

    EXPECT_CALL(mKsp, GetCryptoObjectData).After(defaultCorrectResult);

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          sizeof(in),
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keyGeneratorGuid,
                                          keyVersionStamp,
                                          keySize),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyFailedDecapsulateMaterialInsertCryptoObject)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::uint8_t in[api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE]{0};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId;
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    size_t keySize;

    std::uint8_t salt[] = {0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt, sizeof(salt));
    dw->SetKeySize(16);

    ON_CALL(mKsp, InsertCryptoObject)
        .WillByDefault(Return(ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));
    Expectation defaultCorrectResult =
        EXPECT_CALL(mKsp, InsertCryptoObject)
            .Times(2)
            .WillRepeatedly(Return(ara::core::Result<ResourceId>::FromValue()));

    EXPECT_CALL(mKsp, InsertCryptoObject).After(defaultCorrectResult);

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          sizeof(in),
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keyGeneratorGuid,
                                          keyVersionStamp,
                                          keySize),
              CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
