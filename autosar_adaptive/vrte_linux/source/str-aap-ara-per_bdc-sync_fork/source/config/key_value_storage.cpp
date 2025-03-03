/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "key_value_storage.h"

#include "flatc/str_flatcfg_generated.h"
#include "utils/execution_client.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/map.h>
#include <ara/core/optional.h>
#include <ara/core/result.h>
#include <ara/core/set.h>
#include <ara/core/span.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/core/vector.h>

#include <algorithm>
#include <iterator>
#include <limits>
#include <regex>

using ara::core::InstanceSpecifier;
using ara::core::Map;
using ara::core::Optional;
using ara::core::Result;
using ara::core::Set;
using ara::core::Span;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;
using ara::per::PerErrc;
using utils::Log;

using PortT = STRFlatBuffer::PersistencyPortPrototype;
using KvsMappingT = STRFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping;
using KvsInterfaceT = STRFlatBuffer::PersistencyKeyValueStorageInterface;
using KvsDeploymentT = STRFlatBuffer::PersistencyKeyValueStorage;

using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
using DataInterfaceT = STRFlatBuffer::PersistencyDataElement;
using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

// anonymous namespace, gives internal linkage to all symbols
namespace
{
/// @brief   Basic struct to group KeyValueStorage members that act as views or spans, in order to decrease class size.
/// @details Reasoning is that these types already have a layer of indirection, so how much damage can one more do.
/// @note    All other members will be stored directly in the KeyValueStorage class.
struct KeyValueStorageInternalContainer
{
    StringView name = "";
    StringView version = "";
    InstanceSpecifier specifier = InstanceSpecifier("init");
    Vector<StringView> uris;
    Vector<config::RedundancyHandling> redundancyHandlings;
    Vector<config::DataElement> dataElementsList;
};

}  // namespace

// define internal helper
namespace config
{
/// @brief   Class that Redundancy and DataElement classes can friend it so our functions can construct them.
/// @details Holds the parsed key-value storages' internals from the configuration.
class KeyValueStorageInternal
{
public:
    /// @brief Constructs empty instance with no storages.
    KeyValueStorageInternal() noexcept = default;

    /// @brief   Parses a key-value storage from the configuration and stores a KeyValueInternalContainer (kvsc).
    /// @note    On error, the instance is not mutated.
    /// @returns Index of kvsc object created in kvscList().
    Result<std::size_t>
    parseAndStoreKeyValueStorage(const KvsMappingT& mKvs, const KvsInterfaceT& iKvs, const KvsDeploymentT& dKvs) noexcept
    {
        // return type
        using RetT = Result<std::size_t>;

        // internal container for storage we're parsing
        KeyValueStorageInternalContainer kvsc;

        // port_shortName is guaranteed to exist because we check for it in Config
        kvsc.name = StringView { mKvs.iref()->port_shortName()->c_str(), mKvs.iref()->port_shortName()->size() };
        if (kvsc.name.find("/") != StringView::npos)
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsc.name
                           << "] kvsMapping portName cannot contain '/' character";
            return RetT::FromError(PerErrc::kExtInternal);
        }

