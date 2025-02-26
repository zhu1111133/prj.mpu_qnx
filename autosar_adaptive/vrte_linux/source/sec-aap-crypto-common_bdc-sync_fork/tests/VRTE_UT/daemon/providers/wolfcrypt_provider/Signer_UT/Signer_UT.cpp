#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "datastore/DataStore.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/SignerImpl.hpp"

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
const std::vector<CryptoAlgId> kAlgIds{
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
    CtxAlgId::EDDSA_ED25519,
    CtxAlgId::ECDSA_SECP256R1_SHA_256,
};

}

class DaemonWolfsslSigner : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;

    const std::uint8_t message[4] = {0x00, 0x01, 0x02, 0x03};
    const std::size_t msgSize = 4;
};

TEST_F(DaemonWolfsslSigner, SetKey)
{
    constexpr std::uint32_t keyId = 1;

    providers::wolfcrypt_provider::SignerImpl signer{mKsp, CtxAlgId::EDDSA_ED25519};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(signer.SetKey(keyId), CryptoErrc::kNoError);

    EXPECT_CALL(mKsp, IncrementRefCountCryptoObject)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kUnreservedResource)));
    ASSERT_NE(signer.SetKey(42), CryptoErrc::kNoError) << "SetKey Failed";
}

TEST_F(DaemonWolfsslSigner, KeyHasIncompatibleCryptoProvider)
{
    providers::wolfcrypt_provider::SignerImpl signer{mKsp, CtxAlgId::ECDSA_SECP256R1_SHA_256};

    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                CryptoErrc::kRuntimeFault)));

    ASSERT_NE(signer.SetKey(42), CryptoErrc::kNoError);

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::PROVIDER_NOT_DEFINED;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    ASSERT_EQ(signer.SetKey(42), CryptoErrc::kIncompatibleArguments);
}

TEST_F(DaemonWolfsslSigner, Sign_AllAlgIds)
{
    using namespace api::utils;

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    std::size_t outLen = 1024;
    std::uint8_t out[outLen];
    std::uint32_t keyId = 1;

    for (auto algId: kAlgIds)
    {
        providers::wolfcrypt_provider::SignerImpl signer{mKsp, algId};

        ASSERT_EQ(signer.SetKey(keyId), CryptoErrc::kNoError);

        auto result = signer.Sign(message, msgSize, out, outLen);
        ASSERT_EQ(result, CryptoErrc::kNoError);
    }
}

TEST_F(DaemonWolfsslSigner, SignPreHashed_AllAlgIds)
{
    using namespace api::utils;

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    std::uint32_t keyId = 1;

    const std::array<uint8_t, 1024> in{0};

    const auto hashFuncId = 42;
    datastore::GetInstance().HashFunc.Add(hashFuncId);

    std::uint32_t signatureId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version = 0;
    size_t signatureSize = 0;

    for (auto algId: kAlgIds)
    {
        providers::wolfcrypt_provider::SignerImpl signer{mKsp, algId};

        ASSERT_EQ(signer.SetKey(keyId), CryptoErrc::kNoError);

        ASSERT_EQ(signer.SignPreHashed(hashFuncId, signatureId, generator, version, signatureSize),
                  CryptoErrc::kNoError);

        ASSERT_EQ(signer.SignPreHashedWithValue(in.data(),
                                                in.size(),
                                                signatureId,
                                                generator,
                                                version,
                                                signatureSize),
                  CryptoErrc::kNoError);
    }
}

TEST_F(DaemonWolfsslSigner, RsaPssFails)
{
    using namespace api::utils;

    providers::wolfcrypt_provider::SignerImpl signer{mKsp, CtxAlgId::RSASSA_PSS_RSA_2048};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    const std::uint32_t keyId = 1;

    ASSERT_EQ(signer.SetKey(keyId), CryptoErrc::kNoError);

    const std::array<uint8_t, 1024> in{0};
    std::array<uint8_t, 1024> out{0};
    size_t outSize{out.size()};

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outSize), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_InitRng).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outSize), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_RsaPrivateKeyDecode).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outSize), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_RsaPrivateKeyDecode).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_Hash).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outSize), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_Hash).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_HashGetDigestSize).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outSize), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_HashGetDigestSize).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_RsaPSS_Sign).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outSize), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_RsaPSS_Sign).WillRepeatedly(Return(0));

    std::uint32_t signatureId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version = 0;
    size_t signatureSize = 0;

    EXPECT_CALL(mWolfssl, wc_RsaPSS_Sign).WillOnce(Return(-1));
    ASSERT_NE(signer.SignPreHashedWithValue(in.data(),
                                            in.size(),
                                            signatureId,
                                            generator,
                                            version,
                                            signatureSize),
              CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_RsaPSS_Sign).WillRepeatedly(Return(0));
}

