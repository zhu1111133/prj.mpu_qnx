#include "EncryptorPublicImpl.hpp"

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
EncryptorPublicImpl::EncryptorPublicImpl(keystore::IKeyStorageProvider& ksp):
    EncryptorPublic(),
    mKsp{ksp}
{
}

EncryptorPublicImpl::~EncryptorPublicImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc EncryptorPublicImpl::SetKey(std::uint32_t keyId)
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

ara::crypto::CryptoErrc EncryptorPublicImpl::ProcessBlock(const std::uint8_t* in,
                                                          size_t inSize,
                                                          std::uint8_t* out,
                                                          size_t& outSize)
{
    return processBlock(true, in, inSize, out, outSize);
}

ara::crypto::CryptoErrc EncryptorPublicImpl::ProcessBlockWithoutPadding(const std::uint8_t* in,
                                                                        size_t inSize,
                                                                        std::uint8_t* out,
                                                                        size_t& outSize)
{
    return processBlock(false, in, inSize, out, outSize);
}

ara::crypto::CryptoErrc EncryptorPublicImpl::GetKey(RsaKey* key) const
{
    int rc = wc_InitRsaKey(key, NULL);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    auto data = mKsp.GetCryptoObjectData(mKeyId);
    if (!data)
    {
        CLOG_ERROR("failed to get key: %s", data.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(data.Error().Value());
    }

    // from RSA KEY in DER format to RSA KEY STRUCTURE
    word32 idx = 0U;
    rc = wc_RsaPublicKeyDecode(data->data(), &idx, key, static_cast<word32>(data->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc EncryptorPublicImpl::processBlock(bool withPadding,
                                                          const std::uint8_t* in,
                                                          size_t inSize,
                                                          std::uint8_t* out,
                                                          size_t& outSize) const
{
    CLOG_INFO("inSize = %zu, outSize = %zu", inSize, outSize);

    WC_RNG rng;
    int rc = wc_InitRng(&rng);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<WC_RNG*> rngCleaner{wc_FreeRng, &rng};

    // Generate RsaKey Structure to hold public key
    RsaKey pub;
    const auto err = GetKey(&pub);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }
    DeferCleanup<RsaKey*> keyCleaner{wc_FreeRsaKey, &pub};

    // from RSA KEY in DER format to RSA KEY STRUCTURE
    word32 idx = 0U;
    auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        CLOG_ERROR("failed to get key: %s", key.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    rc = wc_RsaPublicKeyDecode(key->data(), &idx, &pub, static_cast<word32>(key->size()));

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (withPadding)
    {
        rc = wc_RsaPublicEncrypt(in,
                                 static_cast<word32>(inSize),
                                 out,
                                 static_cast<word32>(outSize),
                                 &pub,
                                 &rng);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_RsaPublicEncrypt", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
        outSize = static_cast<size_t>(rc);
    }
    else
    {
        auto checkInSizeErr = validateInputSize(in, inSize, pub);
        if (checkInSizeErr != ara::crypto::CryptoErrc::kNoError)
        {
            return checkInSizeErr;
        }

        auto outLen = static_cast<word32>(outSize);

        rc = wc_RsaFunction(in,
                            static_cast<word32>(inSize),
                            out,
                            &outLen,
                            RSA_PUBLIC_ENCRYPT,
                            &pub,
                            &rng);
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_RsaFunction", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }

        outSize = outLen;
    }

    CLOG_INFO("ciphertext size = %zu", outSize);

    return ara::crypto::CryptoErrc::kNoError;
}
ara::crypto::CryptoErrc
EncryptorPublicImpl::validateInputSize(const std::uint8_t* in, size_t inSize, RsaKey& pub)
{
    mp_int inputAsInt;
    auto rc = mp_init(&inputAsInt);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<mp_int*> inputAsIntCleaner{mp_clear, &inputAsInt};
    rc = mp_read_unsigned_bin(&inputAsInt, in, static_cast<int>(inSize));
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    if (mp_cmp(&inputAsInt, &pub.n) != MP_LT)
    {
        CLOG_ERROR("invalid input, input >= key");
        return ara::crypto::CryptoErrc::kInvalidInputSize;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