        // get process name for specifier
        String specifier;
        {
            auto exec = utils::make_ExecutionClientExt();
            if (exec == nullptr)
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " nullptr from ExecutionClientExt construction";
                return RetT::FromError(PerErrc::kExtInternal);
            }
            specifier = exec->GetProcessIdentifier();
            if (specifier.empty())
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " current process name is empty";
                return RetT::FromError(PerErrc::kExtInternal);
            }
        }

        // finish setting up instance specifier
        specifier += '/';
        specifier += kvsc.name;
        auto isRes = InstanceSpecifier::Create(specifier);
        if (!isRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsc.name << ", specifier: " << specifier
                           << "] kvsMapping has invalid InstanceSpecifier";
            return RetT::FromError(PerErrc::kExtInternal);
        }
        kvsc.specifier = std::move(isRes).Value();

        // check port is available
        if (mKvs.iref()->port() == nullptr)
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsc.name << "] kvsMapping has no port";
            return RetT::FromError(PerErrc::kExtInternal);
        }
        const PortT& port = *mKvs.iref()->port();

        // parse version
        if (dKvs.version() != nullptr && dKvs.version()->size() != 0U)
        {
            // pattern directly from AUTOSAR AP TPS Manifest
            static const std::regex versionPattern(
                R"((0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)(-((0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*)(\.(0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?(\+([0-9a-zA-Z-]+(\.[0-9a-zA-Z-]+)*))?)");
            kvsc.version = StringView { dKvs.version()->c_str(), dKvs.version()->size() };
            if (std::regex_match(kvsc.version.begin(), kvsc.version.end(), versionPattern))
            {
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsc.name
                              << ", version: " << kvsc.version << "] loaded version";
            }
            else
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsc.name
                               << ", version: " << kvsc.version
                               << "] version does not match expected pattern from AUTOSAR AP TPS Manifest";
                return RetT::FromError(PerErrc::kExtInternal);
            }
        }
        else
        {
            kvsc.version = "1.0.0-0";
            Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsc.name << ", version: " << kvsc.version
                          << "] no version found, falling back to default value";
        }

        // parse deployment uris
        if (dKvs.uri() != nullptr && dKvs.uri()->size() != 0U)
        {
            // until R22-06 URI was configured with prefix, e.g. "service:db:csv:/opt/vrte/share/demo/str-aap-ara-per/dbfiles/test.csv"
            // to stay backward compatible we have to ignore characters before 1st '/'
            StringView uri { dKvs.uri()->c_str(), dKvs.uri()->size() };
            auto firstSlashPos = uri.find("/");
            if (firstSlashPos == StringView::npos || firstSlashPos == 0U)
            {
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsc.name << ", deploymentUri: " << uri
                              << "] loaded deploymentUri";
            }
            else
            {
                StringView ignoredPrefix = uri.substr(0U, firstSlashPos);
                uri = uri.substr(firstSlashPos);
                Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsc.name << ", deploymentUri: " << uri
                              << "] loaded deploymentUri, ignored scheme prefix: " << ignoredPrefix;
            }
            kvsc.uris.push_back(uri);
        }
        else
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsc.name << "] no deploymentUris found";
            return RetT::FromError(PerErrc::kExtInternal);
        }

        // parse redundancy handling implementations
        auto rhRes = parseRedundancyHandlings(dKvs, kvsc.name);
        if (!rhRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsc.name
                           << "] failed to parse redundancyHandlings";
            return RetT::FromError(rhRes.Error());
        }
        kvsc.redundancyHandlings = std::move(rhRes).Value();

        // parse data elements
        auto dataElementsRes = parseDataElements(port, iKvs, dKvs, kvsc.name);
        if (!dataElementsRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsc.name
                           << "] failed to parse dataElements";
            return RetT::FromError(dataElementsRes.Error());
        }
        kvsc.dataElementsList = std::move(dataElementsRes).Value();

        // success - return index
        m_kvscList.emplace_back(std::move(kvsc));
        return m_kvscList.size() - 1U;
    }

    /// @brief List of KeyValueStorageInternalContainer (kvsc) objects corresponding to KeyValueStorage objects created.
    Span<const KeyValueStorageInternalContainer>
    kvscList() const noexcept
    {
        return m_kvscList;
    }

