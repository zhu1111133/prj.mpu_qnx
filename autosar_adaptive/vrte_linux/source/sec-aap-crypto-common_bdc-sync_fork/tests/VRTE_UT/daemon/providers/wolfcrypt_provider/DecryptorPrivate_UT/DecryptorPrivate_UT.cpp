#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "ara/crypto/common/crypto_error_domain.h"
#include "providers/wolfcrypt_provider/DecryptorPrivateImpl.hpp"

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

class DaemonWolfsslDecryptorPrivate : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
};

TEST_F(DaemonWolfsslDecryptorPrivate, SetKey)
{
    providers::wolfcrypt_provider::DecryptorPrivateImpl decryptor{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(decryptor.SetKey(0), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslDecryptorPrivate, SetKeyFails)
{
    providers::wolfcrypt_provider::DecryptorPrivateImpl decryptor{mKsp};

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    auto ret = decryptor.SetKey(0);
    ASSERT_EQ(ret, CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslDecryptorPrivate, ProcessBlock)
{
    providers::wolfcrypt_provider::DecryptorPrivateImpl decryptor{mKsp};

    std::vector<std::uint8_t> in;
    size_t outSize;

    ASSERT_EQ(decryptor.ProcessBlock(in.data(), in.size(), in.data(), outSize),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslDecryptorPrivate, ProcessBlockWithoutPadding)
{
    providers::wolfcrypt_provider::DecryptorPrivateImpl decryptor{mKsp};

    const std::uint8_t in[16]{0};

    std::uint8_t out[16]{0};
    size_t outSize = sizeof(out);

    ASSERT_EQ(decryptor.ProcessBlockWithoutPadding(in, sizeof(in), out, outSize),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslDecryptorPrivate, ProcessBlockFails)
{
    providers::wolfcrypt_provider::DecryptorPrivateImpl decryptor{mKsp};

    std::vector<std::uint8_t> in;
    size_t outSize;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(-1));
    ASSERT_NE(decryptor.ProcessBlock(in.data(), in.size(), in.data(), outSize),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_InitRng).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));
    ASSERT_NE(decryptor.ProcessBlock(in.data(), in.size(), in.data(), outSize),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillRepeatedly(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));
    ASSERT_NE(decryptor.ProcessBlock(in.data(), in.size(), in.data(), outSize),
              CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue()));
    EXPECT_CALL(mWolfssl, wc_RsaPrivateKeyDecode).WillOnce(Return(-1));
    ASSERT_NE(decryptor.ProcessBlock(in.data(), in.size(), in.data(), outSize),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_RsaPrivateKeyDecode).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_RsaSetRNG).WillOnce(Return(-1));
    ASSERT_NE(decryptor.ProcessBlock(in.data(), in.size(), in.data(), outSize),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_RsaSetRNG).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_RsaPrivateDecrypt).WillOnce(Return(-1));
    ASSERT_NE(decryptor.ProcessBlock(in.data(), in.size(), in.data(), outSize),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_RsaFunction).WillOnce(Return(-1));
    ASSERT_NE(decryptor.ProcessBlockWithoutPadding(in.data(), in.size(), in.data(), outSize),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslDecryptorPrivate, SetKeyKeyHasIncompatibleCryptoProvider)
{
    providers::wolfcrypt_provider::DecryptorPrivateImpl decryptor(mKsp);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    const auto err = decryptor.SetKey(42);
    ASSERT_EQ(err, CryptoErrc::kIncompatibleObject) << MakeErrorCode(err, 0).Message();
}

TEST_F(DaemonWolfsslDecryptorPrivate, SetKeyFailedGetContentPropsFailed)
{
    providers::wolfcrypt_provider::DecryptorPrivateImpl decryptor(mKsp);

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                CryptoErrc::kUnreservedResource)));

    auto ret = decryptor.SetKey(0);
    ASSERT_EQ(ret, CryptoErrc::kUnreservedResource);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
