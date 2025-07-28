/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config_factory.h"
#include "key_value_storage_parser.h"
#include "validation.h"

#include "utils/environment.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/map.h>
#include <ara/core/string.h>

#include <limits>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized" //SEM: Added to avoid 'may be used uninitialized' error in <regex>
#include <regex>
#pragma GCC diagnostic pop
#include <set>

using ara::core::InstanceSpecifier;
using ara::core::Map;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;
using ara::per::PerErrc;

namespace config
{
namespace _detail
{

Result<std::pair<Permissions, const KeyValueStorageParser::KvsInterfaceT*>>
KeyValueStorageParser::parsePermissionsAndInterface(const KvsMappingT& mKvs, StringView kvsName) noexcept
{
    using RetT = Result<std::pair<Permissions, const KvsInterfaceT*>>;

    // check iref is available
    if (mKvs.iref() == nullptr)
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] kvsMapping has no interface";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }

    // parse permissions by figuring out which interface we're using
    if (mKvs.iref()->providedRequiredInterface() != nullptr)
    {
        ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << "] kvsMapping is readable and writable";
        return {
            {Permissions::READ_WRITE, mKvs.iref()->providedRequiredInterface()}
        };
    }
    else if (mKvs.iref()->requiredInterface() != nullptr)
    {
        ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << "] kvsMapping is read-only";
        return {
            {Permissions::READ, mKvs.iref()->requiredInterface()}
        };
    }
    else if (mKvs.iref()->providedInterface() != nullptr)
    {
        ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << "] kvsMapping is write-only";
        return {
            {Permissions::WRITE, mKvs.iref()->providedInterface()}
        };
    }
    else
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] kvsMapping is neither readable nor writable";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }
}

Result<StorageUpdateStrategy>
KeyValueStorageParser::parseUpdateStrategy(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    using RetT = Result<StorageUpdateStrategy>;

    // parse deployment
    StorageUpdateStrategy deploymentUpdateStrategy;
    switch (dKvs.updateStrategy())
    {
        case STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum::Delete:
            deploymentUpdateStrategy = StorageUpdateStrategy::DELETE;
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", updateStrategy: DELETE] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum::KeepExisting:
            deploymentUpdateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", updateStrategy: KEEP_EXISTING] loaded updateStrategy";
            break;
        default:
            ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName
                                << "] failed to parse deployment updateStrategy value (enum): "
                                << static_cast<int>(dKvs.updateStrategy());
            return RetT::FromError(PerErrc::kExtConfigParsingFailed);
    }

    // success
    return deploymentUpdateStrategy;
}

Result<RedundancyGranularity>
KeyValueStorageParser::parseRedundancyGranularity(const KvsInterfaceT& iKvs, StringView kvsName) noexcept
{
    using RetT = Result<RedundancyGranularity>;

    // parse interface
    RedundancyGranularity interfaceRedundancyGranularity;
    switch (iKvs.redundancy())
    {
        case STRFlatBuffer::PersistencyRedundancyEnum::None:
            interfaceRedundancyGranularity = RedundancyGranularity::NONE;
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName
                               << ", redundancyGranularity: NONE] loaded redundancyGranularity";
            break;
        case STRFlatBuffer::PersistencyRedundancyEnum::Redundant:
            interfaceRedundancyGranularity = RedundancyGranularity::STORAGE_LEVEL;
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName
                               << ", redundancyGranularity: STORAGE_LEVEL] loaded redundancyGranularity";
            break;
        case STRFlatBuffer::PersistencyRedundancyEnum::RedundantPerElement:
            interfaceRedundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName
                               << ", redundancyGranularity: ELEMENT_LEVEL] loaded redundancyGranularity";
            break;
        default:
            ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName
                                << "] failed to parse interface redundancyGranularity value (enum): "
                                << static_cast<int>(iKvs.redundancy());
            return RetT::FromError(PerErrc::kExtConfigParsingFailed);
    }

    // success
    return interfaceRedundancyGranularity;
}