private:
    /// @brief Helper to parse deployment redundancy handling implementations.
    static Result<Vector<RedundancyHandling>>
    parseRedundancyHandlings(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
    {
        using RetT = Result<Vector<RedundancyHandling>>;

        Vector<RedundancyHandling> handlings;

        // parse deployment, overriding interface
        if (dKvs.redundancyHandling() != nullptr)
        {
            // store all implementations
            for (auto&& rh : *dKvs.redundancyHandling())
            {
                Result<void> res;
                RedundancyHandling handling(*rh, kvsName, &res);
                if (!res.HasValue())
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                                   << "] config::RedundancyHandling construction failed";
                    return RetT::FromError(res.Error());
                }
                else
                {
                    StringView kind { "???" };
                    if (rh->kind() != nullptr)
                    {
                        kind = rh->kind()->c_str();
                    }
                    Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                                  << ", redundancyHandling: " << kind << "] loaded redundancyHandling";
                    handlings.push_back(handling);
                }
            }
        }

        // success
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << "] " << handlings.size() << '/'
                      << handlings.size() << " redundancyHandlings loaded";
        return handlings;
    }

    /// @brief   Helper to parse and combine interface and deployment data elements.
    static Result<Vector<DataElement>>
    parseDataElements(const PortT& port, const KvsInterfaceT& iKvs, const KvsDeploymentT& dKvs, StringView kvsName) noexcept
    {
        using RetT = Result<Vector<DataElement>>;

        // all keys
        Set<StringView> dataElementKeys;

        // make map of keys to key-value pair deployment configurations so that we can search stuff easily
        Map<StringView, const DataDeploymentT*> dDataMap;
        if (dKvs.keyValuePair() != nullptr)
        {
            for (auto&& dData : *dKvs.keyValuePair())
            {
                // check key is available
                if (dData->shortName() == nullptr || dData->shortName()->size() == 0U)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                                   << "] no key in deployment dataElement";
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                StringView dKey { dData->shortName()->c_str(), dData->shortName()->size() };

                // check key is not duplicate
                if (!dDataMap.insert({ dKey, dData }).second)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                                   << "] multiple deployment dataElements with the same key exist: " << dKey;
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                static_cast<void>(dataElementKeys.insert(dKey));
            }
        }

        // make map of keys to key-value pair interface configurations so that we can search stuff easily
        Map<StringView, const DataInterfaceT*> iDataMap;
        if (iKvs.dataElement() != nullptr)
        {
            for (auto&& iData : *iKvs.dataElement())
            {
                // check key is available
                if (iData->shortName() == nullptr || iData->shortName()->size() == 0U)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                                   << "] no key in interface dataElement";
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                StringView iKey { iData->shortName()->c_str(), iData->shortName()->size() };

                // check key is not duplicate
                if (!iDataMap.insert({ iKey, iData }).second)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                                   << "] multiple interface dataElements with the same key exist: " << iKey;
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                static_cast<void>(dataElementKeys.insert(iKey));
            }
        }

        // make map of keys to required com specs so that we can search stuff easily
        Map<StringView, const DataRequiredComSpecT*> rcsDataMap;
        if (port.requiredComSpec() != nullptr)
        {
            for (auto&& rcs : *port.requiredComSpec())
            {
                // check interface element is available
                if (rcs->dataElement() == nullptr)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                                   << "] no dataElement in requiredComSpec";
                    return RetT::FromError(PerErrc::kExtInternal);
                }

                // check key is available
                if (rcs->dataElement()->shortName() == nullptr || rcs->dataElement()->shortName()->size() == 0U)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                                   << "] no key in interface dataElement referenced by requiredComSpec";
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                StringView iKey { rcs->dataElement()->shortName()->c_str(), rcs->dataElement()->shortName()->size() };

                // check key is not duplicate (multiple dataElements having the same requiredComSpec)
                if (!rcsDataMap.insert({ iKey, rcs }).second)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << " dataElement: " << iKey
                                   << "] multiple requiredComSpecs used by the same dataElement";
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                static_cast<void>(dataElementKeys.insert(iKey));
            }
        }

        // check that all interface elements in rcsDataMap are also in iDataMap
        for (auto&& rcsKeyData : rcsDataMap)
        {
            if (iDataMap.count(rcsKeyData.first) == 0U)
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                               << ", dataElement: " << rcsKeyData.first
                               << "] dataElement present in requiredComSpec not present in interface";
                return RetT::FromError(PerErrc::kExtInternal);
            }
        }

        // create all data elements
        Vector<DataElement> dataElements;
        for (StringView key : dataElementKeys)
        {
            // get configuration iterators
            auto rcsIt = rcsDataMap.find(key);
            auto iIt = iDataMap.find(key);
            auto dIt = dDataMap.find(key);

            // get configuration pointers
            const DataRequiredComSpecT* rcsData = ((rcsIt == rcsDataMap.end()) ? nullptr : rcsIt->second);
            const DataInterfaceT* iData = ((iIt == iDataMap.end()) ? nullptr : iIt->second);
            const DataDeploymentT* dData = ((dIt == dDataMap.end()) ? nullptr : dIt->second);

            // create data element
            Result<void> res;
            DataElement data(rcsData, iData, dData, kvsName, &res);

            // check result
            if (!res.HasValue())
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                               << "] config::DataElement construction failed";
                return RetT::FromError(res.Error());
            }
            else
            {
                dataElements.push_back(data);
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                              << "] loaded dataElement";
            }
        }

        // success
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << "] " << dataElements.size() << '/'
                      << dataElements.size() << " dataElements loaded";
        return dataElements;
    }

    // data members
    Vector<KeyValueStorageInternalContainer> m_kvscList;
};

}  // namespace config

