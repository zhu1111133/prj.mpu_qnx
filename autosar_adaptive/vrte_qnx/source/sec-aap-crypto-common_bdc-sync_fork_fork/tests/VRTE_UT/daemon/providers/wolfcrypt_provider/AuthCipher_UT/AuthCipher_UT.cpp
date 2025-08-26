#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "AlgId.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "providers/wolfcrypt_provider/AuthCipherImpl.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"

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

namespace
{
const std::uint8_t kIv[12] =
    {0xb3, 0xd8, 0xcc, 0x01, 0x7c, 0xbb, 0x89, 0xb3, 0x9e, 0x0f, 0x67, 0xe2};

std::vector<std::uint8_t> kIvEmpty;

std::vector<std::uint8_t> tag{
    0xb3,
    0xc4,
    0x1f,
    0x11,
    0x3a,
    0x31,
};

const std::uint8_t kAuthenData[16] = {
    0x24,
    0x82,
    0x56,
    0x02,
    0xbd,
    0x12,
    0xa9,
    0x84,
    0xe0,
    0x09,
    0x2d,
    0x3e,
    0x44,
    0x8e,
    0xda,
    0x5f,
};

const std::uint8_t kPlainText[16] = {
    0xc3,
    0xb3,
    0xc4,
    0x1f,
    0x11,
    0x3a,
    0x31,
    0xb7,
    0x3d,
    0x9a,
    0x5c,
    0xd4,
    0x32,
    0x10,
    0x30,
    0x69,
};
const std::uint8_t kCipher[16] = {
    0x93,
    0xfe,
    0x7d,
    0x9e,
    0x9b,
    0xfd,
    0x10,
    0x34,
    0x8a,
    0x56,
    0x06,
    0xe5,
    0xca,
    0xfa,
    0x73,
    0x54,
};

size_t cipherSz = 16;
size_t authenDataSz = 16;
size_t ivSz = 12;
size_t plainTextSz = 16;

} // namespace

class DaemonWolfsslAuthCipher : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
    ara::crypto::CryptoAlgId mAlgId;
};

TEST_F(DaemonWolfsslAuthCipher, SetKey)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, SetKeyFailed)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.SetKey(0, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, SetKeyInvalidKsp)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, SetKeyFailedWolfssl)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};

    EXPECT_CALL(mWolfssl, wc_AesGcmSetKey).WillOnce(Return(-1));

    ASSERT_NE(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, StartKeyIdFailed)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};

    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));
    ASSERT_NE(provider.Start(42), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, StartKeyId)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};

    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);

    ASSERT_EQ(provider.Start(42), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, Start)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start({kIv, ivSz}), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, UpdateKeyId)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData(43), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, UpdateKeyIdFailed)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.UpdateAssociatedData(43), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, Update)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, GetDigest)
{
    std::uint8_t digest[16];
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    auto res = provider.GetDigest(digest, authenDataSz);
    ASSERT_EQ(res, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, GetDigestMemCopyFails)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    size_t outSize = 0;
    auto res = provider.GetDigest(nullptr, outSize);
    ASSERT_NE(res, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, StartWithEmptyIv)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    auto res = provider.Start(ReadOnlyMemRegion{});
    ASSERT_NE(res, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, CompareTag)
{
    std::uint8_t digest[16]{0};
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};

    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);

    bool result = false;
    const size_t offset = 0;
    ASSERT_EQ(provider.CompareTag({digest, authenDataSz}, offset, result), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, CompareTag_OffsetBiggerThanDataSize)
{
    std::uint8_t digest[16]{0};
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};

    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);

    bool result = false;
    const size_t offset = 20;
    ASSERT_EQ(provider.CompareTag({digest, authenDataSz}, offset, result),
              CryptoErrc::kAboveBoundary);
}

