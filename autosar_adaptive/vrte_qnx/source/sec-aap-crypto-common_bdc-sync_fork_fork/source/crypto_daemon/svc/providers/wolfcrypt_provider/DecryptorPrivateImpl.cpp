/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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
DecryptorPrivateImpl::DecryptorPrivateImpl(ksp::IKeyStorageProvider& ksp):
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

ara::crypto::CryptoErrc DecryptorPrivateImpl::ProcessBlock(const ara::crypto::ReadOnlyMemRegion in,
                                                           std::uint8_t* out,
                                                           size_t& outSize)
{
    return processBlock(true, in, out, outSize);
}

ara::crypto::CryptoErrc
DecryptorPrivateImpl::ProcessBlockWithoutPadding(const ara::crypto::ReadOnlyMemRegion in,
                                                 std::uint8_t* out,
                                                 size_t& outSize)
{
    return processBlock(false, in, out, outSize);
}

// clang-format off
// RULECHECKER_comment(2, 10, check_max_parameters, "The method has similar signature as DecryptorPrivateImpl::ProcessBlock, cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc DecryptorPrivateImpl::processBlock(bool withPadding,
                                                           const ara::crypto::ReadOnlyMemRegion in,
                                                           std::uint8_t* out,
                                                           size_t& outSize) const
{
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
    RsaKey priv;
    rc = wc_InitRsaKey(&priv, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&priv, &wc_FreeRsaKey};

    // from RSA KEY in DER forma to RSA KEY STRUCTURE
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
    rc = wc_RsaPrivateKeyDecode(key->data(), &idx, &priv, static_cast<word32>(key->size()));
    // clang-format on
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

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    const word32 inSize{static_cast<word32>(in.size())};

    if (withPadding)
    {
        rc = wc_RsaPrivateDecrypt(
            in.data(),
            inSize,
            out,
            // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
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
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
        word32 outLen = static_cast<word32>(outSize);

        rc = wc_RsaFunction(in.data(), inSize, out, &outLen, RSA_PRIVATE_DECRYPT, &priv, &rng);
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
