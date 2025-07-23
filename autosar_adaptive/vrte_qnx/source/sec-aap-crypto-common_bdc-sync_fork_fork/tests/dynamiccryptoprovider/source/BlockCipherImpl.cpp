#include "BlockCipherImpl.hpp"
#include "Globals.hpp"

#include "util/CryptoLog.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
using namespace ::ara::crypto;

BlockCipherImpl::BlockCipherImpl(ksp::IKeyStorageProvider& ksp): BlockCipher(), mKsp{ksp}
{
}

BlockCipherImpl::~BlockCipherImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mActiveKeyId));
}

CryptoErrc BlockCipherImpl::SetKey(std::uint32_t keyId, CryptoTransform transform)
{
    LOG_INFO << "BlockCipherImpl::SetKey reached.";
    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mActiveKeyId, keyId);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << keyId << res.Error().Message();

        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    auto key = mKsp.GetCryptoObjectData(keyId);
    if (!key)
    {
        LOG_ERROR << "failed to get key data:" << key.Error().Message();

        return static_cast<ara::crypto::CryptoErrc>(key.Error().Value());
    }

    auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
    if (!contentProps)
    {
        LOG_ERROR << "failed to get content props for:" << keyId << contentProps.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->ContainerProps.TargetProvider !=
        providers::plugin_brnd::Globals::Get().GetMyProviderId())
    {
        LOG_ERROR << "key has incompatible crypto provider"
                  << contentProps->ContainerProps.TargetProvider;
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    mDirection = (transform == ara::crypto::CryptoTransform::kEncrypt);
    mActiveKeyId = keyId;

    return ara::crypto::CryptoErrc::kNoError;
}

CryptoErrc BlockCipherImpl::SetKey(const ara::crypto::ReadOnlyMemRegion key, const bool direction)
{
    static_cast<void>(key);
    static_cast<void>(direction);
    LOG_INFO << "BlockCipherImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc BlockCipherImpl::ProcessBlocks(const ReadOnlyMemRegion in, ReadWriteMemRegion out)
{
    static_cast<void>(in);
    static_cast<void>(out);
    LOG_INFO << "BlockCipherImpl::ProcessBlocks reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
