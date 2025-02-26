/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config_factory.h"
#include "file_storage_parser.h"
#include "validation.h"

#include "utils/environment.h"
#include "utils/logging.h"
#include "utils/pmr.h"
#include "utils/global_constants.h"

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
using ara::core::StringView;
using ara::core::Vector;
using ara::per::PerErrc;

namespace config
{
namespace _detail
{

Result<std::pair<Permissions, const FileStorageParser::FsInterfaceT*>>
FileStorageParser::parsePermissionsAndInterface(const FsMappingT& mFs, StringView fsName) noexcept
{
    using RetT = Result<std::pair<Permissions, const FsInterfaceT*>>;

    // check iref is available
    if (mFs.iref() == nullptr)
    {
        ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] fsMapping has no interface";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }

    // parse permissions by figuring out which interface we're using
    if (mFs.iref()->providedRequiredInterface() != nullptr)
    {
        ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << "] fsMapping is readable and writable";
        return {
            {Permissions::READ_WRITE, mFs.iref()->providedRequiredInterface()}
        };
    }
    else if (mFs.iref()->requiredInterface() != nullptr)
    {
        ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << "] fsMapping is read-only";
        return {
            {Permissions::READ, mFs.iref()->requiredInterface()}
        };
    }
    else if (mFs.iref()->providedInterface() != nullptr)
    {
        ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << "] fsMapping is write-only";
        return {
            {Permissions::WRITE, mFs.iref()->providedInterface()}
        };
    }
    else
    {
        ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] fsMapping is neither readable nor writable";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }
}

Result<StorageUpdateStrategy>
FileStorageParser::parseUpdateStrategy(const FsDeploymentT& dFs, StringView fsName) noexcept
{
    using RetT = Result<StorageUpdateStrategy>;

    // parse deployment
    StorageUpdateStrategy deploymentUpdateStrategy;
    switch (dFs.updateStrategy())
    {
        case STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum::Delete:
            deploymentUpdateStrategy = StorageUpdateStrategy::DELETE;
            ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", updateStrategy: DELETE] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum::KeepExisting:
            deploymentUpdateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
            ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", updateStrategy: KEEP_EXISTING] loaded updateStrategy";
            break;
        default:
            ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName
                                << "] failed to parse deployment updateStrategy value (enum): "
                                << static_cast<int>(dFs.updateStrategy());
            return RetT::FromError(PerErrc::kExtConfigParsingFailed);
    }

    // success
    return deploymentUpdateStrategy;
}

Result<RedundancyGranularity>
FileStorageParser::parseRedundancyGranularity(const FsInterfaceT& iFs, StringView fsName) noexcept
{
    using RetT = Result<RedundancyGranularity>;

    // parse interface
    RedundancyGranularity interfaceRedundancyGranularity;
    switch (iFs.redundancy())
    {
        case STRFlatBuffer::PersistencyRedundancyEnum::None:
            interfaceRedundancyGranularity = RedundancyGranularity::NONE;
            ARA_PER_LOG_INFO() << "[fsMapping: " << fsName
                               << ", redundancyGranularity: NONE] loaded redundancyGranularity";
            break;
        case STRFlatBuffer::PersistencyRedundancyEnum::Redundant:
            interfaceRedundancyGranularity = RedundancyGranularity::STORAGE_LEVEL;
            ARA_PER_LOG_INFO() << "[fsMapping: " << fsName
                               << ", redundancyGranularity: STORAGE_LEVEL] loaded redundancyGranularity";
            break;
        case STRFlatBuffer::PersistencyRedundancyEnum::RedundantPerElement:
            interfaceRedundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
            ARA_PER_LOG_INFO() << "[fsMapping: " << fsName
                               << ", redundancyGranularity: ELEMENT_LEVEL] loaded redundancyGranularity";
            break;
        default:
            ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName
                                << "] failed to parse interface redundancyGranularity value (enum): "
                                << static_cast<int>(iFs.redundancy());
            return RetT::FromError(PerErrc::kExtConfigParsingFailed);
    }

    // success
    return interfaceRedundancyGranularity;
}

FileStorageSizes
FileStorageParser::parseSizes(const FsInterfaceT& iFs, const FsDeploymentT& dFs, StringView fsName) noexcept
{
    FileStorageSizes fss {
        dFs.minimumSustainedSize(),  // deployment overrides interface
        dFs.maximumAllowedSize(),    // only present in deployment
        iFs.maxNumberOfFiles()       // only present in interface
    };

    ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", minimumSustainedSize: " << fss.minimumSustainedSize
                       << "] loaded minimumSustainedSize";

    // flatbuffers primitive types default to 0 when not written
    // change max* values to UINT(N)_MAX if they're 0, under the assumption that they were not written with the
    //   intention that there be no limit
    if (fss.maximumAllowedSize == 0U)
    {
        fss.maximumAllowedSize = std::numeric_limits<decltype(fss.maximumAllowedSize)>::max();
        ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", maximumAllowedSize: " << fss.maximumAllowedSize
                           << "] loaded maximumAllowedSize, value 0 (assumed not set) was changed to UINT64_MAX";
    }
    else
    {
        ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", maximumAllowedSize: " << fss.maximumAllowedSize
                           << "] loaded maximumAllowedSize";
    }
    if (fss.maxNumberOfFiles == 0U)
    {
        fss.maxNumberOfFiles = std::numeric_limits<decltype(fss.maxNumberOfFiles)>::max();
        ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", maxNumberOfFiles: " << fss.maxNumberOfFiles
                           << "] loaded maxNumberOfFiles, value 0 (assumed not set) was changed to UINT32_MAX";
    }
    else
    {
        ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", maxNumberOfFiles: " << fss.maxNumberOfFiles
                           << "] loaded MaxNumberOfFiles";
    }

    // success
    return fss;
}

Result<StringView>
FileStorageParser::parseName(const FsMappingT& mFs) noexcept
{
    using RetT = Result<StringView>;

    // check iref is available
    if (mFs.iref() == nullptr)
    {
        ARA_PER_LOG_ERROR() << "fsMapping has no interface";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }

    // check name is available
    const flatbuffers::String* shortNamePtr { mFs.iref()->port_shortName() };
    if ((shortNamePtr == nullptr) || (shortNamePtr->size() == 0U))
    {
        ARA_PER_LOG_ERROR() << "fsMapping interface has no portName";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }

    // get name
    StringView name { shortNamePtr->c_str(), shortNamePtr->size() };
    if (name.find("/") != StringView::npos)
    {
        ARA_PER_LOG_ERROR() << "[fsMapping: " << name << "] fsMapping portName cannot contain '/' character";
        return RetT::FromError(PerErrc::kExtConfigConstraintFailed);
    }
    else
    {
        return name;
    }
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: INSTANCE_SPECIFIER_MAX
Result<InstanceSpecifier>
FileStorageParser::parseSpecifier(StringView fsName) noexcept
{
    using RetT = Result<InstanceSpecifier>;

    // setup specifier
    utils::pmr::String specifier { utils::Environment::processIdentifier(), GLOBAL_MEM::get().get_memory_resource()};
    specifier += '/';
    specifier += fsName;
    auto isRes { InstanceSpecifier::Create(specifier) };
    if (!isRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << ", specifier: " << specifier
                            << "] fsMapping has invalid specifier";
        return RetT::FromError(PerErrc::kExtConfigParsingFailed);
    }
    else
    {
        return std::move(isRes).Value();
    }
}

Result<Vector<RedundancyHandling>>
FileStorageParser::parseRedundancyHandlings(const FsDeploymentT& dFs, StringView fsName) noexcept
{
    using RetT = Result<Vector<RedundancyHandling>>;

    Vector<RedundancyHandling> handlings {};

    // parse deployment
    if (dFs.redundancyHandling() != nullptr)
    {
        // store all implementations
        for (auto&& rh : *dFs.redundancyHandling())
        {
            // check rh isn't null
            if (rh == nullptr)
            {
                ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] redundancyHandling is null";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }

            auto handlingRes { ConfigFactory::CreateRedundancyHandling(*rh, fsName) };
            if (!handlingRes.HasValue())
            {
                ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] config::RedundancyHandling construction failed";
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
                ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", redundancyHandling: " << kind
                                   << "] loaded redundancyHandling";
                handlings.push_back(handlingRes.Value());
            }
        }
    }

    // success
    ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << "] " << handlings.size() << '/' << handlings.size()
                       << " redundancyHandlings loaded";
    return handlings;
}

Result<Vector<FileElement>>
FileStorageParser::parseFileElements(const FsInterfaceT& iFs, const FsDeploymentT& dFs, StringView fsName) noexcept
{
    using RetT = Result<Vector<FileElement>>;

    // all names
    std::set<StringView> fileElementNames {};

    // make map of file names to file deployment configurations so that we can search stuff easily
    Map<StringView, const FileDeploymentT*> dFileMap {};
    if (dFs.file() != nullptr)
    {
        for (auto&& dFile : *dFs.file())
        {
            // check file is not null
            if (dFile == nullptr)
            {
                ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] deployment fileElement is null";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }

            // check name is available
            if (dFile->fileName() == nullptr || dFile->fileName()->size() == 0U)
            {
                ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] no name in deployment fileElement";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }
            StringView dName { dFile->fileName()->c_str(), dFile->fileName()->size() };

            // check name is not duplicate, and save it if it's not
            if (!dFileMap.insert({ dName, dFile }).second)
            {
                ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName
                                    << "] multiple deployment fileElements with the same name exist: " << dName;
                return RetT::FromError(PerErrc::kExtConfigAmbiguous);
            }
            static_cast<void>(fileElementNames.insert(dName));
        }
    }

    // make map of file names to file interface configurations so that we can search stuff easily
    Map<StringView, const FileInterfaceT*> iFileMap {};
    if (iFs.fileElement() != nullptr)
    {
        for (auto&& iFile : *iFs.fileElement())
        {
            // check file is not null
            if (iFile == nullptr)
            {
                ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] interface fileElement is null";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }

            // check name is available
            if (iFile->fileName() == nullptr || iFile->fileName()->size() == 0U)
            {
                ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] no name in interface fileElement";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }
            StringView iName { iFile->fileName()->c_str(), iFile->fileName()->size() };

            // check name is not duplicate, and save it if it's not
            if (!iFileMap.insert({ iName, iFile }).second)
            {
                ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName
                                    << "] multiple interface fileElements with the same name exist: " << iName;
                return RetT::FromError(PerErrc::kExtConfigAmbiguous);
            }
            static_cast<void>(fileElementNames.insert(iName));
        }
    }

    // create all file elements
    Vector<FileElement> fileElements {};
    for (StringView name : fileElementNames)
    {
        // get configuration iterators
        auto iIt { iFileMap.find(name) };
        auto dIt { dFileMap.find(name) };

        // get configuration pointers
        const FileInterfaceT* iFile { ((iIt == iFileMap.end()) ? nullptr : iIt->second) };
        const FileDeploymentT* dFile { ((dIt == dFileMap.end()) ? nullptr : dIt->second) };

        // create file element and check result
        auto fileElementRes { ConfigFactory::CreateFileElement(iFile, dFile, fsName) };
        if (!fileElementRes.HasValue())
        {
            ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << ", fileElement: " << name
                                << "] config::FileElement construction failed";
            return RetT::FromError(fileElementRes.Error());
        }
        else
        {
            fileElements.push_back(fileElementRes.Value());
            ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", fileElement: " << name << "] loaded fileElement";
        }
    }

    // success
    ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << "] " << fileElements.size() << '/' << fileElements.size()
                       << " fileElements loaded";
    return fileElements;
}

Result<StringView>
FileStorageParser::parseDeploymentUris(const FsDeploymentT& dFs, StringView fsName) noexcept
{
    using RetT = Result<StringView>;

    // parse uris if available
    if ((dFs.uri() != nullptr) && (dFs.uri()->size() != 0U))
    {
        StringView uri { dFs.uri()->c_str(), dFs.uri()->size() };
        if (Validation::isUriStringValid(uri))
        {
            ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", deploymentUri: " << uri << "] loaded deploymentUri";
        }
        else
        {
            ARA_PER_LOG_WARN() << "ATTENTION! THIS PRE VALIDATION WARNING WILL BECOME AN ERROR WITH NEXT MAJOR "
                               << "RELEASE: [fsMapping: " << fsName << ", deploymentUri: " << uri << "] deploymentUri "
                               << "validation error";
        }

        // remove the scheme from the uriString, so the uriString will contain the path only
        const ara::core::StringView schemeSeparator { "://" };
        // coverity[cert_exp34_c_violation] Because nullptr is never returned by design.
        // coverity[dereference] Because nullptr is never returned by design.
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
        ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << "] no deploymentUris found";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }
}

Result<StringView>
// coverity[autosar_cpp14_a15_5_2_violation] The design of the program does not raise the std::terminate exception.
// coverity[autosar_cpp14_a15_5_3_violation] The design of the program does not raise the std::terminate exception.
// coverity[exn_spec_violation] No try-catch is required because the design of the program does not raise exceptions.
FileStorageParser::parseVersion(const FsDeploymentT& dFs, StringView fsName) noexcept
{
    using RetT = Result<StringView>;

    // parse version
    if ((dFs.version() != nullptr) && (dFs.version()->size() != 0U))
    {
        StringView version { dFs.version()->c_str(), dFs.version()->size() };

        // pattern directly from AUTOSAR AP TPS Manifest
        // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Because it is a standard C++ class and it cannot add constexpr to a constructor.", true);
        static const std::regex versionPattern {
            R"((0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)(-((0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*)(\.(0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?(\+([0-9a-zA-Z-]+(\.[0-9a-zA-Z-]+)*))?)"
        };

        // check match
        if (std::regex_match(version.begin(), version.end(), versionPattern))
        {
            ARA_PER_LOG_INFO() << "[fsMapping: " << fsName << ", version: " << version << "] loaded version";
            return version;
        }
        else
        {
            ARA_PER_LOG_ERROR() << "[fsMapping: " << fsName << ", version: " << version
                                << "] version does not match expected pattern from AUTOSAR AP TPS Manifest";
            return RetT::FromError(PerErrc::kExtConfigParsingFailed);
        }
    }
    // fallback to default version
    else
    {
        StringView version { "1.0.0-0" };
        ARA_PER_LOG_WARN() << "[fsMapping: " << fsName << ", version: " << version
                           << "] no version found, falling back to default value";
        return version;
    }
}

}  // namespace _detail
}  // namespace config
