#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ksp/IKeyStorageProvider.hpp"
#include "ksp/IRuntimeKeyContainer.hpp"
#include "providers/wolfcrypt_provider/EncryptorPublicImpl.hpp"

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

class DaemonWolfsslEncryptorPublic : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
};

TEST_F(DaemonWolfsslEncryptorPublic, SetKey)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    auto ret = encryptor.SetKey(0);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, SetKeyFailed)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    auto ret = encryptor.SetKey(0);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlock_wc_InitRng_Fail)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};
    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(-1));
    auto ret = encryptor.ProcessBlock(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlock_GetKey_Fail)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));
    auto ret = encryptor.ProcessBlock(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlock_GetCryptoObjectData_Fail)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(
            core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromError(CryptoErrc::kRuntimeFault)));

    auto ret = encryptor.ProcessBlock(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlock_wc_RsaPublicKeyDecode_Fail)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillOnce(Return(-1));

    auto ret = encryptor.ProcessBlock(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlock_No_Error)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_RsaPublicEncrypt).WillOnce(Return(0));

    auto ret = encryptor.ProcessBlock(in, out, outSize);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlockFailedKeyResult)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(ara::core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource)));

    auto ret = encryptor.ProcessBlock(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlockFailedKeyDecode)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillOnce(Return(-1));

    auto ret = encryptor.ProcessBlock(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlockFailedKeyDecodeWolfssl)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    ON_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillByDefault(Return(-1));

    Expectation positiveRsaPublicKeyDecode =
        EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).Times(1).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).After(positiveRsaPublicKeyDecode);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));

    auto ret = encryptor.ProcessBlock(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlockFailedKeyEncrypt)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));
    EXPECT_CALL(mWolfssl, wc_RsaPublicEncrypt).WillOnce(Return(-1));

    auto ret = encryptor.ProcessBlock(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlockWithoutPadding_wc_RsaFunction_Fail)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, mp_init).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, mp_read_unsigned_bin).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, mp_cmp).WillOnce(Return(-1));
    EXPECT_CALL(mWolfssl, wc_RsaFunction).WillOnce(Return(-1));

    auto ret = encryptor.ProcessBlockWithoutPadding(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlockWithoutPadding_No_Error)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, mp_init).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, mp_read_unsigned_bin).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, mp_cmp).WillOnce(Return(-1));
    EXPECT_CALL(mWolfssl, wc_RsaFunction).WillOnce(Return(0));

    auto ret = encryptor.ProcessBlockWithoutPadding(in, out, outSize);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, validateInputSizeErrorMpInit)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, mp_init).WillOnce(Return(-1));

    auto ret = encryptor.ProcessBlockWithoutPadding(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ValidateInputSizeReadUnsignedBinError)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, mp_init).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, mp_read_unsigned_bin).WillOnce(Return(-1));

    auto ret = encryptor.ProcessBlockWithoutPadding(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, validateInputSizeFailedCompare)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, mp_init).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, mp_read_unsigned_bin).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, mp_cmp).WillOnce(Return(1));

    auto ret = encryptor.ProcessBlockWithoutPadding(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, GetKey_wc_InitRsaKey_Fail)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);
    RsaKey key;

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));
    auto ret = encryptor.GetKey(&key);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, GetKey_GetCryptoObjectData_Fail)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);
    RsaKey key;

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(
            core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromError(CryptoErrc::kRuntimeFault)));
    auto ret = encryptor.GetKey(&key);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, GetKey_wc_RsaPublicKeyDecode_Fail)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);
    RsaKey key;

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillOnce(Return(-1));

    auto ret = encryptor.GetKey(&key);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, GetKey_No_Error)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);
    RsaKey key;

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(0));
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>(ksp::IKeyStorageProvider::CryptoMaterialDataType())));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillOnce(Return(0));

    auto ret = encryptor.GetKey(&key);
    ASSERT_EQ(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlockFailedRetrievingKey)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    ON_CALL(mKsp, GetCryptoObjectData)
        .WillByDefault(Return(
            core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromError(CryptoErrc::kRuntimeFault)));

    Expectation defaultData =
        EXPECT_CALL(mKsp, GetCryptoObjectData)
            .WillOnce(Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromValue()));
    EXPECT_CALL(mKsp, GetCryptoObjectData).After(defaultData);

    auto ret = encryptor.ProcessBlock(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, ProcessBlockFailedRetrievingKeyDefaultValue)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    std::array<uint8_t, 256> in{};

    std::uint8_t* out = nullptr;
    std::size_t outSize = 0;

    ON_CALL(mKsp, GetCryptoObjectData)
        .WillByDefault(Return(
            core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromError(CryptoErrc::kRuntimeFault)));

    Expectation defaultData =
        EXPECT_CALL(mKsp, GetCryptoObjectData)
            .WillOnce(Return(core::Result<const ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromValue()));
    EXPECT_CALL(mKsp, GetCryptoObjectData).After(defaultData);

    auto ret = encryptor.ProcessBlock(in, out, outSize);
    ASSERT_NE(ret, CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslEncryptorPublic, SetKeyKeyHasIncompatibleCryptoProvider)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    const auto err = encryptor.SetKey(42);
    ASSERT_EQ(err, CryptoErrc::kIncompatibleObject) << MakeErrorCode(err, 0).Message();
}

TEST_F(DaemonWolfsslEncryptorPublic, SetKeyFailedGetContentPropsFailed)
{
    providers::wolfcrypt_provider::EncryptorPublicImpl encryptor(mKsp);

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                CryptoErrc::kUnreservedResource)));

    auto ret = encryptor.SetKey(0);
    ASSERT_EQ(ret, CryptoErrc::kUnreservedResource);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
