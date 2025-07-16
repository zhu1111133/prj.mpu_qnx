#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "MockIRamKeyContainer.hpp"
#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "datastore/DataStore.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/StreamCipherImpl.hpp"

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

const std::uint8_t kIv[16] = {
    0x76,
    0x49,
    0xAB,
    0xAC,
    0x81,
    0x19,
    0xB2,
    0x46,
    0xCE,
    0xE9,
    0x8E,
    0x9B,
    0x12,
    0xE9,
    0x19,
    0x7D,
};
const std::uint8_t kMsg[16] = {
    0xae,
    0x2d,
    0x8a,
    0x57,
    0x1e,
    0x03,
    0xac,
    0x9c,
    0x9e,
    0xb7,
    0x6f,
    0xac,
    0x45,
    0xaf,
    0x8e,
    0x51,
};
const std::size_t kIvSize = 16;
const std::size_t kMsgSize = 16;

class DaemonWolfsslStreamCipher : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;
};

TEST_F(DaemonWolfsslStreamCipher, CtrEncrypt)
{
    std::uint8_t out[kMsgSize];
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    ASSERT_TRUE(provider.CtrEncrypt(kMsg, kMsgSize, out, kMsgSize) ==
                ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslStreamCipher, CtrEncryptFails)
{
    std::uint8_t out[kMsgSize];

    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_AesCtrEncrypt).WillRepeatedly(Return(-1));

    ASSERT_TRUE(provider.CtrEncrypt(kMsg, kMsgSize, out, kMsgSize) ==
                ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CtrDecrypt)
{
    std::uint8_t out[kMsgSize];
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    ASSERT_TRUE(provider.CtrEncrypt(kMsg, kMsgSize, out, kMsgSize) ==
                ara::crypto::CryptoErrc::kNoError);

    std::uint8_t decryptOut[kMsgSize];

    ASSERT_TRUE(provider.CtrDecrypt(out, kMsgSize, decryptOut, kMsgSize) ==
                ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslStreamCipher, CtrDecryptFails)
{
    std::uint8_t out[kMsgSize];

    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    ASSERT_TRUE(provider.CtrEncrypt(kMsg, kMsgSize, out, kMsgSize) ==
                ara::crypto::CryptoErrc::kNoError);

    std::uint8_t decryptOut[kMsgSize];

    EXPECT_CALL(mWolfssl, wc_AesCtrEncrypt).WillRepeatedly(Return(-1));

    ASSERT_TRUE(provider.CtrDecrypt(out, kMsgSize, decryptOut, kMsgSize) ==
                ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, Cbc_ContentPropsFails)
{
    constexpr std::uint32_t symmKey = 1;
    providers::wolfcrypt_provider::StreamCipherImpl streamCipher{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(ara::core::Result<CryptoMaterialContentProps>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto setKeyRes = streamCipher.CbcSetKey(symmKey, CryptoTransform::kDecrypt);
    ASSERT_EQ(setKeyRes, CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslStreamCipher, Ctr_ContentPropsFails)
{
    constexpr std::uint32_t symmKey = 1;
    providers::wolfcrypt_provider::StreamCipherImpl streamCipher{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(ara::core::Result<CryptoMaterialContentProps>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto setKeyRes = streamCipher.CtrSetKey(symmKey, CryptoTransform::kDecrypt);
    ASSERT_EQ(setKeyRes, CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslStreamCipher, Cbc_SetKeyDifferentProvider)
{
    constexpr std::uint32_t symmKey = 1;
    providers::wolfcrypt_provider::StreamCipherImpl streamCipher{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(streamCipher.CbcSetKey(symmKey, CryptoTransform::kEncrypt),
              CryptoErrc::kIncompatibleObject);
}

TEST_F(DaemonWolfsslStreamCipher, Ctr_SetKeyDifferentProvider)
{
    constexpr std::uint32_t symmKey = 1;
    providers::wolfcrypt_provider::StreamCipherImpl streamCipher{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_EQ(streamCipher.CtrSetKey(symmKey, CryptoTransform::kEncrypt),
              CryptoErrc::kIncompatibleObject);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSetKeyFails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(0, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSetKey)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSetIV)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    ASSERT_TRUE(provider.CtrSetIV(kIv, sizeof(kIv)) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSetIV_InitFails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    const auto err = provider.CtrSetIV(nullptr, sizeof(kIv));
    ASSERT_NE(err, ara::crypto::CryptoErrc::kNoError) << MakeErrorCode(err, 0).Message();
}

TEST_F(DaemonWolfsslStreamCipher, CtrSetIV_IVFails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_TRUE(provider.CtrSetIV(kIv, sizeof(kIv)) ==
                ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSetIV_unit_32Fails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_TRUE(provider.CtrSetIV(42) == ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSetIV_Fails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_AesSetKeyDirect).WillRepeatedly(Return(-1));

    ASSERT_TRUE(provider.CtrSetIV(kIv, sizeof(kIv)) == ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSeek)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);
    ASSERT_TRUE(provider.CtrSeek(16, true) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSeek_BeginFalse)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    ASSERT_TRUE(provider.CtrSeek(16, false) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSeekResetFails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, mp_read_unsigned_bin).WillOnce(Return(-1));

    ASSERT_TRUE(provider.CtrSeek(16, true) == ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSeekUpdateFails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, mp_copy).WillOnce(Return(-1));

    ASSERT_TRUE(provider.CtrSeek(16, true) == ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSeekKeyFails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_TRUE(provider.CtrSeek(42, true) == ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSeeFails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_AesSetKeyDirect).WillOnce(Return(-1));

    ASSERT_TRUE(provider.CtrSeek(42, true) == ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CbcEncrypt)
{
    std::uint8_t out[kMsgSize];
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CbcSetKey(42, CryptoTransform::kDecrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    ASSERT_TRUE(provider.CbcEncrypt(kMsg, kMsgSize, out, kMsgSize) ==
                ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslStreamCipher, CbcEncrypt_Fails)
{
    std::uint8_t out[kMsgSize];
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CbcSetKey(42, CryptoTransform::kDecrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_AesCbcEncrypt).WillOnce(Return(-1));

    ASSERT_TRUE(provider.CbcEncrypt(kMsg, kMsgSize, out, kMsgSize) ==
                ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CbcDecrypt)
{
    std::uint8_t out[kMsgSize];

    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CbcSetKey(42, CryptoTransform::kDecrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    ASSERT_TRUE(provider.CbcEncrypt(kMsg, kMsgSize, out, kMsgSize) ==
                ara::crypto::CryptoErrc::kNoError);

    std::uint8_t decryptOut[kMsgSize];

    ASSERT_TRUE(provider.CbcDecrypt(out, kMsgSize, decryptOut, kMsgSize) ==
                ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslStreamCipher, CbcDecryptFails)
{
    std::uint8_t out[kMsgSize];

    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CbcSetKey(42, CryptoTransform::kDecrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    ASSERT_TRUE(provider.CbcEncrypt(kMsg, kMsgSize, out, kMsgSize) ==
                ara::crypto::CryptoErrc::kNoError);

    std::uint8_t decryptOut[kMsgSize];

    EXPECT_CALL(mWolfssl, wc_AesCbcDecrypt).WillOnce(Return(-1));

    ASSERT_TRUE(provider.CbcDecrypt(out, kMsgSize, decryptOut, kMsgSize) ==
                ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CbcSetKey)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CbcSetKey(42, CryptoTransform::kDecrypt) ==
                ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslStreamCipher, CbcSetKeyFails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CbcSetKey(0, CryptoTransform::kDecrypt) ==
                ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslStreamCipher, CbcSetIV)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CbcSetKey(42, CryptoTransform::kDecrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    ASSERT_TRUE(provider.CtrSetIV(kIv, kIvSize) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslStreamCipher, CbcSetIVFails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CbcSetKey(42, CryptoTransform::kDecrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_AesSetKey).WillOnce(Return(-1));

    ASSERT_TRUE(provider.CbcSetIV(kIv, kIvSize) == ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CbcSetIVKeyFails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CbcSetKey(42, CryptoTransform::kDecrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));
    ASSERT_TRUE(provider.CbcSetIV(kIv, kIvSize) == ara::crypto::CryptoErrc::kUnreservedResource);
}

TEST_F(DaemonWolfsslStreamCipher, CbcSetIVFromKeyFails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CbcSetKey(42, CryptoTransform::kDecrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));
    ASSERT_TRUE(provider.CbcSetIV(42) == ara::crypto::CryptoErrc::kUnreservedResource);
}
TEST_F(DaemonWolfsslStreamCipher, CbcSetIVFromKey)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CbcSetKey(42, CryptoTransform::kDecrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    ASSERT_TRUE(provider.CbcSetIV(42) == ara::crypto::CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslStreamCipher, IV)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    auto ivData = provider.IV();

    ASSERT_EQ(*ivData.begin(), 0);
}

TEST_F(DaemonWolfsslStreamCipher, IV_Fails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, mp_to_unsigned_bin).WillOnce(Return(-1));

    auto ivData = provider.IV();

    ASSERT_EQ(*ivData.begin(), 0);
}

TEST_F(DaemonWolfsslStreamCipher, Init_mp_read_unsigned_bin_Fails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, mp_read_unsigned_bin).WillOnce(Return(-1));

    ASSERT_TRUE(provider.CtrSetIV(kIv, sizeof(kIv)) == ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSeekUpdate_mp_copy_Fails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, mp_copy).WillOnce(Return(-1));

    ASSERT_TRUE(provider.CtrSeek(16, true) == ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSeekUpdate_mp_set_int_Fails)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    contentPropsFromKsp.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps).WillOnce(Return(contentPropsFromKsp));

    ASSERT_TRUE(provider.CtrSetKey(42, CryptoTransform::kEncrypt) ==
                ara::crypto::CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, mp_set_int).WillOnce(Return(-1));

    ASSERT_TRUE(provider.CtrSeek(16, true) == ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSeekUpdate_mp_add)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, mp_add).WillOnce(Return(-1));

    ASSERT_TRUE(provider.CtrSeek(16, false) == ara::crypto::CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslStreamCipher, CtrSeekUpdate_mp_sub)
{
    providers::wolfcrypt_provider::StreamCipherImpl provider{mKsp};

    EXPECT_CALL(mWolfssl, mp_sub).WillOnce(Return(-1));

    ASSERT_TRUE(provider.CtrSeek(-16, false) == ara::crypto::CryptoErrc::kRuntimeFault);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