// anonymous namespace, gives internal linkage to all symbols
namespace
{
//// @brief Holds internal configuration state for all KeyValueStorages.
config::KeyValueStorageInternal s_keyValueStorages;

/// @brief Helper to parse and combine interface and deployment update strategies.
Result<config::StorageUpdateStrategy>
parseUpdateStrategy(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    using RetT = Result<config::StorageUpdateStrategy>;

    // parse interface (read combine section below for more information)
    // static_cast<void>(iKvs);

    // parse deployment
    config::StorageUpdateStrategy deploymentUpdateStrategy;
    switch (dKvs.updateStrategy())
    {
        case STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum_Delete:
            deploymentUpdateStrategy = config::StorageUpdateStrategy::DELETE;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                          << ", updateStrategy: DELETE] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum_KeepExisting:
            deploymentUpdateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                          << ", updateStrategy: KEEP_EXISTING] loaded updateStrategy";
            break;
        default:
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                           << "] failed to parse deployment updateStrategy value (enum): "
                           << static_cast<int>(dKvs.updateStrategy());
            return RetT::FromError(PerErrc::kExtInternal);
    }

    // combine values
    // Normally we would take the interface value if deployment didn't exist, otherwise we would keep deployment.
    // Unfortunately with FlatBuffers, there is no way for us to detect if an enum value was not set, because it might
    // have been set with a default value, causing it to just not be written.
    // For all intents and purposes, the deployment value is always available, so we just always use that.
    return deploymentUpdateStrategy;
}

/// @brief Helper to parse interface redundancy granularity (no deployment counterpart).
Result<config::RedundancyGranularity>
parseRedundancyGranularity(const KvsInterfaceT& iKvs, StringView kvsName) noexcept
{
    using RetT = Result<config::RedundancyGranularity>;

    // parse interface
    config::RedundancyGranularity interfaceRedundancyGranularity;
    switch (iKvs.redundancy())
    {
        case STRFlatBuffer::PersistencyRedundancyEnum_None:
            interfaceRedundancyGranularity = config::RedundancyGranularity::NONE;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                          << ", redundancyGranularity: NONE] loaded redundancyGranularity";
            break;
        case STRFlatBuffer::PersistencyRedundancyEnum_Redundant:
            interfaceRedundancyGranularity = config::RedundancyGranularity::STORAGE_LEVEL;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                          << ", redundancyGranularity: STORAGE_LEVEL] loaded redundancyGranularity";
            break;
        case STRFlatBuffer::PersistencyRedundancyEnum_RedundantPerElement:
            interfaceRedundancyGranularity = config::RedundancyGranularity::ELEMENT_LEVEL;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                          << ", redundancyGranularity: ELEMENT_LEVEL] loaded redundancyGranularity";
            break;
        default:
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                           << "] failed to parse interface redundancyGranularity value (enum): "
                           << static_cast<int>(iKvs.redundancy());
            return RetT::FromError(PerErrc::kExtInternal);
    }

    // success
    return interfaceRedundancyGranularity;
}

}  // namespace

