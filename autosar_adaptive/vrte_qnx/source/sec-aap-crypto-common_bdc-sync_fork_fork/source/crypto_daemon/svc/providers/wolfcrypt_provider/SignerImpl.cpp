/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "SignerImpl.hpp"
#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "datastore/DataStore.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/util/Conversions.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BytesUtil.hpp"
#include "util/CryptoLog.hpp"
#include "util/ksp/Helpers.hpp"
#include "wolfssl/wolfcrypt/signature.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

namespace
{

// clang-format off
// RULECHECKER_comment(3, 1, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc
Hash1(wc_HashType hashType, ara::crypto::ReadOnlyMemRegion in, uint8_t* out, size_t& outSize)
{
    const auto rc =
        wc_Hash(hashType,
                in.data(),
                // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
                static_cast<word32>(in.size()),
                out,
                // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
                static_cast<word32>(outSize));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_Hash", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    auto digestSz = wc_HashGetDigestSize(hashType);
    if (digestSz < 0)
    {
        LOG_WC_ERROR("wc_HashGetDigestSize", digestSz);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    LOG_DEBUG << "digestSz:" << digestSz;

    outSize = static_cast<size_t>(digestSz);

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace

SignerImpl::SignerImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    Signer(),
    mKsp{ksp},
    mAlgId{algId}
{
}

SignerImpl::~SignerImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc SignerImpl::SetKey(std::uint32_t keyId)
{
    const auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
    if (!contentProps)
    {
        LOG_ERROR << "failed to get content props:" << keyId << contentProps.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->ContainerProps.TargetProvider !=
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER)
    {
        LOG_ERROR << "key has incompatible crypto provider"
                  << contentProps->ContainerProps.TargetProvider;
        return ara::crypto::CryptoErrc::kIncompatibleArguments;
    }

    const auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, keyId);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << keyId << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    mKeyId = keyId;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
SignerImpl::Sign(const ara::crypto::ReadOnlyMemRegion in, std::uint8_t* out, size_t& outSize)
{
    return sign(false, in, out, outSize);
}

ara::crypto::CryptoErrc
SignerImpl::SignPreHashed(const std::uint64_t hashFuncId,
                          ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid,
                          size_t& signatureSize)
{
    const auto dataWrapper = datastore::GetInstance().HashFunc.Get(hashFuncId);
    if (dataWrapper == nullptr)
    {
        LOG_ERROR << "null data wrapper";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const auto data = dataWrapper->Get();

    return SignPreHashedWithValue(data.Digest, signatureCoid, signatureSize);
}

ara::crypto::CryptoErrc
SignerImpl::SignPreHashedWithValue(const ara::crypto::ReadOnlyMemRegion in,
                                   ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid,
                                   size_t& signatureSize)
{
    static_cast<void>(signatureSize); // static_cast added to avoid SCA warnings (unused_parameter)

    size_t outSize{ara::crypto::SignatureSizeFromAlgId(mAlgId)};
    std::vector<uint8_t> out{};
    out.resize(outSize);

    auto err = sign(true, in, out.data(), outSize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }

    err = createSignature(out, signatureCoid);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
SignerImpl::createSignature(const ara::crypto::ReadOnlyMemRegion value,
                            ara::crypto::cryp::CryptoObject::COIdentifier& signatureCoid)
{
    signatureCoid.mCOType = ara::crypto::CryptoObjectType::kSignature;

    signatureCoid.mCouid = Globals::Get().NextCOUID();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = signatureCoid.mCouid;
    contentProps.mAlgId = mAlgId;
    contentProps.mObjectSize = value.size();
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSignature;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    const auto id = mKsp.InsertCryptoObject(contentProps, value.data(), value.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    signatureCoid.mHandleId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(3, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// RULECHECKER_comment(2, 7, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc SignerImpl::sign(const bool isPrehashed,
                                         const ara::crypto::ReadOnlyMemRegion in,
                                         std::uint8_t* out,
                                         size_t& outSize) const
{
    ara::crypto::CryptoErrc signRes{};
    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::RSASSA_PSS_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_1_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_224_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_256_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_384_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_512_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_256_RSA_3072:
    case ara::crypto::CtxAlgId::RSASSA_PSS_SHA_256_RSA_4096:
        signRes = signRsaPss(isPrehashed, in, out, outSize);
        break;
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
        signRes = signRsaPkcs1v15(isPrehashed, in, out, outSize);
        break;
    case ara::crypto::CtxAlgId::EDDSA_ED25519:
        signRes = signEd25519(isPrehashed, in, out, outSize);
        break;
    case ara::crypto::CtxAlgId::ECDSA_SECP256R1_SHA_256:
        signRes = signEcdsaP256(isPrehashed, in, out, outSize);
        break;
    default:
        LOG_ERROR << "unknown algId" << mAlgId;
        signRes = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }
    return signRes;
}

// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc SignerImpl::signRsaPss(const bool isPrehashed,
                                               const ara::crypto::ReadOnlyMemRegion in,
                                               std::uint8_t* out,
                                               size_t& outSize) const
{
    const auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        LOG_ERROR << "failed to get key:" << keyData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    WC_RNG rng;
    auto rc = wc_InitRng(&rng);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] No heap allocation - PWI 51870
    std::unique_ptr<WC_RNG, int (*)(WC_RNG*)> rngCleaner{&rng, &wc_FreeRng};

    RsaKey priv;
    rc = wc_InitRsaKey(&priv, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&priv, &wc_FreeRsaKey};

    word32 idx{0U};
    // coverity[autosar_cpp14_a4_7_1_violation] key size cannot be > word32 max
    // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
    rc = wc_RsaPrivateKeyDecode(keyData->data(), &idx, &priv, static_cast<word32>(keyData->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPrivateKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const wc_HashType hashType{util::GetHashType(mAlgId)};
    LOG_DEBUG << "hashType:" << static_cast<int>(hashType);

    const int mgf{util::GetMaskGeneration(mAlgId)};
    LOG_DEBUG << "mgf:" << mgf;

    if (isPrehashed)
    {
        rc = wc_RsaPSS_Sign(
            in.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(in.size()),
            out,
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(outSize),
            hashType,
            mgf,
            &priv,
            &rng);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_RsaPSS_Sign", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
        outSize = static_cast<size_t>(rc);
    }
    else
    {
        std::array<std::uint8_t, WC_MAX_DIGEST_SIZE> digest{};

        size_t digestSz{digest.size()};

        const auto err = Hash1(hashType, in, digest.data(), digestSz);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return err;
        }

        // Todo -SILVI : change mgf to be dynamic depending on used hashing algorithm
        rc = wc_RsaPSS_Sign(
            digest.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(digestSz),
            out,
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(outSize),
            hashType,
            mgf,
            &priv,
            &rng);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_RsaPSS_Sign", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
        outSize = static_cast<size_t>(rc);
    }

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc SignerImpl::signRsaPkcs1v15(const bool isPrehashed,
                                                    const ara::crypto::ReadOnlyMemRegion in,
                                                    std::uint8_t* out,
                                                    size_t& outSize) const
{
    const auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        LOG_ERROR << "failed to get key:" << keyData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    WC_RNG rng;
    auto rc = wc_InitRng(&rng);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> heap allocation - PWI 51870
    std::unique_ptr<WC_RNG, int (*)(WC_RNG*)> rngCleaner{&rng, &wc_FreeRng};

    RsaKey priv;
    rc = wc_InitRsaKey(&priv, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&priv, &wc_FreeRsaKey};

    word32 idx{0U};
    // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
    rc = wc_RsaPrivateKeyDecode(keyData->data(), &idx, &priv, static_cast<word32>(keyData->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPrivateKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    outSize = static_cast<size_t>(wc_RsaEncryptSize(&priv));
    LOG_DEBUG << "wc_RsaEncryptSize(aKeySize) =" << outSize;

    const auto hashType = util::GetHashType(mAlgId);
    LOG_DEBUG << "hashType:" << static_cast<int>(hashType);

    word32 signatureLength{static_cast<word32>(outSize)};
    LOG_DEBUG << "signatureLength:" << signatureLength;

    if (isPrehashed)
    {
        std::array<uint8_t, MAX_DIGEST_SIZE> encodedHash{};

        const auto encodedHashLen = wc_EncodeSignature(
            encodedHash.data(),
            in.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(in.size()),
            wc_HashGetOID(hashType));

        rc = wc_SignatureGenerateHash(
            hashType,
            WC_SIGNATURE_TYPE_RSA_W_ENC,
            encodedHash.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(encodedHashLen),
            out,
            &signatureLength,
            &priv,
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(sizeof(priv)),
            &rng);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_SignatureGenerateHash", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        rc = wc_SignatureGenerate(
            hashType,
            WC_SIGNATURE_TYPE_RSA_W_ENC,
            in.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(in.size()),
            out,
            &signatureLength,
            &priv,
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(sizeof(priv)),
            &rng);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_SignatureGenerate", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    outSize = signatureLength;

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc SignerImpl::signEd25519(const bool isPrehashed,
                                                const ara::crypto::ReadOnlyMemRegion in,
                                                std::uint8_t* out,
                                                size_t& outSize) const
{
    auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        LOG_ERROR << "failed to get key:" << keyData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    int rc{0};

    ed25519_key key;
    rc = wc_ed25519_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<ed25519_key, void (*)(ed25519_key*)> keyCleaner{&key, &wc_ed25519_free};

    if (keyData->size() != ED25519_PRV_KEY_SIZE)
    {
        LOG_ERROR << "unexpected key size" << keyData->size() << "need both private and public key";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // public key will be extracted by wolfssl
    rc = wc_ed25519_import_private_key(keyData->data(),
                                       static_cast<word32>(keyData->size()),
                                       nullptr,
                                       0,
                                       &key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_import_private_key", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
    // coverity[autosar_cpp14_a7_1_5_violation] a variable has the same type as return type of a function call
    auto signatureLength = static_cast<word32>(outSize);

    if (isPrehashed)
    {
        rc = wc_ed25519ph_sign_hash(
            in.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(in.size()),
            out,
            &signatureLength,
            &key,
            nullptr,
            0U);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_ed25519_sign_hash", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
        rc = wc_ed25519_sign_msg(in.data(),
                                 static_cast<word32>(in.size()),
                                 out,
                                 &signatureLength,
                                 &key);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_ed25519_sign_msg", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    outSize = signatureLength;

    LOG_DEBUG << "sig size:" << outSize;

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc SignerImpl::signEcdsaP256(const bool isPrehashed,
                                                  const ara::crypto::ReadOnlyMemRegion in,
                                                  std::uint8_t* out,
                                                  size_t& outSize) const
{
    auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        LOG_ERROR << "failed to get key:" << keyData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    int rc{0};

    ecc_key key;
    rc = wc_ecc_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<ecc_key, int (*)(ecc_key*)> keyCleaner{&key, &wc_ecc_free};
    rc = wc_ecc_import_private_key_ex(
        keyData->data(),
        // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
        static_cast<word32>(keyData->size()),
        nullptr,
        0U,
        &key,
        ECC_SECP256R1);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_import_raw", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    WC_RNG rng;
    rc = wc_InitRng(&rng);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] No heap allocation - PWI 51870
    std::unique_ptr<WC_RNG, int (*)(WC_RNG*)> rngCleaner{&rng, &wc_FreeRng};

    mp_int r;
    static_cast<void>(mp_init(&r));
    std::unique_ptr<mp_int, void (*)(mp_int*)> rCleaner{&r, &mp_clear};

    mp_int s;
    static_cast<void>(mp_init(&s));
    std::unique_ptr<mp_int, void (*)(mp_int*)> sCleaner{&s, &mp_clear};

    if (isPrehashed)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
        rc = wc_ecc_sign_hash_ex(in.data(), static_cast<word32>(in.size()), &rng, &key, &r, &s);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_ecc_sign_hash_ex", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        const auto hashType = util::GetHashType(mAlgId);
        LOG_INFO << "hashType:" << static_cast<int>(hashType);

        std::array<uint8_t, WC_MAX_DIGEST_SIZE> digest{};
        size_t digestSz{digest.size()};

        const auto err = Hash1(hashType, in, digest.data(), digestSz);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return err;
        }

        // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
        rc = wc_ecc_sign_hash_ex(digest.data(), static_cast<word32>(digestSz), &rng, &key, &r, &s);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_ecc_sign_hash_ex", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    const auto rSize = mp_unsigned_bin_size(&r);
    if ((rSize > 32) || (rSize < 0))
    {
        LOG_ERROR << "r has invalid size" << rSize;
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const auto sSize = mp_unsigned_bin_size(&s);
    if ((sSize > 32) || (sSize < 0))
    {
        LOG_ERROR << "s has invalid size" << sSize;
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    rc = mp_to_unsigned_bin_len(&r, out, 32);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_to_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] Arithmetic on pointer needed - PWI #62176
    rc = mp_to_unsigned_bin_len(&s, out + 32, 32);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_to_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    outSize = 64U;

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
