/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "MsgRecoveryImpl.hpp"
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
MsgRecoveryImpl::MsgRecoveryImpl(ksp::IKeyStorageProvider& ksp): MsgRecovery(), mKsp{ksp}
{
}

MsgRecoveryImpl::~MsgRecoveryImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc MsgRecoveryImpl::SetKey(const std::uint32_t id)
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

ara::crypto::CryptoErrc MsgRecoveryImpl::DecodeAndVerify(const ara::crypto::ReadOnlyMemRegion in,
                                                         std::uint8_t* out,
                                                         size_t& outSize)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        LOG_ERROR << "failed to get key:" << keyData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    // Create RsaKey Structure
    RsaKey pub;
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_InitRsaKey(&pub, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&pub, &wc_FreeRsaKey};

    // from RSA KEY in DER format to RSA KEY STRUCTURE
    word32 idx{0U};
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
    rc = wc_RsaPublicKeyDecode(keyData->data(), &idx, &pub, static_cast<word32>(keyData->size()));
    // clang-format on
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    LOG_DEBUG << "outSize:" << outSize;
    LOG_DEBUG << "inSize:" << in.size();

    // verify signature

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
    rc = wc_RsaSSL_Verify(in.data(), static_cast<word32>(in.size()), out, static_cast<word32>(outSize), &pub);
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaSSL_Verify", rc);
        return ara::crypto::CryptoErrc::kAuthTagNotValid;
    }

    outSize = static_cast<size_t>(rc);

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