// definitions for declarations from header file
namespace config
{

KeyValueStorage::KeyValueStorage(const KvsMappingT& mKvs, Result<void>* resOut) noexcept
{
    // port_shortName is guaranteed to exist because we check for it in Config
    StringView kvsName { mKvs.iref()->port_shortName()->c_str(), mKvs.iref()->port_shortName()->size() };

    // check deployment is available
    if (mKvs.keyValueStorage() == nullptr)
    {
        Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                       << "] kvsMapping has no deployment information";
        *resOut = Result<void>::FromError(PerErrc::kExtInternal);
        return;
    }
    const KvsDeploymentT* dKvs = mKvs.keyValueStorage();

    // parse r/w permissions (and figure out which interface we're using)
    const KvsInterfaceT* iKvs;
    if (mKvs.iref()->providedRequiredInterface() != nullptr)
    {
        m_readable = true;
        m_writable = true;
        iKvs = mKvs.iref()->providedRequiredInterface();
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                      << "] kvsMapping is readable and writeable";
    }
    else if (mKvs.iref()->requiredInterface() != nullptr)
    {
        m_readable = true;
        m_writable = false;
        iKvs = mKvs.iref()->requiredInterface();
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << "] kvsMapping is read-only";
    }
    else if (mKvs.iref()->providedInterface() != nullptr)
    {
        m_readable = false;
        m_writable = true;
        iKvs = mKvs.iref()->providedInterface();
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << "] kvsMapping is write-only";
    }
    else
    {
        Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                       << "] kvsMapping is neither readable nor writable";
        *resOut = Result<void>::FromError(PerErrc::kExtInternal);
        return;
    }

    // parse update strategy
    auto updateStrategyRes = parseUpdateStrategy(*dKvs, kvsName);
    if (!updateStrategyRes.HasValue())
    {
        *resOut = Result<void>::FromError(updateStrategyRes.Error());
        return;
    }
    m_updateStrategy = updateStrategyRes.Value();

    // parse redundancy granularity
    auto redundancyGranularityRes = parseRedundancyGranularity(*iKvs, kvsName);
    if (!redundancyGranularityRes.HasValue())
    {
        *resOut = Result<void>::FromError(redundancyGranularityRes.Error());
        return;
    }
    m_redundancy = redundancyGranularityRes.Value();

    // parse sizes
    m_minimumSustainedSize = dKvs->minimumSustainedSize();  // deployment overrides interface
    m_maximumAllowedSize = dKvs->maximumAllowedSize();      // only present in deployment

    // the max sizes default to 0 if not provided, change 0 -> max value (assume 0 means it wasn't set)
    Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                  << ", minimumSustainedSize: " << m_minimumSustainedSize << "] loaded minimumSustainedSize";
    if (m_maximumAllowedSize == 0U)
    {
        m_maximumAllowedSize = std::numeric_limits<decltype(m_maximumAllowedSize)>::max();
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                      << ", maximumAllowedSize: " << m_maximumAllowedSize
                      << "] loaded maximumAllowedSize, value 0 (assumed not set) was changed to UINT64_MAX";
    }
    else
    {
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                      << ", maximumAllowedSize: " << m_maximumAllowedSize << "] loaded maximumAllowedSize";
    }

    // parse internal container
    auto containerRes = s_keyValueStorages.parseAndStoreKeyValueStorage(mKvs, *iKvs, *dKvs);
    if (!containerRes.HasValue())
    {
        *resOut = Result<void>::FromError(containerRes.Error());
    }
    m_internalIndex = containerRes.Value();
}

bool
KeyValueStorage::readable() const noexcept
{
    return m_readable;
}

bool
KeyValueStorage::writable() const noexcept
{
    return m_writable;
}

StorageUpdateStrategy
KeyValueStorage::updateStrategy() const noexcept
{
    return m_updateStrategy;
}

RedundancyGranularity
KeyValueStorage::redundancy() const noexcept
{
    return m_redundancy;
}

std::uint64_t
KeyValueStorage::maximumAllowedSize() const noexcept
{
    return m_maximumAllowedSize;
}

std::uint32_t
KeyValueStorage::minimumSustainedSize() const noexcept
{
    return m_minimumSustainedSize;
}

StringView
KeyValueStorage::name() const noexcept
{
    return s_keyValueStorages.kvscList()[m_internalIndex].name;
}

const InstanceSpecifier&
KeyValueStorage::specifier() const noexcept
{
    return s_keyValueStorages.kvscList()[m_internalIndex].specifier;
}

Span<const RedundancyHandling>
KeyValueStorage::redundancyHandlings() const noexcept
{
    return s_keyValueStorages.kvscList()[m_internalIndex].redundancyHandlings;
}

Optional<RedundancyHandling>
KeyValueStorage::redundancyHandling(RedundancyHandling::Kind kind) const noexcept
{
    auto isKind = [=](const RedundancyHandling& rh) noexcept -> bool {
        return rh.kind() == kind;
    };

    // check kind exists
    auto rhs = redundancyHandlings();
    auto it1 = std::find_if(rhs.begin(), rhs.end(), isKind);
    bool foundOnce = (it1 != rhs.end());

    // check kind doesn't exist twice
    if (foundOnce)
    {
        auto it2 = std::find_if(std::next(it1), rhs.end(), isKind);
        foundOnce = (it2 == rhs.end());
    }

    if (foundOnce)
    {
        return *it1;
    }
    else
    {
        return ara::core::nullopt;
    }
}

Span<const StringView>
KeyValueStorage::deploymentUris() const noexcept
{
    return s_keyValueStorages.kvscList()[m_internalIndex].uris;
}

StringView
KeyValueStorage::version() const noexcept
{
    return s_keyValueStorages.kvscList()[m_internalIndex].version;
}

Span<const DataElement>
KeyValueStorage::dataElements() const noexcept
{
    return s_keyValueStorages.kvscList()[m_internalIndex].dataElementsList;
}

Optional<DataElement>
KeyValueStorage::dataElement(StringView keyName) const noexcept
{
    auto begin = s_keyValueStorages.kvscList()[m_internalIndex].dataElementsList.begin();
    auto end = s_keyValueStorages.kvscList()[m_internalIndex].dataElementsList.end();

    auto it = std::find_if(begin, end, [=](const DataElement& dataElement) noexcept -> bool {
        return dataElement.key() == keyName;
    });

    if (it != end)
    {
        return *it;
    }
    else
    {
        return ara::core::nullopt;
    }
}

}  // namespace config