KeyValueStorageSizes
KeyValueStorageParser::parseSizes(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    KeyValueStorageSizes kvss {
        dKvs.minimumSustainedSize(),  // deployment overrides interface
        dKvs.maximumAllowedSize()     // only present in deployment
    };

    ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", minimumSustainedSize: " << kvss.minimumSustainedSize
                       << "] loaded minimumSustainedSize";

    // flatbuffers primitive types default to 0 when not written
    // change max* values to UINT(N)_MAX if they're 0, under the assumption that they were not written with the
    //   intention that there be no limit
    if (kvss.maximumAllowedSize == 0U)
    {
        kvss.maximumAllowedSize = std::numeric_limits<decltype(kvss.maximumAllowedSize)>::max();
        ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", maximumAllowedSize: " << kvss.maximumAllowedSize
                           << "] loaded maximumAllowedSize, value 0 (assumed not set) was changed to UINT64_MAX";
    }
    else
    {
        ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", maximumAllowedSize: " << kvss.maximumAllowedSize
                           << "] loaded maximumAllowedSize";
    }

    // success
    return kvss;
}

Result<StringView>
KeyValueStorageParser::parseName(const KvsMappingT& mKvs) noexcept
{
    using RetT = Result<StringView>;

    // check iref is available
    if (mKvs.iref() == nullptr)
    {
        ARA_PER_LOG_ERROR() << "kvsMapping has no interface";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }

    // check name is available
    const flatbuffers::String* shortNamePtr { mKvs.iref()->port_shortName() };
    if ((shortNamePtr == nullptr) || (shortNamePtr->size() == 0U))
    {
        ARA_PER_LOG_ERROR() << "kvsMapping interface has no portName";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }

    // get name
    StringView name { shortNamePtr->c_str(), shortNamePtr->size() };
    if (name.find("/") != StringView::npos)
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << name << "] kvsMapping portName cannot contain '/' character";
        return RetT::FromError(PerErrc::kExtConfigConstraintFailed);
    }
    else
    {
        return name;
    }
}

Result<InstanceSpecifier>
KeyValueStorageParser::parseSpecifier(StringView kvsName) noexcept
{
    using RetT = Result<InstanceSpecifier>;

    // setup specifier
    String specifier { utils::Environment::processIdentifier() };
    specifier += '/';
    specifier += kvsName;
    auto isRes { InstanceSpecifier::Create(specifier) };
    if (!isRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", specifier: " << specifier
                            << "] kvsMapping has invalid specifier";
        return RetT::FromError(PerErrc::kExtConfigParsingFailed);
    }
    else
    {
        return std::move(isRes).Value();
    }
}

Result<Vector<RedundancyHandling>>
KeyValueStorageParser::parseRedundancyHandlings(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    using RetT = Result<Vector<RedundancyHandling>>;

    Vector<RedundancyHandling> handlings {};

    // parse deployment
    if (dKvs.redundancyHandling() != nullptr)
    {
        // store all implementations
        for (auto&& rh : *dKvs.redundancyHandling())
        {
            // check rh isn't null
            if (rh == nullptr)
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] redundancyHandling is null";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }

            auto handlingRes { ConfigFactory::CreateRedundancyHandling(*rh, kvsName) };
            if (!handlingRes.HasValue())
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] config::RedundancyHandling construction failed";
                return RetT::FromError(handlingRes.Error());
            }
            else
            {
                // we don't really care if the kind isn't available as a string here, it's just for logging
                StringView kind { "???" };
                if (rh->kind() != nullptr)
                {
                    kind = StringView { rh->kind()->c_str(), rh->kind()->size() };
                }
                ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", redundancyHandling: " << kind
                                   << "] loaded redundancyHandling";
                handlings.push_back(handlingRes.Value());
            }
        }
    }

    // success
    ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << "] " << handlings.size() << '/' << handlings.size()
                       << " redundancyHandlings loaded";
    return handlings;
}

