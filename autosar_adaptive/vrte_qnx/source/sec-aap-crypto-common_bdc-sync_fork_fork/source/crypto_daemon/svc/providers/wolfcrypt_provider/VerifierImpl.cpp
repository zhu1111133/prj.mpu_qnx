/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "VerifierImpl.hpp"
#include "AlgId.hpp"
#include "datastore/DataStore.hpp"
#include "providers/wolfcrypt_provider/util/Conversions.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BytesUtil.hpp"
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
Hash(wc_HashType hashType, ara::crypto::ReadOnlyMemRegion in, uint8_t* out, size_t& outSize)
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

    const auto digestSz = wc_HashGetDigestSize(hashType);
    if (digestSz < 0)
    {
        LOG_WC_ERROR("wc_HashGetDigestSize", digestSz);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    LOG_INFO << "digestSz" << digestSz;

    outSize = static_cast<size_t>(digestSz);

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace

static ara::crypto::CryptoErrc CheckWcSignatureVerify(const int rc, bool& result)
{
    result = (0 == rc ? true : false);
    // coverity[autosar_cpp14_a4_7_1_violation] -> Data loss not possible
    if ((rc < 0) && ((rc == SIG_TYPE_E) || (rc == BAD_FUNC_ARG) || (rc == BUFFER_E)))
    {
        LOG_WC_ERROR("wc_SignatureVerify", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

VerifierImpl::VerifierImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    Verifier(),
    mKsp{ksp},
    mAlgId{algId}
{
}

VerifierImpl::~VerifierImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc VerifierImpl::SetKey(std::uint32_t keyId)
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

// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc VerifierImpl::Verify(ara::crypto::ReadOnlyMemRegion value,
                                             ara::crypto::ReadOnlyMemRegion signature,
                                             ara::crypto::ReadOnlyMemRegion context,
                                             bool& result) const noexcept
{
    result = false;
    return verify(false, value, signature, context, result);
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc VerifierImpl::VerifyPrehashed(ara::crypto::CryptoAlgId hashAlgId,
                                                      ara::crypto::ReadOnlyMemRegion hashValue,
                                                      std::uint32_t signatureId,
                                                      ara::crypto::ReadOnlyMemRegion context,
                                                      bool& result) const noexcept
{
    static_cast<void>(context);   // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(hashAlgId); // static_cast added to avoid SCA warnings (unused_parameter)

    const auto signature = mKsp.GetCryptoObjectData(signatureId);
    if (!signature)
    {
        LOG_ERROR << "failed to get signature value";
        return static_cast<ara::crypto::CryptoErrc>(signature.Error().Value());
    }

    result = false;

    return verify(true, hashValue, *signature, context, result);
}

// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc VerifierImpl::VerifyPrehashed(std::uint64_t hashFuncId,
                                                      std::uint32_t signatureId,
                                                      ara::crypto::ReadOnlyMemRegion context,
                                                      bool& result) const noexcept
{
    const auto hashData = datastore::GetInstance().HashFunc.Get(hashFuncId);
    if (!hashData)
    {
        LOG_ERROR << "failed to get hash ctx data";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const auto hashValue = hashData->Get().Digest;

    const auto signature = mKsp.GetCryptoObjectData(signatureId);
    if (!signature)
    {
        LOG_ERROR << "failed to get signature value";
        return static_cast<ara::crypto::CryptoErrc>(signature.Error().Value());
    }

    result = false;

    return verify(true, hashValue, *signature, context, result);
}

// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc VerifierImpl::VerifyPrehashed(std::uint64_t hashFuncId,
                                                      ara::crypto::ReadOnlyMemRegion signature,
                                                      ara::crypto::ReadOnlyMemRegion context,
                                                      bool& result) const noexcept
{
    const auto hashData = datastore::GetInstance().HashFunc.Get(hashFuncId);
    if (!hashData)
    {
        LOG_ERROR << "failed to get hash ctx data";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const auto hashValue = hashData->Get().Digest;

    return verify(true, hashValue, signature, context, result);
}

// clang-format off
// RULECHECKER_comment(3, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// RULECHECKER_comment(2, 5, check_max_parameters, "The method has similar signature as VerifierImpl::Verify and VerifyPrehashed, cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc VerifierImpl::verify(bool isPreHashed,
                                             ara::crypto::ReadOnlyMemRegion value,
                                             ara::crypto::ReadOnlyMemRegion signature,
                                             ara::crypto::ReadOnlyMemRegion context,
                                             bool& result) const noexcept
{
    result = false;

    ara::crypto::CryptoErrc verifyRes{};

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
        LOG_ERROR << "unknown algId" << mAlgId;
        verifyRes = ara::crypto::CryptoErrc::kRuntimeFault;
        break;
    }

    return verifyRes;
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// coverity[exn_spec_violation] No try-catch is required because the design of the program does not raise exceptions.
ara::crypto::CryptoErrc VerifierImpl::verifyRsaPss(bool isPreHashed,
                                                   ara::crypto::ReadOnlyMemRegion value,
                                                   ara::crypto::ReadOnlyMemRegion signature,
                                                   ara::crypto::ReadOnlyMemRegion context,
                                                   bool& result) const noexcept
// clang-format on
{
    static_cast<void>(context); // static_cast added to avoid SCA warnings(unused_parameter)

    const auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        LOG_ERROR << "failed to get key:" << keyData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    RsaKey pub;
    auto rc = wc_InitRsaKey(&pub, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&pub, &wc_FreeRsaKey};

    // from RSA KEY in DER format to RSA KEY STRUCTURE
    word32 idx{0U};
    // coverity[autosar_cpp14_a4_7_1_violation] key size cannot be > word32 max
    rc = wc_RsaPublicKeyDecode(keyData->data(), &idx, &pub, static_cast<word32>(keyData->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const auto aHashType = util::GetHashType(mAlgId);
    LOG_DEBUG << "aHashType" << static_cast<int>(aHashType);

    const auto aMGF = util::GetMaskGeneration(mAlgId);
    LOG_DEBUG << "aMGF" << aMGF;

    std::uint8_t* plain{nullptr};

    LOG_DEBUG << "value of size:" << value.size() << api::utils::bytes::toHex(value);
    // coverity[fun_call_w_exception:FALSE] PWI #58889
    LOG_DEBUG << "signature of size:" << signature.size() << api::utils::bytes::toHex(signature);

    std::vector<uint8_t> signatureCopy{signature.cbegin(), signature.cend()};

    if (isPreHashed)
    {
        // ToDo -SILVI : change mgf to be dynamic depending on used hashing algorithm
        rc = wc_RsaPSS_VerifyCheckInline(
            signatureCopy.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(signatureCopy.size()),
            &plain,
            value.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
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

        size_t digestSz{digest.size()};
        const auto err = Hash(aHashType, value, digest.data(), digestSz);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return err;
        }

        // ToDo -SILVI : change mgf to be dynamic depending on used hashing algorithm
        rc = wc_RsaPSS_VerifyCheckInline(
            signatureCopy.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(signatureCopy.size()),
            &plain,
            digest.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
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

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// coverity[exn_spec_violation] No try-catch is required because the design of the program does not raise exceptions.
ara::crypto::CryptoErrc VerifierImpl::verifyRsaPkcs1v15(bool isPreHashed,
                                                        ara::crypto::ReadOnlyMemRegion value,
                                                        ara::crypto::ReadOnlyMemRegion signature,
                                                        ara::crypto::ReadOnlyMemRegion context,
                                                        bool& result) const noexcept
// clang-format on
{
    static_cast<void>(context); // static_ast added to avoid SCA warnings (unused_parameter)

    const auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        LOG_ERROR << "failed to get key:" << keyData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    RsaKey pub;
    auto rc = wc_InitRsaKey(&pub, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&pub, &wc_FreeRsaKey};

    word32 idx{0U};
    // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
    rc = wc_RsaPublicKeyDecode(keyData->data(), &idx, &pub, static_cast<word32>(keyData->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const auto hashType = util::GetHashType(mAlgId);
    LOG_DEBUG << "hashType" << static_cast<int>(hashType);

    if (isPreHashed)
    {
        // coverity[fun_call_w_exception:FALSE] PWI #58889
        LOG_DEBUG << "value:" << value.size() << api::utils::bytes::toHex(value);
        // coverity[fun_call_w_exception:FALSE] PWI #58889
        LOG_DEBUG << "signature:" << signature.size() << api::utils::bytes::toHex(signature);

        std::array<uint8_t, MAX_DIGEST_SIZE> encodedHash{};

        const auto encodedHashLen = wc_EncodeSignature(
            encodedHash.data(),
            value.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(value.size()),
            wc_HashGetOID(hashType));

        rc = wc_SignatureVerifyHash(
            hashType,
            WC_SIGNATURE_TYPE_RSA_W_ENC,
            encodedHash.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(encodedHashLen),
            signature.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(signature.size()),
            &pub,
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(sizeof(pub)));
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_SignatureVerifyHash", rc);
        }
    }
    else
    {
        rc = wc_SignatureVerify(
            hashType,
            WC_SIGNATURE_TYPE_RSA_W_ENC,
            value.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(value.size()),
            signature.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(signature.size()),
            &pub,
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(sizeof(pub)));
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_SignatureVerify", rc);
        }
    }

    return CheckWcSignatureVerify(rc, result);
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc VerifierImpl::verifyEd25199(bool isPreHashed,
                                                    ara::crypto::ReadOnlyMemRegion value,
                                                    ara::crypto::ReadOnlyMemRegion signature,
                                                    ara::crypto::ReadOnlyMemRegion context,
                                                    bool& result) const noexcept
{
    static_cast<void>(context); // static_cast added to avoid SCA warnings (unused_parameter)

    const auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        LOG_ERROR << "failed to get key:" << keyData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    ed25519_key key;
    auto rc = wc_ed25519_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::unique_ptr<ed25519_key, void (*)(ed25519_key*)> keyCleaner{&key, &wc_ed25519_free};
    // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
    rc = wc_ed25519_import_public(keyData->data(), static_cast<word32>(keyData->size()), &key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_import_public", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    int verify{0};

    if (isPreHashed)
    {
        rc = wc_ed25519ph_verify_hash(
            signature.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(signature.size()),
            value.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(value.size()),
            &verify,
            &key,
            nullptr,
            0U);

        // coverity[autosar_cpp14_a4_7_1_violation] -> Data loss not possible
        if ((rc < 0) && (rc != SIG_VERIFY_E))
        {
            LOG_WC_ERROR("wc_ed25519ph_verify_hash", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }
    else
    {
        rc = wc_ed25519_verify_msg(
            signature.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(signature.size()),
            value.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
            static_cast<word32>(value.size()),
            &verify,
            &key);

        // coverity[autosar_cpp14_a4_7_1_violation] -> Data loss not possible
        if ((rc < 0) && (rc != SIG_VERIFY_E))
        {
            LOG_WC_ERROR("wc_ed25519_verify_msg", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
    }

    result = (verify == 1);

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// coverity[exn_spec_violation] No try-catch is required because the design of the program does not raise exceptions.
ara::crypto::CryptoErrc VerifierImpl::verifyEcdsaP256(bool isPreHashed,
                                                      ara::crypto::ReadOnlyMemRegion value,
                                                      ara::crypto::ReadOnlyMemRegion signature,
                                                      ara::crypto::ReadOnlyMemRegion context,
                                                      bool& result) const noexcept
// clang-format on
{
    static_cast<void>(context); // static_cast added to avoid SCA warnings (unused_parameter)

    if (signature.size() < 64U)
    {
        LOG_ERROR << "wrong signature size" << signature.size();
        return ara::crypto::CryptoErrc::kInvalidInputSize;
    }

    const auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        LOG_ERROR << "failed to get key:" << keyData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    constexpr size_t kEcdsaP256CurveSize{32U};

    if (keyData->size() != 2 * kEcdsaP256CurveSize)
    {
        LOG_ERROR << "invalid key size" << keyData->size();
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    ecc_key key;
    int rc = wc_ecc_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::unique_ptr<ecc_key, int (*)(ecc_key*)> keyCleaner{&key, &wc_ecc_free};

    const std::uint8_t* rawPubKey{keyData->data()};

    rc = wc_ecc_import_unsigned(&key,
                                rawPubKey,
                                rawPubKey + kEcdsaP256CurveSize,
                                nullptr,
                                wc_ecc_get_curve_id_from_name("SECP256R1"));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_import_raw", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    mp_int r;
    static_cast<void>(mp_init(&r));
    std::unique_ptr<mp_int, void (*)(mp_int*)> rCleaner{&r, &mp_clear};

    rc = mp_read_unsigned_bin(&r, signature.data(), 32U);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    mp_int s;
    static_cast<void>(mp_init(&s));
    std::unique_ptr<mp_int, void (*)(mp_int*)> sCleaner{&s, &mp_clear};

    // coverity[autosar_cpp14_m5_0_15_violation] -> Arithmetic on pointer needed PWI #62176
    rc = mp_read_unsigned_bin(&s, signature.data() + 32, 32U);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    int stat{0};

    if (isPreHashed)
    {
        rc = wc_ecc_verify_hash_ex(
            &r,
            &s,
            value.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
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
        const auto hashType = util::GetHashType(mAlgId);
        LOG_DEBUG << "hashType" << static_cast<int>(hashType);

        std::array<std::uint8_t, WC_MAX_DIGEST_SIZE> digest{};
        size_t digestSz{digest.size()};

        const auto err = Hash(hashType, value, digest.data(), digestSz);
        if (err != ara::crypto::CryptoErrc::kNoError)
        {
            return err;
        }

        rc = wc_ecc_verify_hash_ex(
            &r,
            &s,
            digest.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] buffer size cannot be > word32 max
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
