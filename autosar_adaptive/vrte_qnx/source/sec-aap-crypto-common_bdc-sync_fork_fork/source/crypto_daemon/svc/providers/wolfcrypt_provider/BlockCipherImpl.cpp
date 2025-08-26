/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "BlockCipherImpl.hpp"
#include "CryptoLog.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
BlockCipherImpl::BlockCipherImpl(ksp::IKeyStorageProvider& ksp): BlockCipher(), mKsp{ksp}
{
}

BlockCipherImpl::~BlockCipherImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mActiveKeyId));
}

ara::crypto::CryptoErrc BlockCipherImpl::SetKey(const std::uint32_t keyId,
                                                const ara::crypto::CryptoTransform transform)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mActiveKeyId, keyId);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << keyId << res.Error().Message();

        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto key = mKsp.GetCryptoObjectData(keyId);
    if (!key)
    {
        LOG_ERROR << "failed to get key data:" << key.Error().Message();

        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
    if (!contentProps)
    {
        LOG_ERROR << "failed to get content props for:" << keyId << contentProps.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->ContainerProps.TargetProvider !=
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER)
    {
        LOG_ERROR << "key has incompatible crypto provider"
                  << contentProps->ContainerProps.TargetProvider;
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    mDirection = (transform == ara::crypto::CryptoTransform::kEncrypt);
    mActiveKeyId = keyId;

    return SetKey(*key, mDirection);
}

ara::crypto::CryptoErrc BlockCipherImpl::SetKey(const ara::crypto::ReadOnlyMemRegion key,
                                                const bool direction)
{
    mDirection = direction;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const int aesDirection =
        (direction ? static_cast<int>(AES_ENCRYPTION) : static_cast<int>(AES_DECRYPTION));

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    const word32 keySize{static_cast<word32>(key.size())};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_AesSetKeyDirect(&mAes, key.data(), keySize, nullptr, aesDirection);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesSetKeyDirect", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc BlockCipherImpl::ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                                       ara::crypto::ReadWriteMemRegion out)
{
    if (out.size() < in.size())
    {
        LOG_ERROR << "ouput buffer len smaller then input buffer len"
                  << "out" << out.size() << "in" << in.size();
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (in.empty() || out.empty())
    {
        LOG_ERROR << "empty in or out";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto processFunc = (mDirection) ? wc_AesEncryptDirect : wc_AesDecryptDirect;

    constexpr size_t kAesBlockSize{16U};

    const size_t nblocks{in.size() / kAesBlockSize};

    for (size_t i{0U}; i < nblocks; ++i)
    {
        processFunc(&mAes,
                    out.subspan(i * kAesBlockSize, kAesBlockSize).data(),
                    in.subspan(i * kAesBlockSize, kAesBlockSize).data());
    }

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