// RULECHECKER_comment(3, 5, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", true);
// RULECHECKER_comment(2, 5, check_max_instructions, "Functionality can be separated into 2 logical units(2 functions).", true)
/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<Vector<DataElement>>
KeyValueStorageParser::parseDataElements(const KvsPortT& pKvs,
                                         const KvsInterfaceT& iKvs,
                                         const KvsDeploymentT& dKvs,
                                         StringView kvsName) noexcept
{
    using RetT = Result<Vector<DataElement>>;

    // all keys
    std::set<StringView> dataElementKeys {};

    // make map of keys to key-value pair deployment configurations so that we can search stuff easily
    Map<StringView, const DataDeploymentT*> dDataMap {};
    if (dKvs.keyValuePair() != nullptr)
    {
        for (auto&& dData : *dKvs.keyValuePair())
        {
            // check data is not null
            if (dData == nullptr)
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] deployment dataElement is null";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }

            // check key is available
            if ((dData->shortName() == nullptr) || (dData->shortName()->size() == 0U))
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] no key in deployment dataElement";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }
            StringView dKey { dData->shortName()->c_str(), dData->shortName()->size() };

            // check key is not duplicate, and save it if it's not
            if (!dDataMap.insert({ dKey, dData }).second)
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName
                                    << "] multiple deployment dataElements with the same key exist: " << dKey;
                return RetT::FromError(PerErrc::kExtConfigAmbiguous);
            }
            static_cast<void>(dataElementKeys.insert(dKey));
        }
    }

    // make map of keys to key-value pair interface configurations so that we can search stuff easily
    Map<StringView, const DataInterfaceT*> iDataMap {};
    if (iKvs.dataElement() != nullptr)
    {
        for (auto&& iData : *iKvs.dataElement())
        {
            // check data is not null
            if (iData == nullptr)
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] interface dataElement is null";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }

            // check key is available
            if ((iData->shortName() == nullptr) || (iData->shortName()->size() == 0U))
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] no key in interface dataElement";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }
            StringView iKey { iData->shortName()->c_str(), iData->shortName()->size() };

            // check key is not duplicate, and save it if it's not
            if (!iDataMap.insert({ iKey, iData }).second)
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName
                                    << "] multiple interface dataElements with the same key exist: " << iKey;
                return RetT::FromError(PerErrc::kExtConfigAmbiguous);
            }
            static_cast<void>(dataElementKeys.insert(iKey));
        }
    }

    // make map of keys to key-value pair required com spec configurations so that we can search stuff easily
    Map<StringView, const DataRequiredComSpecT*> rcsDataMap {};
    if (pKvs.requiredComSpec() != nullptr)
    {
        for (auto&& rcs : *pKvs.requiredComSpec())
        {
            // check rcs is not null
            if (rcs == nullptr)
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] requiredComSpec is null";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }

            // check interface element is available
            if (rcs->dataElement() == nullptr)
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] no dataElement in requiredComSpec";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }

            // check key is available
            if ((rcs->dataElement()->shortName() == nullptr) || (rcs->dataElement()->shortName()->size() == 0U))
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName
                                    << "] no key in interface dataElement referenced by requiredComSpec";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }
            StringView iKey { rcs->dataElement()->shortName()->c_str(), rcs->dataElement()->shortName()->size() };

            // check key is not duplicate (multiple dataElements having the same requiredComSpec)
            if (!rcsDataMap.insert({ iKey, rcs }).second)
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << " dataElement: " << iKey
                                    << "] multiple requiredComSpecs used by the same dataElement";
                return RetT::FromError(PerErrc::kExtConfigAmbiguous);
            }
            static_cast<void>(dataElementKeys.insert(iKey));
        }
    }

    // check that all interface elements in rcsDataMap are also in iDataMap
    for (auto&& rcsKeyData : rcsDataMap)
    {
        if (iDataMap.count(rcsKeyData.first) == 0U)
        {
            ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << rcsKeyData.first
                                << "] dataElement present in requiredComSpec not present in interface";
            return RetT::FromError(PerErrc::kExtConfigInconsistent);
        }
    }

    // create all data elements
    Vector<DataElement> dataElements {};
    for (StringView key : dataElementKeys)
    {
        // get configuration iterators
        auto rcsIt { rcsDataMap.find(key) };
        auto iIt { iDataMap.find(key) };
        auto dIt { dDataMap.find(key) };

        // get configuration pointers
        const DataRequiredComSpecT* rcsData { ((rcsIt == rcsDataMap.end()) ? nullptr : rcsIt->second) };
        const DataInterfaceT* iData { ((iIt == iDataMap.end()) ? nullptr : iIt->second) };
        const DataDeploymentT* dData { ((dIt == dDataMap.end()) ? nullptr : dIt->second) };

        // create data element and check result
        auto dataElementRes { ConfigFactory::CreateDataElement(rcsData, iData, dData, kvsName) };
        if (!dataElementRes.HasValue())
        {
            ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << key
                                << "] config::DataElement construction failed";
            return RetT::FromError(dataElementRes.Error());
        }
        else
        {
            dataElements.push_back(dataElementRes.Value());
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", dataElement: " << key << "] loaded dataElement";
        }
    }

    // success
    ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << "] " << dataElements.size() << '/' << dataElements.size()
                       << " dataElements loaded";
    return dataElements;
}

