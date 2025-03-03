#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "AlgId.hpp"

#include "BytesUtil.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "datastore/DataStore.hpp"
#include "providers/wolfcrypt_provider/VerifierImpl.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace api::utils;
using namespace ::testing;
using namespace svc::crypto;

namespace
{
const std::array<uint8_t, 16> kMessage{};
const std::array<std::uint8_t, 256> kSignature{};

} // namespace

class DaemonWolfsslVerifier : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
};

TEST_F(DaemonWolfsslVerifier, SetKey)
{
    std::uint32_t keyId = 1;

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp, CtxAlgId::ECDSA_SECP256R1_SHA_256};
    ASSERT_EQ(verifier.SetKey(keyId), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslVerifier, InvalidIdSetKey)
{
    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp, CtxAlgId::ECDSA_SECP256R1_SHA_256};

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_NE(verifier.SetKey(42), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslVerifier, KeyHasIncompatibleCryptoProvider)
{
    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp, CtxAlgId::ECDSA_SECP256R1_SHA_256};

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                CryptoErrc::kRuntimeFault)));

    ASSERT_NE(verifier.SetKey(42), CryptoErrc::kNoError);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.ContainerProps.TargetProvider = ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(verifier.SetKey(42), CryptoErrc::kIncompatibleArguments);
}

TEST_F(DaemonWolfsslVerifier, VerifyInvalidAlgId)
{
    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp, CtxAlgId::kCtxAlgIdStart};

    bool result;

    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslVerifier, VerifyRsaOk)
{
    const std::vector<CryptoAlgId> algIds{
        CtxAlgId::RSASSA_PSS_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072,
        CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048,
        CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048,
    };

    EXPECT_CALL(mWolfssl, wc_RsaPSS_VerifyCheckInline).WillRepeatedly(Return(1));

    bool result;

    for (auto algId: algIds)
    {
        providers::wolfcrypt_provider::VerifierImpl verifier{mKsp, algId};

        ASSERT_EQ(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

        ASSERT_TRUE(result);
    }
}

TEST_F(DaemonWolfsslVerifier, PSSVerifyFailed)
{
    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp, CtxAlgId::RSASSA_PSS_RSA_2048};

    bool result;

    // GetCryptoObjectData failed
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue()));

    // wc_InitRsaKey failed
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);
    ASSERT_FALSE(result);

    // wc_RsaPublicKeyDecode failed
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    // wc_Hash failed
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_Hash).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    // wc_HashGetDigestSize failed
    EXPECT_CALL(mWolfssl, wc_Hash).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_HashGetDigestSize).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    // wc_RsaPSS_VerifyCheckInline failed
    EXPECT_CALL(mWolfssl, wc_HashGetDigestSize).WillOnce(Return(0));
    EXPECT_CALL(mWolfssl, wc_RsaPSS_VerifyCheckInline).WillRepeatedly(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    // wc_RsaPSS_VerifyCheckInline failed for prehashed
    EXPECT_CALL(mWolfssl, wc_RsaPSS_VerifyCheckInline).WillRepeatedly(Return(-1));
    ASSERT_NE(verifier.VerifyPrehashed(CtxAlgId::SHA_256, kMessage, 42, {}, result),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslVerifier, PKCS1VerifyOk)
{
    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp,
                                                         CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048};

    bool result;
    ASSERT_EQ(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    ASSERT_TRUE(result);
}

TEST_F(DaemonWolfsslVerifier, PKCS1VerifyFailed)
{
    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp,
                                                         CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048};

    bool result;

    // GetCryptoObjectData failed
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue()));

    // wc_InitRsaKey failed
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    // wc_RsaPublicKeyDecode failed
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    // wc_SignatureVerify failed
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_SignatureVerify).WillOnce(Return(-1));
    verifier.Verify(kMessage, kSignature, {}, result);
    ASSERT_FALSE(result);

    // wc_SignatureVerifyHash failed for prehashed
    EXPECT_CALL(mWolfssl, wc_SignatureVerifyHash).WillOnce(Return(-1));
    verifier.VerifyPrehashed(CtxAlgId::SHA_256, kMessage, 42, {}, result);
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslVerifier, Ed25199VerifyOk)
{
    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp, CtxAlgId::EDDSA_ED25519};

    bool result;

    EXPECT_CALL(mWolfssl, wc_ed25519_verify_msg).WillOnce(DoAll(SetArgPointee<4>(1), Return(0)));

    ASSERT_EQ(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    ASSERT_TRUE(result);
}