TEST_F(DaemonWolfsslSigner, RsaPkcs1v15Fails)
{
    using namespace api::utils;

    providers::wolfcrypt_provider::SignerImpl signer{mKsp, CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    const std::uint32_t keyId = 1;

    ASSERT_EQ(signer.SetKey(keyId), CryptoErrc::kNoError);

    const std::array<uint8_t, 1024> in{0};
    std::array<uint8_t, 1024> out{0};
    size_t outSize{out.size()};

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outSize), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_InitRng).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outSize), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_RsaPrivateKeyDecode).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outSize), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_RsaPrivateKeyDecode).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_SignatureGenerate).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outSize), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_SignatureGenerate).WillRepeatedly(Return(0));

    std::uint32_t signatureId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version = 0;
    size_t signatureSize = 0;

    EXPECT_CALL(mWolfssl, wc_SignatureGenerateHash).WillOnce(Return(-1));
    ASSERT_NE(signer.SignPreHashedWithValue(in.data(),
                                            in.size(),
                                            signatureId,
                                            generator,
                                            version,
                                            signatureSize),
              CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_SignatureGenerateHash).WillRepeatedly(Return(0));
}

TEST_F(DaemonWolfsslSigner, ED25519With64ByteKey)
{
    using namespace api::utils;

    providers::wolfcrypt_provider::SignerImpl signer{mKsp, CtxAlgId::EDDSA_ED25519};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    std::uint32_t keyId = 1;

    ASSERT_EQ(signer.SetKey(keyId), CryptoErrc::kNoError);

    const std::array<uint8_t, 1024> in{0};
    std::uint32_t signatureId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version = 0;
    size_t signatureSize = 0;

    const std::array<uint8_t, 64> keyData{0};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(
            Return(ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
                keyData)));

    ASSERT_EQ(signer.SignPreHashedWithValue(in.data(),
                                            in.size(),
                                            signatureId,
                                            generator,
                                            version,
                                            signatureSize),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslSigner, ED25519Fails)
{
    using namespace api::utils;

    providers::wolfcrypt_provider::SignerImpl signer{mKsp, CtxAlgId::EDDSA_ED25519};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    const std::uint32_t keyId = 1;

    ASSERT_EQ(signer.SetKey(keyId), CryptoErrc::kNoError);

    const std::array<uint8_t, 1024> in{0};
    std::array<uint8_t, 1024> out{0};
    std::size_t outLen = out.size();

    EXPECT_CALL(mWolfssl, wc_ed25519_init).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outLen), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_ed25519_init).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_ed25519_import_private_key).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outLen), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_ed25519_import_private_key).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_ed25519_sign_msg).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outLen), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_ed25519_sign_msg).WillRepeatedly(Return(0));

    std::uint32_t signatureId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version = 0;
    size_t signatureSize = 0;

    EXPECT_CALL(mWolfssl, wc_ed25519ph_sign_hash).WillOnce(Return(-1));
    ASSERT_NE(signer.SignPreHashedWithValue(in.data(),
                                            in.size(),
                                            signatureId,
                                            generator,
                                            version,
                                            signatureSize),
              CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_ed25519ph_sign_hash).WillRepeatedly(Return(0));
}

