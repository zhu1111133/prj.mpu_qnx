/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "SigEncodeImpl.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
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
SigEncodeImpl::SigEncodeImpl(ksp::IKeyStorageProvider& ksp): SigEncode(), mKsp{ksp}
{
}

SigEncodeImpl::~SigEncodeImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc SigEncodeImpl::SetKey(const std::uint32_t id)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto contentProps = mKsp.GetCryptoObjectContentProps(id);
    if (!contentProps)
    {
        LOG_ERROR << "failed to get content props:" << id << contentProps.Error().Message();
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
    const auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, id);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << id << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    mKeyId = id;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc SigEncodeImpl::SignAndEncode(const ara::crypto::ReadOnlyMemRegion in,
                                                     std::uint8_t* out,
                                                     size_t& outSize)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        LOG_ERROR << "failed to get key:" << keyData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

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

    // Generate RsaKey Structure to hold private key
    RsaKey priv;
    rc = wc_InitRsaKey(&priv, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&priv, &wc_FreeRsaKey};

    // from RSA KEY in DER format to RSA KEY STRUCTURE
    word32 idx{0U};
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
    rc = wc_RsaPrivateKeyDecode(keyData->data(), &idx, &priv, static_cast<word32>(keyData->size()));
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

    LOG_DEBUG << "outSize:" << outSize;
    LOG_DEBUG << "inSize:" << in.size();

    // sign

    // clang-format off
    rc = wc_RsaSSL_Sign(in.data(),
                        // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                        static_cast<word32>(in.size()),
                        out,
                        // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                        static_cast<word32>(outSize),
                        &priv,
                        &rng);
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaSSL_Sign", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    outSize = static_cast<size_t>(rc);

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