TEST_F(DaemonWolfsslAuthCipher, Encrypt)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start({kIv, ivSz}), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ASSERT_EQ(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, EncryptWolfsslFailed)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start({kIv, ivSz}), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;

    EXPECT_CALL(mWolfssl, wc_AesGcmEncrypt).WillOnce(Return(-1));
    ASSERT_NE(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, EncryptIVFailed)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start(42), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_NE(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, EncryptIVFailedWolfssl)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start(42), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;

    EXPECT_CALL(mWolfssl, wc_AesGcmEncrypt).WillOnce(Return(-1));

    ASSERT_NE(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, EncryptWithSecretSeedIV)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start(42), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ASSERT_EQ(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);
}


TEST_F(DaemonWolfsslAuthCipher, SingleShotEncrypt_emptyIV)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ReadOnlyMemRegion dataMem(kAuthenData, sizeof(kAuthenData));
    ReadOnlyMemRegion ivMem(kIvEmpty.data(), kIvEmpty.size());
    ASSERT_EQ(provider.SingleShotEncrypt(dataMem, ivMem, {outData.data(), outSize}, {}),
              CryptoErrc::kInvalidInputSize);
}

TEST_F(DaemonWolfsslAuthCipher, SingleShotEncrypt_FailUpdateData)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    std::vector<std::uint8_t> authData{};
    ReadOnlyMemRegion dataMem(authData.data(), authData.size());
    ASSERT_EQ(provider.SingleShotEncrypt(dataMem, {kIv, ivSz}, {outData.data(), outSize}, tag),
              CryptoErrc::kInsufficientCapacity);
}

TEST_F(DaemonWolfsslAuthCipher, SingleShotEncrypt_EncryptFails)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ReadOnlyMemRegion dataMem(kAuthenData, sizeof(kAuthenData));
    EXPECT_CALL(mWolfssl, wc_AesGcmEncrypt).WillOnce(Return(-1));
    ASSERT_EQ(provider.SingleShotEncrypt(dataMem, {kIv, ivSz}, {outData.data(), outSize}, {}),
              CryptoErrc::kRuntimeFault);
}

