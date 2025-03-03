#include "VerifierImpl.hpp"

#include "AlgId.hpp"
#include "datastore/DataStore.hpp"
#include "providers/wolfcrypt_provider/util/Conversions.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BytesUtil.hpp"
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
const size_t kEcdsaP256CurveSize = 32U;
const char* kEcdsaP256CurveName = "SECP256R1";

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

static ara::crypto::CryptoErrc CheckWcSignatureVerify(const int rc, bool& result)
{
    result = (0 == rc ? true : false);
    if ((rc < 0) && ((rc == SIG_TYPE_E) || (rc == BAD_FUNC_ARG) || (rc == BUFFER_E)))
    {
        LOG_WC_ERROR("wc_SignatureVerify", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

VerifierImpl::VerifierImpl(keystore::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    Verifier(),
    mKsp{ksp},
    mAlgId{algId}
{
}

VerifierImpl::~VerifierImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc VerifierImpl::SetKey(std::uint32_t id)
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

ara::crypto::CryptoErrc VerifierImpl::Verify(ara::crypto::ReadOnlyMemRegion value,
                                             ara::crypto::ReadOnlyMemRegion signature,
                                             ara::crypto::ReadOnlyMemRegion context,
                                             bool& result) const noexcept
{
    result = false;
    return verify(false, value, signature, context, result);
}

ara::crypto::CryptoErrc VerifierImpl::VerifyPrehashed(ara::crypto::CryptoAlgId hashAlgId,
                                                      ara::crypto::ReadOnlyMemRegion hashValue,
                                                      std::uint32_t signatureId,
                                                      ara::crypto::ReadOnlyMemRegion context,
                                                      bool& result) const noexcept
{
    static_cast<void>(context);   // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(hashAlgId); // static_cast added to avoid SCA warnings (unused_parameter)

    auto signature = mKsp.GetCryptoObjectData(signatureId);
    if (!signature)
    {
        CLOG_ERROR("failed to get signature value");
        return static_cast<ara::crypto::CryptoErrc>(signature.Error().Value());
    }
    result = false;
    return verify(true, hashValue, *signature, context, result);
}

ara::crypto::CryptoErrc VerifierImpl::VerifyPrehashed(std::uint64_t hashFuncId,
                                                      std::uint32_t signatureId,
                                                      ara::crypto::ReadOnlyMemRegion context,
                                                      bool& result) const noexcept
{
    const auto hashData = datastore::GetInstance().HashFunc.Get(hashFuncId);
    if (!hashData)
    {
        CLOG_ERROR("failed to get hash ctx data");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    const auto hashValue = hashData->Get().Digest;

    auto signature = mKsp.GetCryptoObjectData(signatureId);
    if (!signature)
    {
        CLOG_ERROR("failed to get signature value");
        return static_cast<ara::crypto::CryptoErrc>(signature.Error().Value());
    }

    result = false;

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    return verify(true, hashValue, *signature, context, result);
}

ara::crypto::CryptoErrc VerifierImpl::VerifyPrehashed(std::uint64_t hashFuncId,
                                                      ara::crypto::ReadOnlyMemRegion signature,
                                                      ara::crypto::ReadOnlyMemRegion context,
                                                      bool& result) const noexcept
{
    const auto hashData = datastore::GetInstance().HashFunc.Get(hashFuncId);
    if (!hashData)
    {
        CLOG_ERROR("failed to get hash ctx data");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    const auto hashValue = hashData->Get().Digest;

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    return verify(true, hashValue, signature, context, result);
}

ara::crypto::CryptoErrc VerifierImpl::verify(bool isPreHashed,
                                             ara::crypto::ReadOnlyMemRegion value,
                                             ara::crypto::ReadOnlyMemRegion signature,
                                             ara::crypto::ReadOnlyMemRegion context,
                                             bool& result) const noexcept
{
    result = false;
    ara::crypto::CryptoErrc verifyRes;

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
        verifyRes = verifyRsaPss(isPreHashed, value, signature, context, result);
        break;
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_1_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_224_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_384_RSA_2048:
    case ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_512_RSA_2048:
        verifyRes = verifyRsaPkcs1v15(isPreHashed, value, signature, context, result);
        break;
    case ara::crypto::CtxAlgId::EDDSA_ED25519:
        verifyRes = verifyEd25199(isPreHashed, value, signature, context, result);
        break;
    case ara::crypto::CtxAlgId::ECDSA_SECP256R1_SHA_256:
        verifyRes = verifyEcdsaP256(isPreHashed, value, signature, context, result);
        break;
    default:
        CLOG_ERROR("unknown algId %lu", mAlgId);
        verifyRes = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }
    return verifyRes;
}

ara::crypto::CryptoErrc VerifierImpl::verifyRsaPss(bool isPreHashed,
                                                   ara::crypto::ReadOnlyMemRegion value,
                                                   ara::crypto::ReadOnlyMemRegion signature,
                                                   ara::crypto::ReadOnlyMemRegion context,
                                                   bool& result) const noexcept
{
    static_cast<void>(context); // staic_cast added to avoid SCA warnings(unused_parameter)

    auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        CLOG_ERROR("failed to get key: %s", keyData.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    RsaKey pub;
    int rc = wc_InitRsaKey(&pub, NULL);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<RsaKey*> keyCleaner{wc_FreeRsaKey, &pub};

    // from RSA KEY in DER format to RSA KEY STRUCTURE
    word32 idx = 0U;
    rc = wc_RsaPublicKeyDecode(keyData->data(), &idx, &pub, static_cast<word32>(keyData->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    wc_HashType aHashType = util::GetHashType(mAlgId);
    CLOG_INFO("aHashType = %d", static_cast<int>(aHashType));

    int aMGF = util::GetMaskGeneration(mAlgId);
    CLOG_INFO("aMGF = %d", aMGF);

    std::uint8_t* plain = NULL;

    CLOG_INFO("value of size=%zu %s", value.size(), api::utils::bytes::toHex(value).c_str());
    CLOG_INFO("signature of size=%zu %s",
              signature.size(),
              api::utils::bytes::toHex(signature).c_str());

    if (isPreHashed)
    {
        // ToDo -SILVI : change mgf to be dynamic depending on used hashing algorithm
        rc = wc_RsaPSS_VerifyCheckInline(const_cast<byte*>(signature.data()),
                                         static_cast<word32>(signature.size()),
                                         &plain,
                                         value.data(),
                                         static_cast<word32>(value.size()),
                                         aHashType,
                                         aMGF,
                                         &pub);
        if (rc <= 0)
        {
            LOG_WC_ERROR("wc_RsaPSS_VerifyCheckInline", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        std::array<std::uint8_t, WC_MAX_DIGEST_SIZE> digest{};

        size_t digestSz = digest.size();
        const auto err = Hash(aHashType, value, digest.data(), digestSz);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return err;
        }

        // ToDo -SILVI : change mgf to be dynamic depending on used hashing algorithm
        rc = wc_RsaPSS_VerifyCheckInline(const_cast<byte*>(signature.data()),
                                         static_cast<word32>(signature.size()),
                                         &plain,
                                         digest.data(),
                                         static_cast<word32>(digestSz),
                                         aHashType,
                                         aMGF,
                                         &pub);
        if (rc <= 0)
        {
            LOG_WC_ERROR("wc_RsaPSS_VerifyCheckInline", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    result = true;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc VerifierImpl::verifyRsaPkcs1v15(bool isPreHashed,
                                                        ara::crypto::ReadOnlyMemRegion value,
                                                        ara::crypto::ReadOnlyMemRegion signature,
                                                        ara::crypto::ReadOnlyMemRegion context,
                                                        bool& result) const noexcept
{
    static_cast<void>(context); // static_ast added to avoid SCA warnings (unused_parameter)

    auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        CLOG_ERROR("failed to get key: %s", keyData.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    RsaKey pub;
    int rc = wc_InitRsaKey(&pub, NULL);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<RsaKey*> keyCleaner{wc_FreeRsaKey, &pub};

    word32 idx = 0U;
    rc = wc_RsaPublicKeyDecode(keyData->data(), &idx, &pub, static_cast<word32>(keyData->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    wc_HashType hashType = util::GetHashType(mAlgId);
    CLOG_INFO("hashType = %d", static_cast<int>(hashType));

    if (isPreHashed)
    {
        CLOG_INFO("value %zu %s", value.size(), api::utils::bytes::toHex(value).c_str());
        CLOG_INFO("signature %zu %s",
                  signature.size(),
                  api::utils::bytes::toHex(signature).c_str());

        std::array<uint8_t, MAX_DIGEST_SIZE> encodedHash{};

        const auto encodedHashLen = wc_EncodeSignature(encodedHash.data(),
                                                       value.data(),
                                                       static_cast<word32>(value.size()),
                                                       wc_HashGetOID(hashType));

        rc = wc_SignatureVerifyHash(hashType,
                                    WC_SIGNATURE_TYPE_RSA_W_ENC,
                                    encodedHash.data(),
                                    static_cast<word32>(encodedHashLen),
                                    signature.data(),
                                    static_cast<word32>(signature.size()),
                                    &pub,
                                    static_cast<word32>(sizeof(pub)));
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_SignatureVerifyHash", rc);
        }
    }
    else
    {
        rc = wc_SignatureVerify(hashType,
                                WC_SIGNATURE_TYPE_RSA_W_ENC,
                                value.data(),
                                static_cast<word32>(value.size()),
                                signature.data(),
                                static_cast<word32>(signature.size()),
                                &pub,
                                static_cast<word32>(sizeof(pub)));
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_SignatureVerify", rc);
        }
    }

    return CheckWcSignatureVerify(rc, result);
}

ara::crypto::CryptoErrc VerifierImpl::verifyEd25199(bool isPreHashed,
                                                    ara::crypto::ReadOnlyMemRegion value,
                                                    ara::crypto::ReadOnlyMemRegion signature,
                                                    ara::crypto::ReadOnlyMemRegion context,
                                                    bool& result) const noexcept
{
    static_cast<void>(context); // static_cast added to avoid SCA warnings (unused_parameter)

    auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        CLOG_ERROR("failed to get key: %s", keyData.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    ed25519_key key;
    int rc = wc_ed25519_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<ed25519_key*> keyCleaner{wc_ed25519_free, &key};

    rc = wc_ed25519_import_public(keyData->data(), static_cast<word32>(keyData->size()), &key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_import_public", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    int verify = 0;

    if (isPreHashed)
    {
        rc = wc_ed25519ph_verify_hash(signature.data(),
                                      static_cast<word32>(signature.size()),
                                      value.data(),
                                      static_cast<word32>(value.size()),
                                      &verify,
                                      &key,
                                      nullptr,
                                      0U);
        if ((rc < 0) && (rc != SIG_VERIFY_E))
        {
            LOG_WC_ERROR("wc_ed25519ph_verify_hash", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        rc = wc_ed25519_verify_msg(signature.data(),
                                   static_cast<word32>(signature.size()),
                                   value.data(),
                                   static_cast<word32>(value.size()),
                                   &verify,
                                   &key);
        if ((rc < 0) && (rc != SIG_VERIFY_E))
        {
            LOG_WC_ERROR("wc_ed25519_verify_msg", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    result = verify;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc VerifierImpl::verifyEcdsaP256(bool isPreHashed,
                                                      ara::crypto::ReadOnlyMemRegion value,
                                                      ara::crypto::ReadOnlyMemRegion signature,
                                                      ara::crypto::ReadOnlyMemRegion context,
                                                      bool& result) const noexcept
{
    static_cast<void>(context); // static_cast added to avoid SCA warnings (unused_parameter)

    if (signature.size() < 64U)
    {
        CLOG_ERROR("wrong signature size %zu", signature.size());
        return ara::crypto::CryptoErrc::kInvalidInputSize;
    }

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

    const std::uint8_t* rawPubKey = keyData->data();

    const std::string qx = api::utils::bytes::toHex(rawPubKey, kEcdsaP256CurveSize);
    const std::string qy =
        api::utils::bytes::toHex(rawPubKey + kEcdsaP256CurveSize, kEcdsaP256CurveSize);

    rc = wc_ecc_import_raw(&key, qx.c_str(), qy.c_str(), nullptr, kEcdsaP256CurveName);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_import_raw", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    mp_int r;
    rc = mp_read_unsigned_bin(&r, signature.data(), 32);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<mp_int*> rCleaner{mp_clear, &r};

    mp_int s;
    rc = mp_read_unsigned_bin(&s, signature.data() + 32, 32);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<mp_int*> sCleaner{mp_clear, &s};

    int stat = 0;

    if (isPreHashed)
    {
        rc = wc_ecc_verify_hash_ex(&r,
                                   &s,
                                   value.data(),
                                   static_cast<word32>(value.size()),
                                   &stat,
                                   &key);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_ecc_verify_hash_ex", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        wc_HashType hashType =
            svc::crypto::providers::wolfcrypt_provider::util::GetHashType(mAlgId);
        CLOG_INFO("hashType = %d", static_cast<int>(hashType));

        std::array<std::uint8_t, WC_MAX_DIGEST_SIZE> digest{};
        size_t digestSz = digest.size();
        const auto err = Hash(hashType, value, digest.data(), digestSz);

        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return err;
        }

        rc = wc_ecc_verify_hash_ex(&r,
                                   &s,
                                   digest.data(),
                                   static_cast<word32>(digestSz),
                                   &stat,
                                   &key);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_ecc_verify_hash_ex", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    result = (stat == 1);

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
