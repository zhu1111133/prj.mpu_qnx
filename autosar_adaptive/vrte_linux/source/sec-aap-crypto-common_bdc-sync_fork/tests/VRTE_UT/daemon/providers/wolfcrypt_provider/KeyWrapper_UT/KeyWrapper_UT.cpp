#include <cstring>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "datastore/DataStore.hpp"
#include "guid.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "providers/KeyWrapper.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/KeyWrapperImpl.hpp"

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

std::shared_ptr<datastore::keywrapper::DataWrapper> GetDw()
{
    std::uint64_t keyWrapperId = 1;
    datastore::GetInstance().KeyWrapper.Add(keyWrapperId);
    return datastore::GetInstance().KeyWrapper.Get(keyWrapperId);
}

class DaemonWolfsslKeyWrapper : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
};

TEST_F(DaemonWolfsslKeyWrapper, KeyWrapperInitNoIncrement)
{
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    std::uint64_t keyWrapperId = 1;
    datastore::GetInstance().KeyWrapper.Add(keyWrapperId);
    providers::wolfcrypt_provider::KeyWrapperImpl provider{
        datastore::GetInstance().KeyWrapper.Get(keyWrapperId),
        mKsp};
    std::uint32_t keyId = 2;

    ASSERT_TRUE(provider.SetKey(keyId) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, KeyWrapperSetDataWrapper)
{
    std::uint64_t keyWrapperId = 1;
    datastore::GetInstance().KeyWrapper.Add(keyWrapperId);
    providers::wolfcrypt_provider::KeyWrapperImpl provider{
        datastore::GetInstance().KeyWrapper.Get(keyWrapperId),
        mKsp};

    datastore::keywrapper::DataWrapper::Sptr dataWrapper =
        datastore::GetInstance().KeyWrapper.Get(1);
    provider.SetDataWrapper(dataWrapper);
}

TEST_F(DaemonWolfsslKeyWrapper, SetKey)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    std::uint32_t keyId = 1;

    ASSERT_TRUE(provider.SetKey(keyId) == ara::crypto::CryptoErrc::kNoError)
        << MakeErrorCode(provider.SetKey(keyId), 0).Message();
}

TEST_F(DaemonWolfsslKeyWrapper, SetKeyFailed)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_FALSE(provider.SetKey(0) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, SetKeyKeyHasIncompatibleCryptoProvider)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                CryptoErrc::kRuntimeFault)));

    ASSERT_NE(provider.SetKey(42), CryptoErrc::kNoError);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    const auto err = provider.SetKey(42);
    ASSERT_EQ(err, CryptoErrc::kIncompatibleObject) << MakeErrorCode(err, 0).Message();
}