TEST_F(DaemonWolfsslAuthCipher, SingleShotEncrypt_TagHasValueFails)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ReadOnlyMemRegion dataMem(kAuthenData, sizeof(kAuthenData));
    ASSERT_NE(provider.SingleShotEncrypt(dataMem, {kIv, ivSz}, {outData.data(), outSize}, tag),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, SingleShotEncrypt_TagHasValue_GetDigest)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    std::vector<std::uint8_t> tag(16);
    ReadOnlyMemRegion dataMem(kAuthenData, sizeof(kAuthenData));
    ReadWriteMemRegion tagMem(tag.data(), tag.size());
    ASSERT_EQ(provider.SingleShotEncrypt(dataMem, {kIv, ivSz}, {outData.data(), outSize}, tagMem),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, Decrypt)
{
    ReadOnlyMemRegion cipherMem(kCipher, sizeof(kCipher));
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start({kIv, ivSz}), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ASSERT_EQ(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);
    ASSERT_EQ(
        provider.Decrypt({kCipher, cipherSz}, {outData.data(), outSize}, {outData.data(), outSize}),
        CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, DecryptFailed)
{
    ReadOnlyMemRegion cipherMem(kCipher, sizeof(kCipher));
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start({kIv, ivSz}), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ASSERT_EQ(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_AesGcmDecrypt).WillOnce(Return(-1));
    ASSERT_NE(
        provider.Decrypt({kCipher, cipherSz}, {outData.data(), outSize}, {outData.data(), outSize}),
        CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, DecryptFailed_kAuthTagNotValid)
{
    ReadOnlyMemRegion cipherMem(kCipher, sizeof(kCipher));
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start({kIv, ivSz}), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ASSERT_EQ(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_AesGcmDecrypt).WillOnce(Return(AES_GCM_AUTH_E));

    const auto err =
        provider.Decrypt({kCipher, cipherSz}, {outData.data(), outSize}, {outData.data(), outSize});

    ASSERT_EQ(err, CryptoErrc::kAuthTagNotValid) << MakeErrorCode(err, 0).Message();
}

TEST_F(DaemonWolfsslAuthCipher, DecryptWithSecretSeedIV)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start(42), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ASSERT_EQ(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);
    ASSERT_EQ(
        provider.Decrypt({kCipher, cipherSz}, {outData.data(), outSize}, {outData.data(), outSize}),
        CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, DecryptSecretSeedFailed_kAuthTagNotValid)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start(42), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ASSERT_EQ(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_AesGcmDecrypt).WillOnce(Return(AES_GCM_AUTH_E));
    ASSERT_EQ(
        provider.Decrypt({kCipher, cipherSz}, {outData.data(), outSize}, {outData.data(), outSize}),
        CryptoErrc::kAuthTagNotValid);
}

TEST_F(DaemonWolfsslAuthCipher, DecryptWithSecretSeedIVFailed)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start(42), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ASSERT_EQ(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));
    ASSERT_NE(
        provider.Decrypt({kCipher, cipherSz}, {outData.data(), outSize}, {outData.data(), outSize}),
        CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, DecryptWithSecretSeedIVFailedWolfssl)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kEncrypt), CryptoErrc::kNoError);
    ASSERT_EQ(provider.Start(42), CryptoErrc::kNoError);
    ASSERT_EQ(provider.UpdateAssociatedData({kAuthenData, authenDataSz}), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ASSERT_EQ(provider.Encrypt({kPlainText, plainTextSz}, {outData.data(), outSize}),
              CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_AesGcmDecrypt).WillOnce(Return(-1));
    ASSERT_NE(
        provider.Decrypt({kCipher, cipherSz}, {outData.data(), outSize}, {outData.data(), outSize}),
        CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, SingleShotDecrypt)
{
    ReadOnlyMemRegion cipherMem(kCipher, sizeof(kCipher));
    ReadOnlyMemRegion tagMem(tag.data(), tag.size());
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kDecrypt), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ReadOnlyMemRegion dataMem(kAuthenData, sizeof(kAuthenData));
    ASSERT_EQ(provider.SingleShotDecrypt(dataMem, {kIv, ivSz}, {outData.data(), outSize}, tagMem),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, SingleShotDecrypt_ivEmpty)
{
    ReadOnlyMemRegion tagMem(tag.data(), tag.size());
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kDecrypt), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ReadOnlyMemRegion dataMem(kAuthenData, sizeof(kAuthenData));
    ReadOnlyMemRegion ivMem(kIvEmpty.data(), kIvEmpty.size());
    ASSERT_EQ(provider.SingleShotDecrypt(dataMem, ivMem, {outData.data(), outSize}, tagMem),
              CryptoErrc::kInvalidInputSize);
}

TEST_F(DaemonWolfsslAuthCipher, SingleShoDecrypt_FailUpdateData)
{
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kDecrypt), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;

    ASSERT_EQ(provider.SingleShotDecrypt({}, {kIv, ivSz}, {outData.data(), outSize}, tag),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslAuthCipher, SingleShotDecrypt_DecryptFails)
{
    ReadOnlyMemRegion cipherMem(kCipher, sizeof(kCipher));
    ReadOnlyMemRegion tagMem(tag.data(), tag.size());
    providers::wolfcrypt_provider::AuthCipherImpl provider{mKsp, mAlgId};
    ASSERT_EQ(provider.SetKey(42, CryptoTransform::kDecrypt), CryptoErrc::kNoError);
    std::vector<std::uint8_t> outData(16);
    const size_t outSize = 16;
    ReadOnlyMemRegion dataMem(kAuthenData, sizeof(kAuthenData));
    EXPECT_CALL(mWolfssl, wc_AesGcmDecrypt).WillOnce(Return(-1));
    ASSERT_EQ(provider.SingleShotDecrypt(dataMem, {kIv, ivSz}, {outData.data(), outSize}, tagMem),
              CryptoErrc::kRuntimeFault);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
