/// @copyright  2017-2023 DENSO CORPORATION, Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "CryptoProviderRegistryFactory.hpp"
#include "util/CryptoLog.hpp"
#include <dirent.h>
#include <dlfcn.h>
#include <string>
#include <vector>

namespace svc
{
namespace crypto
{
namespace providers
{
namespace
{
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
const std::string kDefaultProvidersPath = "/opt/vrte/lib/providers";

}

CryptoProviderRegistryFactory::CryptoProviderRegistryFactory() = default;

CryptoProviderRegistry& CryptoProviderRegistryFactory::GetInstance()
{
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static CryptoProviderRegistry instance{};
    return instance;
}

CryptoProviderRegistry::CryptoProviderRegistry():
    m_providerDirectoryTable{},
    m_providersLibPath{kDefaultProvidersPath}
{
}

bool CryptoProviderRegistry::Init(const std::string& providersLibPath)
{
    if (providersLibPath.empty())
    {
        LOG_INFO << "Providers library path is set to default as:" << m_providersLibPath;
    }
    else
    {
        m_providersLibPath.clear();
        (void)m_providersLibPath.assign(providersLibPath);
        LOG_INFO << "Providers library path is newly assigned to:" << m_providersLibPath;
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto providerToIdMapping = config::GetInstance().GetCryptoProviderIdMapping();
    if (!providerToIdMapping)
    {
        LOG_INFO << "Crypto provider to ID mapping is empty";
        return true;
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto providerToIdMap = providerToIdMapping.Value();
    buildProviderRegistry(providerToIdMap);

    return true;
}

void CryptoProviderRegistry::Deinit()
{
    // loop over all loaded providers and call the destructor
    for (auto const& entry: m_providerDirectoryTable)
    {
        entry.second.providerdestructor((entry.second).provider_p);
        (void)dlclose((entry.second).dlhandle);
    }
    m_providerDirectoryTable.clear();
}

const Factory*
CryptoProviderRegistry::GetFactory(ara::crypto::ipc::crypto_providers::CryptoProviderId provider)
{
    // check for return value of static GetFactory interface
    // if nullptr search factory pointer in the dynamically loaded providers
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto* pFactory = providers::GetFactory(provider);
    if ((pFactory == nullptr) && (!m_providerDirectoryTable.empty()))
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto entry =
            m_providerDirectoryTable.find(static_cast<CryptoProviderRegistryIndex>(provider));
        if (entry != m_providerDirectoryTable.end())
        {
            pFactory = entry->second.providerfactory;
        }
    }
    return pFactory;
}

void CryptoProviderRegistry::buildProviderRegistry(const CryptoProviderIdMapping& providerToIdMap)
{
    std::vector<std::string> providers{};
    readProviderDirectory(providers);
    for (auto libraryname: providers)
    {
        loadProviderLibrary(libraryname, providerToIdMap);
    }
}

void CryptoProviderRegistry::readProviderDirectory(std::vector<std::string>& providers) const
{
    DIR* dp{nullptr};
    dp = opendir(m_providersLibPath.c_str());
    if (dp != nullptr)
    {
        struct dirent* entry{nullptr};

        while ((entry = readdir(dp)) != nullptr)
        {
            if (entry->d_name[0] != '.')
            {
                providers.push_back(m_providersLibPath + "/" + std::string(&entry->d_name[0]));
            }
        }
        (void)closedir(dp);
    }
    else
    {
        LOG_DEBUG << "Could not open directory" << m_providersLibPath.c_str()
                  << "to load providers:" << strerror(errno);
    }
    return;
}

void CryptoProviderRegistry::loadProviderLibrary(std::string& providerlib,
                                                 const CryptoProviderIdMapping& providerToIdMap)
{
    LOG_INFO << "Loading provider:" << providerlib;
    const char* dlsymError;
    // clang-format off
    // coverity[alloc_fn:FALSE] -> False positive, handle is the void pointer received from dlopen 
    // coverity[var_assign:FALSE] -> False positive, handle is the void pointer received from dlopen
    void* handle{dlopen(providerlib.c_str(), RTLD_LAZY)};
    // clang-format on
    if (handle == NULL)
    {
        LOG_ERROR << "Failed to dlopen provider lib " << providerlib;
        dlsymError = dlerror();
        if (dlsymError != NULL)
        {
            LOG_ERROR << "Error returned by dlopen: " << dlsymError;
        }
        return;
    }

    static_cast<void>(dlerror()); // clear any existing error

    // clang-format off
    // coverity[returned_null:FALSE] -> False positive, (handle == NULL) condition tested above
    // coverity[var_assigned:FALSE] -> False positive, (handle == NULL) condition tested above
    // RULECHECKER_comment(2, 1, check_reinterpret_cast_extended, "reinterpret_cast needed", true)
    create_t* createProvider{reinterpret_cast<create_t*>(dlsym(handle, "create_provider"))};
    // clang-format on
    dlsymError = dlerror();
    if (dlsymError != NULL)
    {
        LOG_ERROR << "Cannot load symbol create_provider:" << dlsymError;
        (void)dlclose(handle);
        return;
    }

    // clang-format off
    // coverity[returned_null:FALSE] -> False positive, (handle == NULL) condition tested above
    // coverity[var_assigned:FALSE] -> False positive, (handle == NULL) condition tested above
    // RULECHECKER_comment(2, 1, check_reinterpret_cast_extended, "reinterpret_cast needed", true)
    destroy_t* destroyProvider{reinterpret_cast<destroy_t*>(dlsym(handle, "release_provider"))};
    // clang-format on
    dlsymError = dlerror();
    if (dlsymError != nullptr)
    {
        LOG_ERROR << "Cannot load symbol destroy_provider:" << dlsymError;
        (void)dlclose(handle);
        return;
    }

    // create an instance of the class
    // clang-format off
    // coverity[cert_exp34_c_violation:FALSE] -> False positive, (providerP == nullptr) condition tested below
    // coverity[NULL_RETURNS:FALSE] -> False positive, (providerP == nullptr) condition tested below
    IDynamicProvider* providerP{createProvider()};
    // clang-format on
    if (providerP == nullptr)
    {
        LOG_ERROR << "Dynamic Provider nullptr";
        (void)dlclose(handle);
        return;
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto providerName = providerP->GetProviderName();
    if (providerName.empty())
    {
        LOG_ERROR << "Dynamic Provider Name has no value set.";
        // clang-format off
        // coverity[cert_exp34_c_violation:FALSE] -> False positive, (providerP == nullptr) condition tested above
        // coverity[NULL_RETURNS:FALSE] -> False positive, (providerP == nullptr) condition tested above
        destroyProvider(providerP);
        // clang-format on
        (void)dlclose(handle);
        return;
    }
    LOG_INFO << "Loaded Dynamic Provider:" << providerName;

    // Save all information of the loaded provider library
    // clang-format off
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    // coverity[leaked_storage:FALSE] -> #64695: handle is the void pointer received from dlopen
    // coverity[cert_mem52_cpp_violation:FALSE] -> #64693: handle is the void pointer received from dlopen
    const auto it = providerToIdMap.find(providerName.c_str());
    // clang-format on
    if (it != providerToIdMap.end())
    {
        // Save all information of the loaded provider library
        const CryptoProviderRegistryIndex i{providerToIdMap.at(providerName.c_str())};
        providerP->SetProviderId(static_cast<std::uint16_t>(i));
        CryptoProviderRegistryEntry e{
            providerName,
            providerP->GetFactory(),
            destroyProvider,
            providerP,
            handle,
        };
        (void)m_providerDirectoryTable.insert({i, e});
    }
    else
    {
        LOG_INFO << "Dynamic Provider" << providerName << "is not configured";
        // clang-format off
        // coverity[cert_exp34_c_violation:FALSE] -> False positive, (providerP == nullptr) condition tested above
        // coverity[NULL_RETURNS:FALSE] -> False positive, (providerP == nullptr) condition tested above
        destroyProvider(providerP);
        // clang-format on
        (void)dlclose(handle);
        return;
    }
    return;
}

} // namespace providers
} // namespace crypto
} // namespace svc