TEST_F(DaemonWolfsslKeyWrapper, WrapKeyMaterial)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t keyId = 1;

    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    ASSERT_TRUE(provider.WrapKeyMaterial(keyId, out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, WrapData)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    ASSERT_TRUE(provider.WrapData(data, sizeof(data), out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, WrapKeyMaterialFails)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t keyId = 1;

    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    EXPECT_CALL(mWolfssl, wc_AesKeyWrap).WillOnce(Return(-1));
    auto res = provider.WrapKeyMaterial(keyId, out.data(), outSize);
    ASSERT_FALSE(res == ara::crypto::CryptoErrc::kNoError) << "WrapKeyMaterial failed";
}

TEST_F(DaemonWolfsslKeyWrapper, WrapDataFails)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);

    EXPECT_CALL(mWolfssl, wc_AesKeyWrap).WillOnce(Return(-1));
    auto res = provider.WrapData(data, sizeof(data), out.data(), outSize);
    ASSERT_FALSE(res == ara::crypto::CryptoErrc::kNoError) << "WrapData failed";
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapSeed)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t wrapKeyId = 1;

    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    ASSERT_TRUE(provider.WrapKeyMaterial(wrapKeyId, out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);
    std::uint64_t algId = CtxAlgId::KEYWRAP_AES_128;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId;
    ara::crypto::Guid generator;
    std::size_t keyActualSize;
    std::uint64_t version;

    ASSERT_TRUE(provider.UnwrapSeed(out.data(),
                                    outSize,
                                    algId,
                                    allowedUsage,
                                    keyId,
                                    generator,
                                    keyActualSize,
                                    version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapSeedFails)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t keyId = 1;

    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    ASSERT_TRUE(provider.WrapKeyMaterial(keyId, out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);
    std::uint64_t algId = CtxAlgId::KEYWRAP_AES_128;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId1;
    ara::crypto::Guid generator;
    std::size_t keyActualSize;
    std::uint64_t version;

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap).WillOnce(Return(-1));

    auto res = provider.UnwrapSeed(out.data(),
                                   outSize,
                                   algId,
                                   allowedUsage,
                                   keyId1,
                                   generator,
                                   keyActualSize,
                                   version);
    ASSERT_FALSE(res == ara::crypto::CryptoErrc::kNoError) << "UnwrapSeed failed";
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapKey)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t keyId = 1;
    svc::crypto::datastore::keywrapper::Data keyData;
    keyData.KeyId = 32;
    GetDw()->Set(keyData);

    const std::size_t buffSize = api::utils::AES_KEYWRAP_BLOCK_SIZE * api::utils::SYMM_KEY_SIZE_16;
    std::uint8_t buff[buffSize];
    std::size_t outSize = buffSize;

    ASSERT_TRUE(provider.WrapKeyMaterial(keyId, buff, outSize) ==
                ara::crypto::CryptoErrc::kNoError);

    std::uint64_t algId = CtxAlgId::KEYWRAP_AES_128;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId1;
    std::uint32_t keyId2;
    std::size_t size1;
    std::size_t size2;
    ara::crypto::Guid generator;
    std::uint64_t version;

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap)
        .WillOnce(Invoke([](const byte* key,
                            word32 keySz,
                            const byte* in,
                            word32 inSz,
                            byte* out,
                            word32 outSz,
                            const byte* iv) -> int {
            std::memset(out, 42, outSz);
            return 20;
        }));

    ASSERT_TRUE(provider.UnwrapKey(buff,
                                   buffSize,
                                   algId,
                                   allowedUsage,
                                   keyId1,
                                   keyId2,
                                   generator,
                                   size1,
                                   size2,
                                   version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapKeyFails)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t keyId = 1;

    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    ASSERT_TRUE(provider.WrapKeyMaterial(keyId, out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);

    std::uint64_t algId = CtxAlgId::KEYWRAP_AES_128;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId1;
    std::uint32_t keyId2;
    ara::crypto::Guid generator;
    std::size_t keyActualSize1;
    std::size_t keyActualSize2;
    std::uint64_t version;

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap).WillOnce(Return(-1));

    auto res = provider.UnwrapKey(out.data(),
                                  outSize,
                                  algId,
                                  allowedUsage,
                                  keyId1,
                                  keyId2,
                                  generator,
                                  keyActualSize1,
                                  keyActualSize2,
                                  version);
    ASSERT_FALSE(res == ara::crypto::CryptoErrc::kNoError) << "UnwrapKeyFailed";
}
TEST_F(DaemonWolfsslKeyWrapper, UnWrapData)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    ASSERT_TRUE(provider.WrapData(data, sizeof(data), out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);

    std::vector<uint8_t> outData(outSize);
    ASSERT_TRUE(provider.UnwrapData(out.data(), outSize, outData.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnWrapDataFails)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    ASSERT_TRUE(provider.WrapData(data, sizeof(data), out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);

    std::vector<uint8_t> outData(outSize);

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap).WillOnce(Return(-1));

    auto res = provider.UnwrapData(out.data(), outSize, outData.data(), outSize);
    ASSERT_FALSE(res == ara::crypto::CryptoErrc::kNoError) << "UnWrapData failed";
}

TEST_F(DaemonWolfsslKeyWrapper, WrapKeyMaterialFailedKey)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t keyId = 1;
    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));
    ASSERT_FALSE(provider.WrapKeyMaterial(keyId, out.data(), outSize) ==
                 ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, WrapKeyMaterialFailedKek)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t keyId = 1;
    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);

    ON_CALL(mKsp, GetCryptoObjectData)
        .WillByDefault(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));
    Expectation defaultData =
        EXPECT_CALL(mKsp, GetCryptoObjectData)
            .Times(1)
            .WillRepeatedly(Return(
                core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue()));

    EXPECT_CALL(mKsp, GetCryptoObjectData).After(defaultData);
    ASSERT_FALSE(provider.WrapKeyMaterial(keyId, out.data(), outSize) ==
                 ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, WrapKeyMaterialFailedKekWhile)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t keyId = 1;
    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    const std::uint8_t srcKm[8]{0};

    ON_CALL(mKsp, GetCryptoObjectData)
        .WillByDefault(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
                {srcKm, sizeof(srcKm)})));

    ASSERT_TRUE(provider.WrapKeyMaterial(keyId, out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, WrapKeyMaterialFailedKekWhileFalse)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t keyId = 1;
    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    const std::uint8_t srcKm[9]{0};

    ON_CALL(mKsp, GetCryptoObjectData)
        .WillByDefault(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
                {srcKm, sizeof(srcKm)})));

    ASSERT_TRUE(provider.WrapKeyMaterial(keyId, out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapSeedFailedGetCryptoObjectData)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t wrapKeyId = 1;

    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    ASSERT_TRUE(provider.WrapKeyMaterial(wrapKeyId, out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);
    std::uint64_t algId = CtxAlgId::KEYWRAP_AES_128;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId;
    ara::crypto::Guid generator;
    std::size_t keyActualSize;
    std::uint64_t version;

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));

    ASSERT_FALSE(provider.UnwrapSeed(out.data(),
                                     outSize,
                                     algId,
                                     allowedUsage,
                                     keyId,
                                     generator,
                                     keyActualSize,
                                     version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapSeedFailedWolfsslBuffer)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t wrapKeyId = 1;

    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    ASSERT_TRUE(provider.WrapKeyMaterial(wrapKeyId, out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);
    std::uint64_t algId = CtxAlgId::KEYWRAP_AES_128;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId;
    ara::crypto::Guid generator;
    std::size_t keyActualSize = api::utils::AES_WRAP_KEY_SIZE;
    std::uint64_t version;

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap)
        .WillOnce(Invoke([](const byte* key,
                            word32 keySz,
                            const byte* in,
                            word32 inSz,
                            byte* out,
                            word32 outSz,
                            const byte* iv) -> int {
            std::memset(out, 42, outSz);
            return 2;
        }));

    ASSERT_TRUE(provider.UnwrapSeed(out.data(),
                                    api::utils::AES_WRAP_KEY_SIZE,
                                    algId,
                                    allowedUsage,
                                    keyId,
                                    generator,
                                    keyActualSize,
                                    version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapSeedFailedInsertCryptoObject)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t wrapKeyId = 1;

    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);
    ASSERT_TRUE(provider.WrapKeyMaterial(wrapKeyId, out.data(), outSize) ==
                ara::crypto::CryptoErrc::kNoError);
    std::uint64_t algId = CtxAlgId::KEYWRAP_AES_128;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId;
    ara::crypto::Guid generator;
    std::size_t keyActualSize = api::utils::AES_WRAP_KEY_SIZE;
    std::uint64_t version;

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(ara::core::Result<ResourceId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));
    ASSERT_FALSE(provider.UnwrapSeed(out.data(),
                                     outSize,
                                     algId,
                                     allowedUsage,
                                     keyId,
                                     generator,
                                     keyActualSize,
                                     version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapKeyFailedKek)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    const std::size_t buffSize = api::utils::AES_KEYWRAP_BLOCK_SIZE * api::utils::SYMM_KEY_SIZE_16;
    std::uint8_t buff[buffSize];
    std::uint64_t algId = CtxAlgId::KEYWRAP_AES_128;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId1;
    std::uint32_t keyId2;
    std::size_t size1;
    std::size_t size2;
    ara::crypto::Guid generator;
    std::uint64_t version;

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));

    ASSERT_FALSE(provider.UnwrapKey(buff,
                                    buffSize,
                                    algId,
                                    allowedUsage,
                                    keyId1,
                                    keyId2,
                                    generator,
                                    size1,
                                    size2,
                                    version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapKeyFailedKeyBuffer)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    svc::crypto::datastore::keywrapper::Data keyData;
    keyData.KeyId = 32;
    GetDw()->Set(keyData);

    const std::size_t buffSize = api::utils::AES_KEYWRAP_BLOCK_SIZE * api::utils::SYMM_KEY_SIZE_16;
    std::uint8_t buff[buffSize];

    std::uint64_t algId = CtxAlgId::KEYWRAP_AES_128;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId1;
    std::uint32_t keyId2;
    std::size_t size1;
    std::size_t size2;
    ara::crypto::Guid generator;
    std::uint64_t version;

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap)
        .WillOnce(Invoke([](const byte* key,
                            word32 keySz,
                            const byte* in,
                            word32 inSz,
                            byte* out,
                            word32 outSz,
                            const byte* iv) -> int {
            std::memset(out, 42, outSz);
            return 1;
        }));

    ASSERT_TRUE(provider.UnwrapKey(buff,
                                   buffSize,
                                   algId,
                                   allowedUsage,
                                   keyId1,
                                   keyId2,
                                   generator,
                                   size1,
                                   size2,
                                   version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapKeyPrivateAlgIdFailedRNG)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t keyId = 1;
    svc::crypto::datastore::keywrapper::Data keyData;
    keyData.KeyId = 32;
    GetDw()->Set(keyData);

    const std::size_t buffSize = api::utils::AES_KEYWRAP_BLOCK_SIZE * api::utils::SYMM_KEY_SIZE_16;
    std::uint8_t buff[buffSize];
    std::size_t outSize = buffSize;

    ASSERT_TRUE(provider.WrapKeyMaterial(keyId, buff, outSize) ==
                ara::crypto::CryptoErrc::kNoError);

    std::uint64_t algId = CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId1;
    std::uint32_t keyId2;
    std::size_t size1;
    std::size_t size2;
    ara::crypto::Guid generator;
    std::uint64_t version;

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap)
        .WillOnce(Invoke([](const byte* key,
                            word32 keySz,
                            const byte* in,
                            word32 inSz,
                            byte* out,
                            word32 outSz,
                            const byte* iv) -> int {
            std::memset(out, 42, outSz);
            return 20;
        }));

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(-1));

    ASSERT_TRUE(provider.UnwrapKey(buff,
                                   buffSize,
                                   algId,
                                   allowedUsage,
                                   keyId1,
                                   keyId2,
                                   generator,
                                   size1,
                                   size2,
                                   version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapKeyPrivateAlgIdFailedInitPrivKey)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};
    std::uint32_t keyId = 1;

    svc::crypto::datastore::keywrapper::Data keyData;
    keyData.KeyId = 32;
    GetDw()->Set(keyData);

    const std::size_t buffSize = api::utils::AES_KEYWRAP_BLOCK_SIZE * api::utils::SYMM_KEY_SIZE_16;
    std::uint8_t buff[buffSize];
    std::size_t outSize = buffSize;

    ASSERT_TRUE(provider.WrapKeyMaterial(keyId, buff, outSize) ==
                ara::crypto::CryptoErrc::kNoError);

    std::uint64_t algId = CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId1;
    std::uint32_t keyId2;
    std::size_t size1;
    std::size_t size2;
    ara::crypto::Guid generator;
    std::uint64_t version;

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap)
        .WillOnce(Invoke([](const byte* key,
                            word32 keySz,
                            const byte* in,
                            word32 inSz,
                            byte* out,
                            word32 outSz,
                            const byte* iv) -> int {
            std::memset(out, 42, outSz);
            return 20;
        }));

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));

    ASSERT_TRUE(provider.UnwrapKey(buff,
                                   buffSize,
                                   algId,
                                   allowedUsage,
                                   keyId1,
                                   keyId2,
                                   generator,
                                   size1,
                                   size2,
                                   version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapKeyPrivateAlgIdFailedInitPrivKeyRNG)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    svc::crypto::datastore::keywrapper::Data keyData;
    keyData.KeyId = 32;
    GetDw()->Set(keyData);

    const std::size_t buffSize = api::utils::AES_KEYWRAP_BLOCK_SIZE * api::utils::SYMM_KEY_SIZE_16;
    std::uint8_t buff[buffSize];

    std::uint64_t algId = CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId1;
    std::uint32_t keyId2;
    std::size_t size1;
    std::size_t size2;
    ara::crypto::Guid generator;
    std::uint64_t version;

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap)
        .WillOnce(Invoke([](const byte* key,
                            word32 keySz,
                            const byte* in,
                            word32 inSz,
                            byte* out,
                            word32 outSz,
                            const byte* iv) -> int {
            std::memset(out, 42, outSz);
            return 20;
        }));

    ON_CALL(mKsp, GetCryptoObjectData)
        .WillByDefault(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));
    Expectation defaultData =
        EXPECT_CALL(mKsp, GetCryptoObjectData)
            .Times(1)
            .WillRepeatedly(Return(
                core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue()));

    EXPECT_CALL(mKsp, GetCryptoObjectData).After(defaultData);

    ASSERT_TRUE(provider.UnwrapKey(buff,
                                   buffSize,
                                   algId,
                                   allowedUsage,
                                   keyId1,
                                   keyId2,
                                   generator,
                                   size1,
                                   size2,
                                   version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapKeyPrivateAlgIdFailedRsaPrivKeyDecode)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    svc::crypto::datastore::keywrapper::Data keyData;
    keyData.KeyId = 32;
    GetDw()->Set(keyData);

    const std::size_t buffSize = api::utils::AES_KEYWRAP_BLOCK_SIZE * api::utils::SYMM_KEY_SIZE_16;
    std::uint8_t buff[buffSize];

    std::uint64_t algId = CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId1;
    std::uint32_t keyId2;
    std::size_t size1;
    std::size_t size2;
    ara::crypto::Guid generator;
    std::uint64_t version;

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap)
        .WillOnce(Invoke([](const byte* key,
                            word32 keySz,
                            const byte* in,
                            word32 inSz,
                            byte* out,
                            word32 outSz,
                            const byte* iv) -> int {
            std::memset(out, 42, outSz);
            return 20;
        }));

    EXPECT_CALL(mWolfssl, wc_RsaPrivateKeyDecode).WillOnce(Return(-1));

    ASSERT_TRUE(provider.UnwrapKey(buff,
                                   buffSize,
                                   algId,
                                   allowedUsage,
                                   keyId1,
                                   keyId2,
                                   generator,
                                   size1,
                                   size2,
                                   version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapKeyPrivateAlgIdFailedGetCryptoObjectContentProps)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    svc::crypto::datastore::keywrapper::Data keyData;
    keyData.KeyId = 32;
    GetDw()->Set(keyData);

    const std::size_t buffSize = api::utils::AES_KEYWRAP_BLOCK_SIZE * api::utils::SYMM_KEY_SIZE_16;
    std::uint8_t buff[buffSize];

    std::uint64_t algId = CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId1;
    std::uint32_t keyId2;
    std::size_t size1;
    std::size_t size2;
    ara::crypto::Guid generator;
    std::uint64_t version;

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap)
        .WillOnce(Invoke([](const byte* key,
                            word32 keySz,
                            const byte* in,
                            word32 inSz,
                            byte* out,
                            word32 outSz,
                            const byte* iv) -> int {
            std::memset(out, 42, outSz);
            return 20;
        }));

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));

    ASSERT_TRUE(provider.UnwrapKey(buff,
                                   buffSize,
                                   algId,
                                   allowedUsage,
                                   keyId1,
                                   keyId2,
                                   generator,
                                   size1,
                                   size2,
                                   version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnwrapKeyFailedLoadPublicFromPrivateInsert)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    svc::crypto::datastore::keywrapper::Data keyData;
    keyData.KeyId = 32;
    GetDw()->Set(keyData);

    const std::size_t buffSize = api::utils::AES_KEYWRAP_BLOCK_SIZE * api::utils::SYMM_KEY_SIZE_16;
    std::uint8_t buff[buffSize];

    std::uint64_t algId = CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048;
    std::uint32_t allowedUsage = kAllowKeyImporting;
    std::uint32_t keyId1;
    std::uint32_t keyId2;
    std::size_t size1;
    std::size_t size2;
    ara::crypto::Guid generator;
    std::uint64_t version;

    EXPECT_CALL(mWolfssl, wc_AesKeyUnWrap)
        .WillOnce(Invoke([](const byte* key,
                            word32 keySz,
                            const byte* in,
                            word32 inSz,
                            byte* out,
                            word32 outSz,
                            const byte* iv) -> int {
            std::memset(out, 42, outSz);
            return 20;
        }));

    ON_CALL(mKsp, InsertCryptoObject)
        .WillByDefault(
            Return(ara::core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));
    Expectation defaultData =
        EXPECT_CALL(mKsp, InsertCryptoObject)
            .Times(1)
            .WillRepeatedly(Return(ara::core::Result<ResourceId>::FromValue()));

    EXPECT_CALL(mKsp, InsertCryptoObject).After(defaultData);

    ASSERT_TRUE(provider.UnwrapKey(buff,
                                   buffSize,
                                   algId,
                                   allowedUsage,
                                   keyId1,
                                   keyId2,
                                   generator,
                                   size1,
                                   size2,
                                   version) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, WrapDataFailedKek)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));
    ASSERT_FALSE(provider.WrapData(data, sizeof(data), out.data(), outSize) ==
                 ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslKeyWrapper, UnWrapDataFailedKek)
{
    providers::wolfcrypt_provider::KeyWrapperImpl provider{GetDw(), mKsp};

    std::size_t outSize = api::utils::AES_WRAP_KEY_SIZE;
    std::vector<std::uint8_t> out(outSize);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                ara::crypto::CryptoErrc::kUnreservedResource)));
    std::vector<uint8_t> outData(outSize);

    ASSERT_FALSE(provider.UnwrapData(out.data(), outSize, outData.data(), outSize) ==
                 ara::crypto::CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