Result<StringView>
// coverity[autosar_cpp14_a15_5_2_violation] The design of the program does not raise the std::terminate exception.
// coverity[autosar_cpp14_a15_5_3_violation] The design of the program does not raise the std::terminate exception.
// coverity[exn_spec_violation] No try-catch is required because the design of the program does not raise exceptions.
KeyValueStorageParser::parseDeploymentUris(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    using RetT = Result<StringView>;

    // parse uris if available
    const flatbuffers::String* uriPtr { dKvs.uri() };
    if ((uriPtr != nullptr) && (uriPtr->size() != 0U))
    {
        // coverity[cert_exp34_c_violation] Because nullptr is never returned by design.
        // coverity[dereference] Because nullptr is never returned by design.
        StringView uri { dKvs.uri()->c_str(), dKvs.uri()->size() };
        if (Validation::isUriStringValid(uri))
        {
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", deploymentUri: " << uri << "] loaded deploymentUri";
        }
        else
        {
            ARA_PER_LOG_WARN() << "ATTENTION! THIS PRE VALIDATION WARNING WILL BECOME AN ERROR WITH NEXT MAJOR "
                               << "RELEASE: [kvsMapping: " << kvsName << ", deploymentUri: " << uri << "] deploymentUri "
                               << "validation error";
        }

        // remove the scheme from the uriString, so the uriString will contain the path only
        const ara::core::StringView schemeSeparator { "://" };
        auto schemeEndPos { uri.find(schemeSeparator) };
        if (schemeEndPos != ara::core::StringView::npos)
        {
            // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
            uri = uri.substr(schemeEndPos + schemeSeparator.size());
        }

        return uri;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] no deploymentUris found";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }
}

Result<StringView>
// coverity[autosar_cpp14_a15_5_2_violation] The design of the program does not raise the std::terminate exception.
// coverity[autosar_cpp14_a15_5_3_violation] The design of the program does not raise the std::terminate exception.
// coverity[exn_spec_violation] No try-catch is required because the design of the program does not raise exceptions.
KeyValueStorageParser::parseVersion(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    using RetT = Result<StringView>;

    // parse version
    if ((dKvs.version() != nullptr) && (dKvs.version()->size() != 0U))
    {
        StringView version { dKvs.version()->c_str(), dKvs.version()->size() };

        // pattern directly from AUTOSAR AP TPS Manifest
        // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Because it is a standard C++ class and it cannot add constexpr to a constructor.", true);
        static const std::regex versionPattern {
            R"((0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)(-((0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*)(\.(0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?(\+([0-9a-zA-Z-]+(\.[0-9a-zA-Z-]+)*))?)"
        };

        // check match
        if (std::regex_match(version.begin(), version.end(), versionPattern))
        {
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", version: " << version << "] loaded version";
            return version;
        }
        else
        {
            ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", version: " << version
                                << "] version does not match expected pattern from AUTOSAR AP TPS Manifest";
            return RetT::FromError(PerErrc::kExtConfigParsingFailed);
        }
    }
    // fallback to default version
    else
    {
        StringView version { "1.0.0-0" };
        ARA_PER_LOG_WARN() << "[kvsMapping: " << kvsName << ", version: " << version
                           << "] no version found, falling back to default value";
        return version;
    }
}

}  // namespace _detail
}  // namespace config
