/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTOPROVIDERREGISTRYFACTORY_HPP
#define CRYPTOPROVIDERREGISTRYFACTORY_HPP

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/vector.h"
#include "Entrypoint.hpp"
#include "IDynamicProvider.hpp"
#include "IpcCommonTypes.hpp"
#include "config/ConfigFactory.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{

using CryptoProviderIdMapping =
    ara::core::Map<ara::core::String, ara::crypto::ipc::crypto_providers::CryptoProviderId>;

/// @brief CryptoProviderRegistry class has methods to return the Factory Intance of static and
/// dynamically loadable crypto provider
/// @details Returns Null if it can't find the provider instance
class CryptoProviderRegistry
{
public:
    CryptoProviderRegistry();
    virtual ~CryptoProviderRegistry() = default;

    const Factory* GetFactory(ara::crypto::ipc::crypto_providers::CryptoProviderId provider);
    bool Init(const std::string& providersLibPath);
    void Deinit();

private:
    void buildProviderRegistry(const CryptoProviderIdMapping& providerToIdMap);
    void readProviderDirectory(std::vector<std::string>& providers) const;
    void loadProviderLibrary(std::string& providerlib,
                             const CryptoProviderIdMapping& providerToIdMap);

    using CryptoProviderRegistryIndex = uint16_t;
    using CryptoProviderRegistryEntry = struct
    {
        const std::string providername;
        Factory* providerfactory;
        destroy_t* providerdestructor;
        IDynamicProvider* provider_p;
        void* dlhandle;
    };
    ara::core::Map<CryptoProviderRegistryIndex, CryptoProviderRegistryEntry>
        m_providerDirectoryTable;
    std::string m_providersLibPath;
};

class CryptoProviderRegistryFactory
{
public:
    static CryptoProviderRegistry& GetInstance();

private:
    CryptoProviderRegistryFactory();
};

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
