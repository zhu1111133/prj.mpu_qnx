#include "CryptoProviderRegistryFactory.hpp"

#include <string>
#include <vector>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace ut
{

bool cryptoProviderRegistryFactoryInitFails = false;

}
} // namespace daemon
} // namespace crypto
} // namespace ara

namespace svc
{
namespace crypto
{
namespace providers
{
CryptoProviderRegistryFactory::CryptoProviderRegistryFactory()
{
}

CryptoProviderRegistry& CryptoProviderRegistryFactory::GetInstance()
{
    static CryptoProviderRegistry instance;
    return instance;
}

CryptoProviderRegistry::CryptoProviderRegistry()
{
}

bool CryptoProviderRegistry::Init(const std::string& providersLibPath)
{
    static_cast<void>(providersLibPath);
    return !ara::crypto::daemon::ut::cryptoProviderRegistryFactoryInitFails;
}

void CryptoProviderRegistry::Deinit()
{
}

const Factory* CryptoProviderRegistry::GetFactory(ara::crypto::ipc::crypto_providers::CryptoProviderId provider)
{
    return nullptr;
}

void CryptoProviderRegistry::buildProviderRegistry(const CryptoProviderIdMapping& providerToIdMap)
{
}

void CryptoProviderRegistry::readProviderDirectory(std::vector<std::string>& providers) const
{
}

void CryptoProviderRegistry::loadProviderLibrary(std::string& providerlib,
                                                 const CryptoProviderIdMapping& providerToIdMap)
{
}

} // namespace daemon
} // namespace crypto
} // namespace ara
