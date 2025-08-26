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
#include "wolfssl/wolfcrypt/asn_public.h"
#include "wolfssl/wolfcrypt/ecc.h"
#include "wolfssl/wolfcrypt/ed25519.h"
#include "wolfssl/wolfcrypt/rsa.h"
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
ara::crypto::CryptoErrc
Hash(wc_HashType hashType, ara::crypto::ReadOnlyMemRegion in, uint8_t* out, size_t& outSize)
{
    auto rc = wc_Hash(hashType,
                      in.data(),
                      static_cast<word32>(in.size()),
                      out,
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
    CLOG_INFO("digestSz = %d", digestSz);

    outSize = static_cast<size_t>(digestSz);

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace

SignerImpl::SignerImpl(keystore::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    Signer(),
    mKsp{ksp},
    mAlgId{algId}
{
}

SignerImpl::~SignerImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc SignerImpl::SetKey(std::uint32_t id)
{
    auto contentProps = mKsp.GetCryptoObjectContentProps(id);
    if (!contentProps)
    {
        CLOG_ERROR("failed to get content props for %u: %s",
                   id,
                   contentProps.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->mProvider != ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER)
    {
        // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("key has incompatible crypto provider %hu",
                   static_cast<uint16_t>(contentProps->mProvider));
        return ara::crypto::CryptoErrc::kIncompatibleArguments;
    }

    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, id);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", id, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mKeyId = id;
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
SignerImpl::Sign(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize)
{
    return sign(false, in, inSize, out, outSize);
}

ara::crypto::CryptoErrc SignerImpl::SignPreHashed(std::uint64_t hashFuncId,
                                                  std::uint32_t& keyId,
                                                  ara::crypto::Guid& generator,
                                                  std::uint64_t& version,
                                                  size_t& signatureSize)
{
    auto dataWrapper = datastore::GetInstance().HashFunc.Get(hashFuncId);
    if (dataWrapper == nullptr)
    {
        CLOG_ERROR("null data wrapper");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    const auto data = dataWrapper->Get();
    return SignPreHashedWithValue(data.Digest.data(),
                                  data.Digest.size(),
                                  keyId,
                                  generator,
                                  version,
                                  signatureSize);
}

ara::crypto::CryptoErrc SignerImpl::SignPreHashedWithValue(const std::uint8_t* in,
                                                           std::size_t inSize,
                                                           std::uint32_t& keyId,
                                                           ara::crypto::Guid& generator,
                                                           std::uint64_t& version,
                                                           size_t& signatureSize)
{
    static_cast<void>(signatureSize); // static_cast added to avoid SCA warnings (unused_parameter)

    size_t outSize = ara::crypto::SignatureSizeFromAlgId(mAlgId);
    std::vector<uint8_t> out{};
    out.resize(outSize);

    auto err = sign(true, in, inSize, out.data(), outSize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }

    err = createSignature(out.data(), outSize, mAlgId, keyId, generator, version);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc SignerImpl::createSignature(std::uint8_t* value,
                                                    std::size_t valueSize,
                                                    std::uint64_t signAlg,
                                                    std::uint32_t& outKeyId,
                                                    ara::crypto::Guid& generator,
                                                    std::uint64_t& version)
{
    generator = Globals::Get().GeneratorUID();
    version = Globals::Get().NextVersion();

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = {generator, version};
    contentProps.mAlgId = signAlg;
    contentProps.mObjectSize = valueSize;
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSignature;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(contentProps, value, valueSize);
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    outKeyId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc SignerImpl::sign(bool isPrehashed,
                                         const std::uint8_t* in,
                                         std::size_t inSize,
                                         std::uint8_t* out,
                                         size_t& outSize) const
{
    ara::crypto::CryptoErrc signRes;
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
        signRes = signRsaPss(isPrehashed, in, inSize, out, outSize);
        break;
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
        signRes = signRsaPkcs1v15(isPrehashed, in, inSize, out, outSize);
        break;
    case ara::crypto::CtxAlgId::EDDSA_ED25519:
        signRes = signEd25519(isPrehashed, in, inSize, out, outSize);
        break;
    case ara::crypto::CtxAlgId::ECDSA_SECP256R1_SHA_256:
        signRes = signEcdsaP256(isPrehashed, in, inSize, out, outSize);
        break;
    default:
        CLOG_ERROR("unknown algId %lu", mAlgId);
        signRes = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }
    return signRes;
}

ara::crypto::CryptoErrc SignerImpl::signRsaPss(const bool isPrehashed,
                                               const std::uint8_t* in,
                                               std::size_t inSize,
                                               std::uint8_t* out,
                                               size_t& outSize) const
{
    auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        CLOG_ERROR("failed to get key: %s", keyData.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    WC_RNG rng;
    int rc = wc_InitRng(&rng);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<WC_RNG*> rngCleaner{wc_FreeRng, &rng};

    RsaKey priv;
    rc = wc_InitRsaKey(&priv, NULL);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<RsaKey*> keyCleaner{wc_FreeRsaKey, &priv};

    word32 idx = 0U;
    rc = wc_RsaPrivateKeyDecode(keyData->data(), &idx, &priv, static_cast<word32>(keyData->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPrivateKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    wc_HashType hashType = util::GetHashType(mAlgId);
    CLOG_INFO("hashType = %d", static_cast<int>(hashType));

    int mgf = util::GetMaskGeneration(mAlgId);
    CLOG_INFO("mgf = %d", mgf);

    if (isPrehashed)
    {
        rc = wc_RsaPSS_Sign(in,
                            static_cast<word32>(inSize),
                            out,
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

        size_t digestSz = digest.size();

        const auto err = Hash(hashType, {in, inSize}, digest.data(), digestSz);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return err;
        }

        // Todo -SILVI : change mgf to be dynamic depending on used hashing algorithm
        rc = wc_RsaPSS_Sign(digest.data(),
                            static_cast<word32>(digestSz),
                            out,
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

ara::crypto::CryptoErrc SignerImpl::signRsaPkcs1v15(bool isPrehashed,
                                                    const std::uint8_t* in,
                                                    std::size_t inSize,
                                                    std::uint8_t* out,
                                                    size_t& outSize) const
{
    auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        CLOG_ERROR("failed to get key: %s", keyData.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    WC_RNG rng;
    int rc = wc_InitRng(&rng);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<WC_RNG*> rngCleaner{wc_FreeRng, &rng};

    RsaKey priv;
    rc = wc_InitRsaKey(&priv, NULL);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<RsaKey*> keyCleaner{wc_FreeRsaKey, &priv};

    word32 idx = 0U;
    rc = wc_RsaPrivateKeyDecode(keyData->data(), &idx, &priv, static_cast<word32>(keyData->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPrivateKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    outSize = static_cast<size_t>(wc_RsaEncryptSize(&priv));
    CLOG_INFO("wc_RsaEncryptSize(aKeySize) = %zu", outSize);

    wc_HashType hashType = util::GetHashType(mAlgId);
    CLOG_INFO("hashType = %d", static_cast<int>(hashType));

    word32 signatureLength = static_cast<word32>(outSize);
    CLOG_INFO("signatureLength = %u", signatureLength);

    if (isPrehashed)
    {
        std::array<uint8_t, MAX_DIGEST_SIZE> encodedHash{};

        const auto encodedHashLen = wc_EncodeSignature(encodedHash.data(),
                                                       in,
                                                       static_cast<word32>(inSize),
                                                       wc_HashGetOID(hashType));

        rc = wc_SignatureGenerateHash(hashType,
                                      WC_SIGNATURE_TYPE_RSA_W_ENC,
                                      encodedHash.data(),
                                      static_cast<word32>(encodedHashLen),
                                      out,
                                      &signatureLength,
                                      &priv,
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
        rc = wc_SignatureGenerate(hashType,
                                  WC_SIGNATURE_TYPE_RSA_W_ENC,
                                  in,
                                  static_cast<word32>(inSize),
                                  out,
                                  &signatureLength,
                                  &priv,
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

ara::crypto::CryptoErrc SignerImpl::signEd25519(const bool isPrehashed,
                                                const std::uint8_t* in,
                                                std::size_t inSize,
                                                std::uint8_t* out,
                                                size_t& outSize) const
{
    auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        CLOG_ERROR("failed to get key: %s", keyData.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    int rc = 0;

    ed25519_key key;
    rc = wc_ed25519_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<ed25519_key*> keyCleaner{wc_ed25519_free, &key};

    if (keyData->size() == static_cast<unsigned long>((ED25519_KEY_SIZE + ED25519_PUB_KEY_SIZE)))
    {
        // Fallback in case we don't have the Pub in Key Store it might be coming form
        // ImportSecuredObject

        const std::uint8_t* priv = keyData->data();
        std::uint32_t privSz = static_cast<std::uint32_t>(ED25519_KEY_SIZE);

        const std::uint8_t* pub = keyData->data() + privSz;
        std::uint32_t pubSz = static_cast<std::uint32_t>(ED25519_PUB_KEY_SIZE);

        rc = wc_ed25519_import_private_key(priv, privSz, pub, pubSz, &key);
    }
    else
    {
        rc = wc_ed25519_import_private_key(keyData->data(),
                                           static_cast<word32>(keyData->size()),
                                           keyData->data(),
                                           static_cast<word32>(keyData->size()),
                                           &key);
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_import_private_key", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    word32 signatureLength = static_cast<word32>(outSize);

    if (isPrehashed)
    {
        rc = wc_ed25519ph_sign_hash(in,
                                    static_cast<word32>(inSize),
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
        rc = wc_ed25519_sign_msg(in, static_cast<word32>(inSize), out, &signatureLength, &key);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_ed25519_sign_msg", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    outSize = signatureLength;

    CLOG_INFO("sig size = %zu", outSize);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc SignerImpl::signEcdsaP256(const bool isPrehashed,
                                                  const std::uint8_t* in,
                                                  std::size_t inSize,
                                                  std::uint8_t* out,
                                                  size_t& outSize) const
{
    auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        CLOG_ERROR("failed to get key: %s", keyData.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    int rc = 0;

    ecc_key key;
    rc = wc_ecc_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<ecc_key*> keyCleaner(wc_ecc_free, &key);

    rc = wc_ecc_import_private_key_ex(keyData->data(),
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
    DeferCleanup<WC_RNG*> rngCleaner(wc_FreeRng, &rng);

    mp_int r;
    static_cast<void>(mp_init(&r));
    DeferCleanup<mp_int*> rCleaner{mp_clear, &r};

    mp_int s;
    static_cast<void>(mp_init(&s));
    DeferCleanup<mp_int*> sCleaner{mp_clear, &s};

    if (isPrehashed)
    {
        rc = wc_ecc_sign_hash_ex(in, static_cast<word32>(inSize), &rng, &key, &r, &s);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_ecc_sign_hash_ex", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        wc_HashType hashType = util::GetHashType(mAlgId);
        CLOG_INFO("hashType = %d", static_cast<int>(hashType));

        std::array<uint8_t, WC_MAX_DIGEST_SIZE> digest{};
        size_t digestSz = digest.size();

        const auto err = Hash(hashType, {in, inSize}, digest.data(), digestSz);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return err;
        }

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
        CLOG_ERROR("r has invalid size %d", rSize);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const auto sSize = mp_unsigned_bin_size(&s);
    if ((sSize > 32) || (sSize < 0))
    {
        CLOG_ERROR("s has invalid size %d", sSize);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    rc = mp_to_unsigned_bin_len(&r, out, 32);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_to_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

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
