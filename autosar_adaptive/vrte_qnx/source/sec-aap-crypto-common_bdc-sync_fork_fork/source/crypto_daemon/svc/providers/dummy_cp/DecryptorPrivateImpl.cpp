/// @copyright  2017-2023 Robert DENSO Corporation. All rights reserved.

#include "DecryptorPrivateImpl.hpp"
#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace dummy_cp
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
        LOG_ERROR << "failed to get content props:" << contentProps.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->ContainerProps.TargetProvider != ara::crypto::ipc::crypto_providers::DUMMY_CP)
    {
        LOG_ERROR << "key has incompatible crypto provider"
                  << contentProps->ContainerProps.TargetProvider;
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc DecryptorPrivateImpl::ProcessBlock(const ara::crypto::ReadOnlyMemRegion in,
                                                           std::uint8_t* out,
                                                           size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(out);
    static_cast<void>(outSize);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
DecryptorPrivateImpl::ProcessBlockWithoutPadding(const ara::crypto::ReadOnlyMemRegion in,
                                                 std::uint8_t* out,
                                                 size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(out);
    static_cast<void>(outSize);

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace dummy_cp
} // namespace providers
} // namespace crypto
} // namespace svc
