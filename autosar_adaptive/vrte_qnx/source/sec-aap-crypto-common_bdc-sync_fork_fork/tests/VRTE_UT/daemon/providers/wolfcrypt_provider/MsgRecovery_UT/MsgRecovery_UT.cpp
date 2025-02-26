#include <cstring>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "BytesUtil.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "providers/wolfcrypt_provider/MsgRecoveryImpl.hpp"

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

class DaemonWolfsslMsgRecovery : public ::testing::Test
{
protected:
    NiceMock<MockKeyStorageProvider> mKsp;
    NiceMock<MockWolfsslLib> mWolfssl;
};

TEST_F(DaemonWolfsslMsgRecovery, SetKey)
{
    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    providers::wolfcrypt_provider::MsgRecoveryImpl provider{mKsp};
    const auto err = provider.SetKey(0);
    ASSERT_EQ(err, CryptoErrc::kNoError) << MakeErrorCode(err, 0).Message();
}

TEST_F(DaemonWolfsslMsgRecovery, SetKeyFails)
{
    providers::wolfcrypt_provider::MsgRecoveryImpl provider{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.SetKey(0), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMsgRecovery, SetKeyKeyHasIncompatibleCryptoProvider)
{
    providers::wolfcrypt_provider::MsgRecoveryImpl provider{mKsp};

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                CryptoErrc::kRuntimeFault)));

    ASSERT_NE(provider.SetKey(42), CryptoErrc::kNoError);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    const auto err = provider.SetKey(42);
    ASSERT_EQ(err, CryptoErrc::kIncompatibleObject) << MakeErrorCode(err, 0).Message();
}

TEST_F(DaemonWolfsslMsgRecovery, DecodeAndVerify)
{
    providers::wolfcrypt_provider::MsgRecoveryImpl provider{mKsp};

    std::uint8_t expected[16]{0};
    EXPECT_CALL(mWolfssl, wc_RsaSSL_Verify)
        .WillOnce(Invoke([expected](const byte*, word32, byte* out, word32, RsaKey*) -> int {
            std::memcpy(out, expected, sizeof(expected));
            return sizeof(expected);
        }));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_EQ(provider.DecodeAndVerify(in, out, outSize), CryptoErrc::kNoError);

    ASSERT_EQ(outSize, sizeof(expected));
    ASSERT_TRUE(api::utils::bytes::eq(out, outSize, expected, sizeof(expected)));
}

TEST_F(DaemonWolfsslMsgRecovery, DecodeAndVerifyGetCryptoObjectDataFails)
{
    providers::wolfcrypt_provider::MsgRecoveryImpl provider{mKsp};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_NE(provider.DecodeAndVerify(in, out, outSize), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMsgRecovery, DecodeAndVerifyWcInitRsaKeyFails)
{
    providers::wolfcrypt_provider::MsgRecoveryImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_NE(provider.DecodeAndVerify(in, out, outSize), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMsgRecovery, DecodeAndVerifyWcRsaPublicKeyDecodeFails)
{
    providers::wolfcrypt_provider::MsgRecoveryImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillOnce(Return(-1));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_NE(provider.DecodeAndVerify(in, out, outSize), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslMsgRecovery, SignAndEncodWcRsaSSLVerifyFails)
{
    providers::wolfcrypt_provider::MsgRecoveryImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, wc_RsaSSL_Verify).WillOnce(Return(-1));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_NE(provider.DecodeAndVerify(in, out, outSize), CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
