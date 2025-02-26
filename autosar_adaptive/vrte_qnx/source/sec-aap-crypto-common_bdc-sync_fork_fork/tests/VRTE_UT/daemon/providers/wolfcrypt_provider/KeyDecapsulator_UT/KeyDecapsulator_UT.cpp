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
    IKeyStorageProvider::CryptoMaterialContentPropertiesType mContentPropsFromKsp;
};

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateSeed)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    const std::array<std::uint8_t, 16> in{};
    std::uint32_t keyId{};
    size_t keySize{};
    ara::crypto::CryptoObjectUid generatorGuid{};

    const std::uint32_t expectedKeyId = 23;
    EXPECT_CALL(mKsp, InsertCryptoObject).WillOnce(Return(expectedKeyId));

    const std::size_t expectedKeySize = 16;
    auto rsaFunction =
        [](const byte*, word32, byte*, word32* outLen, int, RsaKey*, WC_RNG*) -> int {
        *outLen = expectedKeySize;
        return 0;
    };
    EXPECT_CALL(mWolfssl, wc_RsaFunction).WillOnce(Invoke(rsaFunction));

    ASSERT_EQ(decapsulator.DecapsulateSeed(in, keyId, keySize, generatorGuid),
              CryptoErrc::kNoError);

    ASSERT_EQ(keyId, expectedKeyId);
    ASSERT_EQ(keySize, expectedKeySize);
    ASSERT_FALSE(generatorGuid.IsNil());
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateSeedInsertFails)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    const std::array<uint8_t, 16> in{};
    std::uint32_t keyId{};
    size_t keySize{};
    ara::crypto::CryptoObjectUid generatorGuid{};

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(decapsulator.DecapsulateSeed(in, keyId, keySize, generatorGuid),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, SetKeyInvalidKeyId)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(mContentPropsFromKsp));
    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(decapsulator.SetKey(42), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, SetKeyInvalidProvider)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(mContentPropsFromKsp));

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
    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(mContentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::array<uint8_t, api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE> in{};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId{};
    ara::crypto::CryptoObjectUid keyGeneratorGuid{};
    size_t keySize{};

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    const std::uint32_t expectedKeyId = 23;
    EXPECT_CALL(mKsp, InsertCryptoObject).WillRepeatedly(Return(expectedKeyId));

    const std::size_t expectedKeySize = 16;
    const std::array<uint8_t, expectedKeySize> dummyData{};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(IKeyStorageProvider::CryptoMaterialDataType{dummyData}));

    ASSERT_EQ(decapsulator.DecapsulateKey(in,
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keySize,
                                          keyGeneratorGuid),
              CryptoErrc::kNoError);

    ASSERT_EQ(keyId, expectedKeyId);
    ASSERT_EQ(keySize, expectedKeySize);
    ASSERT_FALSE(keyGeneratorGuid.IsNil());
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyFailedSetMaterial)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(mContentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::array<uint8_t, api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE> in{};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId{};
    ara::crypto::CryptoObjectUid keyGeneratorGuid{};
    size_t keySize{};

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    const std::uint32_t expectedKeyId = 23;
    EXPECT_CALL(mKsp, InsertCryptoObject).WillRepeatedly(Return(expectedKeyId));

    const std::size_t expectedKeySize = 16;
    const std::array<uint8_t, expectedKeySize> dummyData{};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(IKeyStorageProvider::CryptoMaterialDataType{dummyData}));

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keySize,
                                          keyGeneratorGuid),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyAesKeyUnwrapFails)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(mContentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::array<uint8_t, api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE> in{};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId{};
    ara::crypto::CryptoObjectUid keyGeneratorGuid{};
    size_t keySize{};

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap).WillOnce(Return(-1));

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keySize,
                                          keyGeneratorGuid),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyInputBufferTooSmall)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    const std::array<uint8_t, 2> in{};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId{};
    ara::crypto::CryptoObjectUid keyGeneratorGuid{};
    size_t keySize{};

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          0,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keySize,
                                          keyGeneratorGuid),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateSeedFailedProcessBlockWithoutPadding)
{
    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};

    const std::array<uint8_t, 16> in{};
    std::uint32_t keyId{};
    size_t keySize{};
    ara::crypto::CryptoObjectUid generatorGuid{};

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(-1));

    ASSERT_NE(decapsulator.DecapsulateSeed(in, keyId, keySize, generatorGuid),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyFailedKdf)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(mContentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::array<uint8_t, api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE> in{};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId{};
    ara::crypto::CryptoObjectUid keyGeneratorGuid{};
    size_t keySize{};

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    const std::uint32_t expectedKeyId = 23;
    EXPECT_CALL(mKsp, InsertCryptoObject).WillRepeatedly(Return(expectedKeyId));

    const std::size_t expectedKeySize = 16;
    const std::array<uint8_t, expectedKeySize> dummyData{};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(IKeyStorageProvider::CryptoMaterialDataType{dummyData}));
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keySize,
                                          keyGeneratorGuid),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateFailedInsertCryptoObject)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(mContentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::array<uint8_t, api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE> in{};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId{};
    ara::crypto::CryptoObjectUid keyGeneratorGuid{};
    size_t keySize{};

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    const std::size_t expectedKeySize = 16;
    const std::array<uint8_t, expectedKeySize> dummyData{};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(IKeyStorageProvider::CryptoMaterialDataType{dummyData}));

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(
            Return(ara::core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keySize,
                                          keyGeneratorGuid),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyFailedDecapsulateMaterial)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(mContentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::array<uint8_t, api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE> in{};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId{};
    ara::crypto::CryptoObjectUid keyGeneratorGuid{};
    size_t keySize{};

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    const std::size_t expectedKeySize = 16;
    const std::array<uint8_t, expectedKeySize> dummyData{};

    ON_CALL(mKsp, GetCryptoObjectData)
        .WillByDefault(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));
    Expectation defaultCorrectResult =
        EXPECT_CALL(mKsp, GetCryptoObjectData)
            .Times(2)
            .WillRepeatedly(Return(IKeyStorageProvider::CryptoMaterialDataType{dummyData}));

    EXPECT_CALL(mKsp, GetCryptoObjectData).After(defaultCorrectResult);

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keySize,
                                          keyGeneratorGuid),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyDecapsulator, DecapsulateKeyFailedDecapsulateMaterialInsertCryptoObject)
{
    std::uint64_t kdfId = 0;
    datastore::GetInstance().Kdf.Add(kdfId);
    auto dw = datastore::GetInstance().Kdf.Get(kdfId);

    const std::uint32_t privKeyId = 1;

    providers::wolfcrypt_provider::KeyDecapsulatorImpl decapsulator{mKsp};
    mContentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillRepeatedly(Return(mContentPropsFromKsp));

    ASSERT_EQ(decapsulator.SetKey(privKeyId), CryptoErrc::kNoError);

    const std::array<uint8_t, api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE> in{};

    ara::crypto::CryptoAlgId kekAlgId{KeyAlgId::kAes128};
    ara::crypto::CryptoAlgId keyingDataAlgId{KeyAlgId::kAes128};
    ara::crypto::AllowedUsageFlags allowedUsage{kAllowKdfMaterialAnyUsage};
    std::uint32_t keyId{};
    ara::crypto::CryptoObjectUid keyGeneratorGuid{};
    size_t keySize{};

    const std::array<uint8_t, 4> salt{0x00, 0x01, 0x02, 0x03};
    dw->SetSalt(salt);
    dw->SetTargetKeySize(16);

    ON_CALL(mKsp, InsertCryptoObject)
        .WillByDefault(Return(ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));
    Expectation defaultCorrectResult =
        EXPECT_CALL(mKsp, InsertCryptoObject)
            .Times(2)
            .WillRepeatedly(Return(ara::core::Result<ResourceId>::FromValue()));

    EXPECT_CALL(mKsp, InsertCryptoObject).After(defaultCorrectResult);

    ASSERT_NE(decapsulator.DecapsulateKey(in,
                                          kdfId,
                                          kekAlgId,
                                          keyingDataAlgId,
                                          allowedUsage,
                                          keyId,
                                          keySize,
                                          keyGeneratorGuid),
              CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
