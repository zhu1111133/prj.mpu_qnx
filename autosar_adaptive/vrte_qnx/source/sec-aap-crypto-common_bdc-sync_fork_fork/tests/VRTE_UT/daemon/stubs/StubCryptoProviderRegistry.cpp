#include "MockCryptoProviderRegistry.hpp"
#include "providers/CryptoProviderRegistryFactory.hpp"
#include <string>
#include <vector>

namespace svc
{
namespace crypto
{
namespace providers
{
namespace test
{
MockCryptoProviderRegistry* MockCryptoProviderRegistry::mPtr = nullptr;
}

CryptoProviderRegistryFactory::CryptoProviderRegistryFactory()
{
}

CryptoProviderRegistry& CryptoProviderRegistryFactory::GetInstance()
{
    static test::MockCryptoProviderRegistry instance;
    return instance;
}

CryptoProviderRegistry::CryptoProviderRegistry()
{
}

const Factory*
CryptoProviderRegistry::GetFactory(ara::crypto::ipc::crypto_providers::CryptoProviderId provider)
{
    return test::MockCryptoProviderRegistry::mPtr->GetFactory(provider);
}

} // namespace providers
} // namespace crypto
} // namespace svc
