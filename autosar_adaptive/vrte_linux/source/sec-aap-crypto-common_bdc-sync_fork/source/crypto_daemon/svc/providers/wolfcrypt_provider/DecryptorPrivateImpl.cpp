#include "DecryptorPrivateImpl.hpp"

#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/CryptoLog.hpp"
#include "util/ksp/Helpers.hpp"
#include "wolfssl/wolfcrypt/rsa.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
DecryptorPrivateImpl::DecryptorPrivateImpl(keystore::IKeyStorageProvider& ksp):
    DecryptorPrivate(),
    mKsp{ksp}
{
}

DecryptorPrivateImpl::~DecryptorPrivateImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc DecryptorPrivateImpl::SetKey(std::uint32_t keyId)
{
    auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
    if (!contentProps)
    {
        CLOG_ERROR("failed to get content props for %u: %s",
                   keyId,
                   contentProps.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->mProvider != ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER)
    {
        // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("key has incompatible crypto provider %hu",
                   static_cast<uint16_t>(contentProps->mProvider));
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, keyId);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", keyId, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mKeyId = keyId;
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc DecryptorPrivateImpl::ProcessBlock(const std::uint8_t* in,
                                                           size_t inSize,
                                                           std::uint8_t* out,
                                                           size_t& outSize)
{
    return processBlock(true, in, inSize, out, outSize);
}

ara::crypto::CryptoErrc DecryptorPrivateImpl::ProcessBlockWithoutPadding(const std::uint8_t* in,
                                                                         size_t inSize,
                                                                         std::uint8_t* out,
                                                                         size_t& outSize)
{
    return processBlock(false, in, inSize, out, outSize);
}

ara::crypto::CryptoErrc DecryptorPrivateImpl::processBlock(bool withPadding,
                                                           const std::uint8_t* in,
                                                           size_t inSize,
                                                           std::uint8_t* out,
                                                           size_t& outSize) const
{
    WC_RNG rng;
    int rc = wc_InitRng(&rng);

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<WC_RNG*> rngCleaner{wc_FreeRng, &rng};

    // Generate RsaKey Structure to hold public key
    RsaKey priv;
    rc = wc_InitRsaKey(&priv, NULL);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<RsaKey*> keyCleaner{wc_FreeRsaKey, &priv};

    // from RSA KEY in DER forma to RSA KEY STRUCTURE
    word32 idx = 0U;

    auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        CLOG_ERROR("failed to get key: %s", key.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    rc = wc_RsaPrivateKeyDecode(key->data(), &idx, &priv, static_cast<word32>(key->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPrivateKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    rc = wc_RsaSetRNG(&priv, &rng);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaSetRNG", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (withPadding)
    {
        rc = wc_RsaPrivateDecrypt(in,
                                  static_cast<word32>(inSize),
                                  out,
                                  static_cast<word32>(outSize),
                                  &priv);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_RsaPrivateDecrypt", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
        outSize = static_cast<size_t>(rc);
    }

    else
    {
        auto outLen = static_cast<word32>(outSize);

        rc = wc_RsaFunction(in,
                            static_cast<word32>(inSize),
                            out,
                            &outLen,
                            RSA_PRIVATE_DECRYPT,
                            &priv,
                            &rng);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_RsaFunction", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }

        outSize = outLen;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