TEST_F(DaemonWolfsslVerifier, Ed25199VerifyFailed)
{
    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp, CtxAlgId::EDDSA_ED25519};

    // GetCryptoObjectData failed
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));
    bool result;
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue()));

    // wc_ed25519_init failed
    EXPECT_CALL(mWolfssl, wc_ed25519_init).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    // wc_ed25519_import_public failed
    EXPECT_CALL(mWolfssl, wc_ed25519_init).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_ed25519_import_public).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    // wc_ed25519_verify_msg failed
    EXPECT_CALL(mWolfssl, wc_ed25519_import_public).WillRepeatedly(Return(0));
    EXPECT_CALL(mWolfssl, wc_ed25519_verify_msg).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    // wc_ed25519ph_verify_hash failed
    EXPECT_CALL(mWolfssl, wc_ed25519ph_verify_hash).WillOnce(Return(-1));
    ASSERT_NE(verifier.VerifyPrehashed(CtxAlgId::SHA_256, kMessage, 42, {}, result),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslVerifier, ECDSAVerifyOk)
{
    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp, CtxAlgId::ECDSA_SECP256R1_SHA_256};

    const std::array<uint8_t, 64> key{};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(
            core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(key)));

    bool result = false;
    ASSERT_EQ(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslVerifier, ECDSAVerifyFailed)
{
    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp, CtxAlgId::ECDSA_SECP256R1_SHA_256};

    bool result{false};

    const std::array<uint8_t, 1> smallSignature{0};
    ASSERT_NE(verifier.Verify(kMessage, smallSignature, {}, result), CryptoErrc::kNoError);

    // GetCryptoObjectData failed
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    std::vector<std::uint8_t> value;
    value.resize(64);

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(
            core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(value)));

    // wc_ecc_init failed
    EXPECT_CALL(mWolfssl, wc_ecc_init).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    EXPECT_CALL(mWolfssl, wc_ecc_init).WillRepeatedly(Return(0));

    // wc_ecc_import_raw failed
    EXPECT_CALL(mWolfssl, wc_ecc_import_unsigned).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_ecc_import_unsigned).WillRepeatedly(Return(0));

    // mp_read_unsigned_bin failed
    EXPECT_CALL(mWolfssl, mp_read_unsigned_bin).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, mp_read_unsigned_bin).WillRepeatedly(Return(0));

    // wc_Hash failed
    EXPECT_CALL(mWolfssl, wc_Hash).WillOnce(Return(-1));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_Hash).WillRepeatedly(Return(0));

    // wc_ecc_verify_hash_ex failed
    EXPECT_CALL(mWolfssl, wc_ecc_verify_hash_ex).WillOnce(Return(SIG_TYPE_E));
    ASSERT_NE(verifier.Verify(kMessage, kSignature, {}, result), CryptoErrc::kNoError);

    // wc_SignatureVerifyHash failed
    EXPECT_CALL(mWolfssl, wc_ecc_verify_hash_ex).WillOnce(Return(SIG_TYPE_E));
    ASSERT_NE(verifier.VerifyPrehashed(CtxAlgId::SHA_256, kMessage, 42, {}, result),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslVerifier, VerifyPreHashedOk)
{
    providers::wolfcrypt_provider::VerifierImpl verifier{mKsp, CtxAlgId::ECDSA_SECP256R1_SHA_256};

    const uint32_t signatureId = 42;

    const std::array<std::uint8_t, 64> key{};
    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(Return(
            core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(key)));

    bool result = false;

    ASSERT_EQ(verifier.VerifyPrehashed(CtxAlgId::SHA_256, kMessage, signatureId, {}, result),
              CryptoErrc::kNoError);

    const uint64_t hashFuncId = 23;
    datastore::GetInstance().HashFunc.Add(hashFuncId);

    ASSERT_EQ(verifier.VerifyPrehashed(hashFuncId, signatureId, {}, result), CryptoErrc::kNoError);

    ASSERT_EQ(verifier.VerifyPrehashed(hashFuncId, kSignature, {}, result), CryptoErrc::kNoError);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
