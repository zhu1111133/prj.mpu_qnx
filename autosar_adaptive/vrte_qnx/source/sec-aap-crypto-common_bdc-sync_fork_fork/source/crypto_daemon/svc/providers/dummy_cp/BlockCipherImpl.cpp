/// @copyright  2017-2023 Robert DENSO Corporation. All rights reserved.

#include "BlockCipherImpl.hpp"
#include "CryptoLog.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace dummy_cp
{
BlockCipherImpl::BlockCipherImpl(ksp::IKeyStorageProvider& ksp): BlockCipher(), mKsp{ksp}
{
}

BlockCipherImpl::~BlockCipherImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mActiveKeyId));
}

ara::crypto::CryptoErrc BlockCipherImpl::SetKey(std::uint32_t keyId,
                                                ara::crypto::CryptoTransform transform)
{
    static_cast<void>(transform); // static_cast added to avoid SCA warnings (unused_parameter)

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

ara::crypto::CryptoErrc BlockCipherImpl::ProcessBlocks(const ara::crypto::ReadOnlyMemRegion in,
                                                       ara::crypto::ReadWriteMemRegion out)
{
    static_cast<void>(in);
    static_cast<void>(out);
    return ara::crypto::CryptoErrc::kUnsupported;
}

} // namespace dummy_cp
} // namespace providers
} // namespace crypto
} // namespace svc
