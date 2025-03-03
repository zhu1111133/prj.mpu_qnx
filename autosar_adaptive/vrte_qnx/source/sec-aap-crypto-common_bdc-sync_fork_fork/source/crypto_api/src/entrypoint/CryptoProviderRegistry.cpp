/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "CryptoProviderRegistry.hpp"

#include "CryptoLog.hpp"
#include "CryptoProviderRegistryHandler.hpp"
#include "IpcConnectionHelper.hpp"

namespace ara
{
namespace crypto
{

core::Result<void> CryptoProviderRegistry::Init()
{
    auto conn = NewIpcConnection(ipc::CtxID::CryptoProviderRegistry);
    if (!conn)
    {
        LOG_ERROR << "failed to create ipc connection";
        return core::Result<void>::FromError(conn.Error());
    }

    mHandler = std::make_unique<CryptoProviderRegistryHandler>(std::move(conn).Value());

    // init the cache
    for (size_t i = 0U; i < mCache.size(); ++i)
    {
        mCache[i] = std::make_unique<Mapping>();
    }

    return {};
}

void CryptoProviderRegistry::Deinit()
{
    // manually release all members to avoid crashes on FC deinit
    for (auto& v: mCache)
    {
        v.reset();
    }
    mHandler.reset();
}

core::Result<ipc::crypto_providers::CryptoProviderId>
CryptoProviderRegistry::GetProviderId(const PmrString& iSpecify) const
{
    std::lock_guard<std::mutex> lock{mMutex};
    if (nullptr == mHandler)
    {
        LOG_ERROR << "CryptoProviderRegistry Handler Nullptr";
        return core::Result<ipc::crypto_providers::CryptoProviderId>::FromError(
            CryptoErrc::kUninitializedContext);
    }

    const auto* const it =
        std::find_if(mCache.cbegin(), mCache.cend(), [&iSpecify](auto& v) -> bool {
            return v->ispec == iSpecify;
        });
    if (it != mCache.cend())
    {
        return it->get()->id;
    }

    LOG_DEBUG << "no cached mapping found for" << iSpecify;

    // Send request to find provider id
    auto provider = mHandler->GetProviderId(iSpecify);
    if (!provider)
    {
        LOG_ERROR << "failed to GetProviderId";
        return core::Result<ipc::crypto_providers::CryptoProviderId>::FromError(provider.Error());
    }

    if (mIndex == mCache.size())
    {
        mIndex = 0U;
    }

    mCache[mIndex]->ispec.assign(iSpecify);
    mCache[mIndex]->id = *provider;

    ++mIndex;

    return provider;
}

} // namespace crypto
} // namespace ara