TEST_F(DaemonWolfsslSigner, ECDSAP256Fails)
{
    using namespace api::utils;

    providers::wolfcrypt_provider::SignerImpl signer{mKsp, CtxAlgId::ECDSA_SECP256R1_SHA_256};

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillOnce(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    const std::uint32_t keyId = 1;

    ASSERT_EQ(signer.SetKey(keyId), CryptoErrc::kNoError);

    const std::array<uint8_t, 1024> in{0};
    std::array<uint8_t, 1024> out{0};
    std::size_t outLen = out.size();

    EXPECT_CALL(mWolfssl, wc_ecc_init).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outLen), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_ecc_init).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_ecc_import_private_key_ex).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outLen), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_ecc_import_private_key_ex).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_InitRng).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outLen), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_InitRng).WillRepeatedly(Return(0));

    EXPECT_CALL(mWolfssl, wc_ecc_sign_hash_ex).WillOnce(Return(-1));
    ASSERT_NE(signer.Sign(in.data(), in.size(), out.data(), outLen), CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_ecc_sign_hash_ex).WillRepeatedly(Return(64));

    std::uint32_t signatureId = 0;
    ara::crypto::Guid generator;
    std::uint64_t version = 0;
    size_t signatureSize = 0;

    EXPECT_CALL(mWolfssl, wc_ecc_sign_hash_ex).WillOnce(Return(-1));
    ASSERT_NE(signer.SignPreHashedWithValue(in.data(),
                                            in.size(),
                                            signatureId,
                                            generator,
                                            version,
                                            signatureSize),
              CryptoErrc::kNoError);
    EXPECT_CALL(mWolfssl, wc_ecc_sign_hash_ex).WillRepeatedly(Return(0));
}

TEST_F(DaemonWolfsslSigner, SignPreHashed_InvalidHashFuncId)
{
    providers::wolfcrypt_provider::SignerImpl signer{mKsp, CtxAlgId::RSASSA_PSS_RSA_2048};

    std::uint32_t keyId = 1;
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    std::size_t size = 0;

    const auto hashFuncId = 42;
    datastore::GetInstance().HashFunc.Remove(hashFuncId);

    ASSERT_NE(signer.SignPreHashed(hashFuncId, keyId, keyGeneratorGuid, keyVersionStamp, size),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslSigner, SignPreHashed_CreateSignatureFails)
{
    providers::wolfcrypt_provider::SignerImpl signer{mKsp, CtxAlgId::RSASSA_PSS_RSA_2048};

    std::uint32_t keyId = 1;
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    std::size_t size = 0;

    const auto hashFuncId = 42;
    datastore::GetInstance().HashFunc.Add(hashFuncId);

    EXPECT_CALL(mKsp, InsertCryptoObject)
        .WillOnce(Return(core::Result<ResourceId>::FromError(CryptoErrc::kUnreservedResource)));

    ASSERT_NE(signer.SignPreHashed(hashFuncId, keyId, keyGeneratorGuid, keyVersionStamp, size),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslSigner, SignPreHashed_InvalidAlgId)
{
    providers::wolfcrypt_provider::SignerImpl signer{mKsp, CtxAlgId::SHA_1};

    std::uint32_t keyId = 1;
    ara::crypto::Guid keyGeneratorGuid;
    std::uint64_t keyVersionStamp;
    std::size_t size = 0;

    const auto hashFuncId = 42;
    datastore::GetInstance().HashFunc.Add(hashFuncId);

    ASSERT_NE(signer.SignPreHashed(hashFuncId, keyId, keyGeneratorGuid, keyVersionStamp, size),
              CryptoErrc::kNoError);
}

TEST_F(DaemonWolfsslSigner, Sign_InvalidKeyId)
{
    using namespace api::utils;

    IKeyStorageProvider::CryptoMaterialContentPropertiesType cp;
    cp.mProvider = ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(mKsp, GetCryptoObjectContentProps)
        .WillRepeatedly(Return(
            core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue(cp)));

    std::size_t outLen = 1024;
    std::uint8_t out[outLen];
    std::uint32_t keyId = 1;

    for (auto algId: kAlgIds)
    {
        providers::wolfcrypt_provider::SignerImpl signer{mKsp, algId};

        ASSERT_EQ(signer.SetKey(keyId), CryptoErrc::kNoError);

        EXPECT_CALL(mKsp, GetCryptoObjectData)
            .WillOnce(Return(
                ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                    ara::crypto::CryptoErrc::kUnreservedResource)));

        auto result = signer.Sign(message, msgSize, out, outLen);
        ASSERT_NE(result, CryptoErrc::kNoError);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
