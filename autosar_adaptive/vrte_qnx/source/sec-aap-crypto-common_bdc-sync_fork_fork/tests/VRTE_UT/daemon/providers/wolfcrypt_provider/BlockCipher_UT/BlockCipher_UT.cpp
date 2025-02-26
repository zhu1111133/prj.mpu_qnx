#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockIRuntimeKeyContainer.hpp"
#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "providers/wolfcrypt_provider/BlockCipherImpl.hpp"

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

class DaemonWolfsslBlockCipher : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
};

TEST_F(DaemonWolfsslBlockCipher, SetKey)
{
    providers::wolfcrypt_provider::BlockCipherImpl cipher{mKsp};

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(cipher.SetKey(0, CryptoTransform::kDecrypt), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslBlockCipher, SetKeyFails)
{
    providers::wolfcrypt_provider::BlockCipherImpl cipher{mKsp};

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));
    ASSERT_NE(cipher.SetKey(0, CryptoTransform::kDecrypt), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillRepeatedly(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));
    ASSERT_NE(cipher.SetKey(0, CryptoTransform::kDecrypt), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue()));
    EXPECT_CALL(mWolfssl, wc_AesSetKeyDirect).WillOnce(Return(-1));
    ASSERT_NE(cipher.SetKey(0, CryptoTransform::kDecrypt), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslBlockCipher, ContentPropsFails)
{
    constexpr std::uint32_t symmKey = 1;
    providers::wolfcrypt_provider::BlockCipherImpl blockCipher{mKsp};

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto setKeyRes = blockCipher.SetKey(symmKey, CryptoTransform::kDecrypt);
    ASSERT_EQ(setKeyRes, CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslBlockCipher, SetKeyDifferentProvider)
{
    constexpr std::uint32_t symmKey = 1;
    providers::wolfcrypt_provider::BlockCipherImpl blockCipher{mKsp};

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(blockCipher.SetKey(symmKey, CryptoTransform::kDecrypt),
              CryptoErrc::kIncompatibleObject);
}

TEST_F(DaemonWolfsslBlockCipher, ProcessBlocks)
{
    providers::wolfcrypt_provider::BlockCipherImpl cipher{mKsp};

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(cipher.SetKey(0, CryptoTransform::kDecrypt), CryptoErrc::kNoError);

    std::vector<std::uint8_t> in{1};
    ASSERT_EQ(cipher.ProcessBlocks(in, in), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslBlockCipher, ProcessBlocks_AES128_BlockSize)
{
    providers::wolfcrypt_provider::BlockCipherImpl cipher{mKsp};

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(cipher.SetKey(0, CryptoTransform::kEncrypt), CryptoErrc::kNoError);

    std::uint8_t in[16] = {1};
    ASSERT_EQ(cipher.ProcessBlocks(in, in), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslBlockCipher, ProcessBlocksFailed)
{
    providers::wolfcrypt_provider::BlockCipherImpl cipher{mKsp};

    std::vector<std::uint8_t> in;

    // outSize < inSize
    ASSERT_NE(cipher.ProcessBlocks({in.data(), 1}, in), CryptoErrc::kNoError);

    // in == nullptr
    ASSERT_NE(cipher.ProcessBlocks(in, in), CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
