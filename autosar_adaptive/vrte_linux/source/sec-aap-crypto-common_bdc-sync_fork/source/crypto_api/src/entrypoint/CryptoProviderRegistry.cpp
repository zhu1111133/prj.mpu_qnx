#include "CryptoProviderRegistry.hpp"

#include "CryptoLog.hpp"
#include "CryptoProviderRegistryHandler.hpp"
#include "IpcConnectionHelper.hpp"
#include "entrypoint/CryptoProviderMappingInfoEncoder.hpp"

namespace ara
{
namespace crypto
{

CryptoProviderRegistry::CryptoProviderRegistry(): ICryptoProviderRegistry()
{
    auto res = Init();
    if (!res)
    {
        CLOG_ERROR("Init() failed");
    }
}

core::Result<void> CryptoProviderRegistry::Init()
{
    auto conn = NewIpcConnection(ipc::CtxID::CryptoProviderRegistry);
    if (!conn)
    {
        CLOG_ERROR("failed to create ipc connection");
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    CryptoProviderRegistryHandler h{std::move(conn)};

    auto providers = h.GetProviders();
    if (!providers)
    {
        CLOG_ERROR("failed to GetProviders");
        return core::Result<void>::FromError(providers.Error());
    }

    CLOG_INFO("providers=%s", providers->c_str());

    auto result = cp_mapping_info::Decode(*providers);
    if (!result)
    {
        CLOG_ERROR("failed to decode provider mapping");
        return core::Result<void>::FromError(result.Error());
    }

    mMapping = *result;

    return {};
}

core::Result<ipc::crypto_providers::CryptoProviderId>
CryptoProviderRegistry::GetProviderId(const core::InstanceSpecifier& iSpecify) const
{
    const auto it = mMapping.find(iSpecify);
    if (it == mMapping.end())
    {
        CLOG_ERROR("no mapping found for '%s'", iSpecify.ToString().data());
        return core::Result<ipc::crypto_providers::CryptoProviderId>::FromError(CryptoErrc::kUnknownIdentifier);
    }
    return it->second;
}

} // namespace crypto
} // namespace ara
