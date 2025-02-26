#include <cstring>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "BytesUtil.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "providers/wolfcrypt_provider/SigEncodeImpl.hpp"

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

class DaemonWolfsslSigEncode : public ::testing::Test
{
protected:
    NiceMock<MockKeyStorageProvider> mKsp;
    NiceMock<MockWolfsslLib> mWolfssl;
};

TEST_F(DaemonWolfsslSigEncode, SetKey)
{
    providers::wolfcrypt_provider::SigEncodeImpl provider{mKsp};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(provider.SetKey(0), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslSigEncode, SetKeyKeyHasIncompatibleCryptoProvider)
{
    providers::wolfcrypt_provider::SigEncodeImpl provider{mKsp};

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

TEST_F(DaemonWolfsslSigEncode, SetKeyFails)
{
    providers::wolfcrypt_provider::SigEncodeImpl provider{mKsp};

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_NE(provider.SetKey(0), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslSigEncode, SignAndEncode)
{
    providers::wolfcrypt_provider::SigEncodeImpl provider{mKsp};

    std::uint8_t expected[16]{0};
    EXPECT_CALL(mWolfssl, wc_RsaSSL_Sign)
        .WillOnce(
            Invoke([expected](const byte*, word32, byte* out, word32, RsaKey*, WC_RNG*) -> int {
                std::memcpy(out, expected, sizeof(expected));
                return sizeof(expected);
            }));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_EQ(provider.SignAndEncode(in, sizeof(in), out, outSize), CryptoErrc::kNoError);

    ASSERT_EQ(outSize, sizeof(expected));
    ASSERT_TRUE(api::utils::bytes::eq(out, outSize, expected, sizeof(expected)));
}

TEST_F(DaemonWolfsslSigEncode, SignAndEncodeGetCryptoObjectDataFails)
{
    providers::wolfcrypt_provider::SigEncodeImpl provider{mKsp};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_NE(provider.SignAndEncode(in, sizeof(in), out, outSize), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslSigEncode, SignAndEncodeWcInitRngFails)
{
    providers::wolfcrypt_provider::SigEncodeImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(-1));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_NE(provider.SignAndEncode(in, sizeof(in), out, outSize), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslSigEncode, SignAndEncodeWcInitRsaKeyFails)
{
    providers::wolfcrypt_provider::SigEncodeImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_NE(provider.SignAndEncode(in, sizeof(in), out, outSize), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslSigEncode, SignAndEncodeWcRsaPrivateKeyDecodeFails)
{
    providers::wolfcrypt_provider::SigEncodeImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, wc_RsaPrivateKeyDecode).WillOnce(Return(-1));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_NE(provider.SignAndEncode(in, sizeof(in), out, outSize), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslSigEncode, SignAndEncodeWcRsaSetRNGFails)
{
    providers::wolfcrypt_provider::SigEncodeImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, wc_RsaSetRNG).WillOnce(Return(-1));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_NE(provider.SignAndEncode(in, sizeof(in), out, outSize), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslSigEncode, SignAndEncodWcRsaSSLSignFails)
{
    providers::wolfcrypt_provider::SigEncodeImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, wc_RsaSSL_Sign).WillOnce(Return(-1));

    std::uint8_t in[16]{0};
    std::uint8_t out[32]{0};
    std::size_t outSize = sizeof(out);

    ASSERT_NE(provider.SignAndEncode(in, sizeof(in), out, outSize), CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
