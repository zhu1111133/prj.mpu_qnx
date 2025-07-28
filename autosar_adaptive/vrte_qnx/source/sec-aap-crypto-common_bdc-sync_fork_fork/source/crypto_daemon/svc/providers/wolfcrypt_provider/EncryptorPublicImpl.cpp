/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "EncryptorPublicImpl.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/CryptoLog.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
EncryptorPublicImpl::EncryptorPublicImpl(ksp::IKeyStorageProvider& ksp):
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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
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
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, keyId);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << keyId << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mKeyId = keyId;
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc EncryptorPublicImpl::ProcessBlock(const ara::crypto::ReadOnlyMemRegion in,
                                                          std::uint8_t* out,
                                                          size_t& outSize)
{
    return processBlock(true, in, out, outSize);
}

ara::crypto::CryptoErrc
EncryptorPublicImpl::ProcessBlockWithoutPadding(const ara::crypto::ReadOnlyMemRegion in,
                                                std::uint8_t* out,
                                                size_t& outSize)
{
    return processBlock(false, in, out, outSize);
}

ara::crypto::CryptoErrc EncryptorPublicImpl::GetKey(RsaKey* key) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_InitRsaKey(key, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto data = mKsp.GetCryptoObjectData(mKeyId);
    if (!data)
    {
        LOG_ERROR << "failed to get key:" << data.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(data.Error().Value());
    }

    // from RSA KEY in DER format to RSA KEY STRUCTURE
    word32 idx{0U};
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
    rc = wc_RsaPublicKeyDecode(data->data(), &idx, key, static_cast<word32>(data->size()));
    // clang-format on
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 10, check_max_parameters, "The method has similar signature as EncryptorPublicImpl::ProcessBlock, cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc EncryptorPublicImpl::processBlock(bool withPadding,
                                                          const ara::crypto::ReadOnlyMemRegion in,
                                                          std::uint8_t* out,
                                                          size_t& outSize) const
{
    LOG_DEBUG << "inSize, outSize:" << in.size() << outSize;

    WC_RNG rng;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_InitRng(&rng);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive. No heap allocation - PWI 51870
    std::unique_ptr<WC_RNG, int (*)(WC_RNG*)> rngCleaner{&rng, &wc_FreeRng};

    // Generate RsaKey Structure to hold public key
    RsaKey pub;
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = GetKey(&pub);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }
    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&pub, &wc_FreeRsaKey};

    // from RSA KEY in DER format to RSA KEY STRUCTURE
    word32 idx{0U};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto key = mKsp.GetCryptoObjectData(mKeyId);
    if (!key)
    {
        LOG_ERROR << "failed to get key:" << key.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, key size cannot be > word32 max
    rc = wc_RsaPublicKeyDecode(key->data(), &idx, &pub, static_cast<word32>(key->size()));
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (withPadding)
    {
        rc = wc_RsaPublicEncrypt(
            in.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
            static_cast<word32>(in.size()),
            out,
            // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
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
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto checkInSizeErr = validateInputSize(in, pub);
        if (checkInSizeErr != ara::crypto::CryptoErrc::kNoError)
        {
            return checkInSizeErr;
        }

        // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
        word32 outLen{static_cast<word32>(outSize)};

        rc = wc_RsaFunction(in.data(),
                            // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
                            static_cast<word32>(in.size()),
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

    LOG_DEBUG << "ciphertext size:" << outSize;

    return ara::crypto::CryptoErrc::kNoError;
}
ara::crypto::CryptoErrc
EncryptorPublicImpl::validateInputSize(const ara::crypto::ReadOnlyMemRegion in, RsaKey& pub)
{
    mp_int inputAsInt;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = mp_init(&inputAsInt);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<mp_int, void (*)(mp_int*)> inputAsIntCleaner{&inputAsInt, &mp_clear};

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    rc = mp_read_unsigned_bin(&inputAsInt, in.data(), static_cast<word32>(in.size()));
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (mp_cmp(&inputAsInt, &pub.n) != MP_LT)
    {
        LOG_ERROR << "invalid input, input >= key";
        return ara::crypto::CryptoErrc::kInvalidInputSize;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
