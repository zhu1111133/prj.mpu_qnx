/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "file_storage.h"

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

using FsMappingT = STRFlatBuffer::PersistencyPortPrototypeToFileStorageMapping;
using FsInterfaceT = STRFlatBuffer::PersistencyFileStorageInterface;
using FsDeploymentT = STRFlatBuffer::PersistencyFileStorage;

using FileInterfaceT = STRFlatBuffer::PersistencyFileElement;
using FileDeploymentT = STRFlatBuffer::PersistencyFile;

// anonymous namespace, gives internal linkage to all symbols
namespace
{
/// @brief   Basic struct to group FileStorage members that act as views or spans, in order to decrease class size.
/// @details Reasoning is that these types already have a layer of indirection, so how much damage can one more do.
/// @note    All other members will be stored directly in the FileStorage class.
struct FileStorageInternalContainer
{
    StringView name = "";
    StringView version = "";
    InstanceSpecifier specifier = InstanceSpecifier("init");
    Vector<StringView> uris;
    Vector<config::RedundancyHandling> redundancyHandlings;
    Vector<config::FileElement> fileElementsList;
};

}  // namespace

// define internal helper
namespace config
{
/// @brief   Class that Redundancy and FileElement classes can friend it so our functions can construct them.
/// @details Holds the parsed file storages' internals from the configuration.
class FileStorageInternal
{
public:
    /// @brief Constructs empty instance with no storages.
    FileStorageInternal() noexcept = default;

    /// @brief   Parses a file storage from the configuration and stores a FileStorageInternalContainer (fsc) object.
    /// @note    On error, the instance is not mutated.
    /// @returns Index of fsc object created in fscList().
    Result<std::size_t>
    parseAndStoreFileStorage(const FsMappingT& mFs, const FsInterfaceT& iFs, const FsDeploymentT& dFs) noexcept
    {
        // return type
        using RetT = Result<std::size_t>;

        // internal container for storage we're parsing
        FileStorageInternalContainer fsc;

        // port_shortName is guaranteed to exist because we check for it in Config
        fsc.name = StringView { mFs.iref()->port_shortName()->c_str(), mFs.iref()->port_shortName()->size() };
        if (fsc.name.find("/") != StringView::npos)
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsc.name
                           << "] fsMapping portName cannot contain '/' character";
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
        specifier += fsc.name;
        auto isRes = InstanceSpecifier::Create(specifier);
        if (!isRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsc.name << ", specifier: " << specifier
                           << "] fsMapping has invalid InstanceSpecifier";
            return RetT::FromError(PerErrc::kExtInternal);
        }
        fsc.specifier = std::move(isRes).Value();

        // parse version
        if (dFs.version() != nullptr && dFs.version()->size() != 0U)
        {
            // pattern directly from AUTOSAR AP TPS Manifest
            static const std::regex versionPattern(
                R"((0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)(-((0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*)(\.(0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?(\+([0-9a-zA-Z-]+(\.[0-9a-zA-Z-]+)*))?)");
            fsc.version = StringView { dFs.version()->c_str(), dFs.version()->size() };
            if (std::regex_match(fsc.version.begin(), fsc.version.end(), versionPattern))
            {
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsc.name << ", version: " << fsc.version
                              << "] loaded version";
            }
            else
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsc.name << ", version: " << fsc.version
                               << "] version does not match expected pattern from AUTOSAR AP TPS Manifest";
                return RetT::FromError(PerErrc::kExtInternal);
            }
        }
        else
        {
            fsc.version = "1.0.0-0";
            Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsc.name << ", version: " << fsc.version
                          << "] no version found, falling back to default value";
        }

        // parse deployment uris
        if (dFs.uri() != nullptr && dFs.uri()->size() != 0U)
        {
            StringView uri { dFs.uri()->c_str(), dFs.uri()->size() };
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsc.name << ", deploymentUri: " << uri
                          << "] loaded deploymentUri";
            fsc.uris.push_back(uri);
        }
        else
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsc.name << "] no deploymentUris found";
            return RetT::FromError(PerErrc::kExtInternal);
        }

        // parse redundancy handling implementations
        auto rhRes = parseRedundancyHandlings(dFs, fsc.name);
        if (!rhRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsc.name
                           << "] failed to parse redundancyHandlings";
            return RetT::FromError(rhRes.Error());
        }
        fsc.redundancyHandlings = std::move(rhRes).Value();

        // parse file elements
        auto filesRes = parseFileElements(iFs, dFs, fsc.name);
        if (!filesRes.HasValue())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsc.name << "] failed to parse fileElements";
            return RetT::FromError(filesRes.Error());
        }
        fsc.fileElementsList = std::move(filesRes).Value();

        // success - return index
        m_fscList.emplace_back(std::move(fsc));
        return m_fscList.size() - 1U;
    }

    /// @brief List of FileStorageInternalContainer (fsc) objects corresponding to FileStorage objects created.
    Span<const FileStorageInternalContainer>
    fscList() const noexcept
    {
        return m_fscList;
    }

private:
    /// @brief Helper to parse deployment redundancy handling implementations.
    static Result<Vector<RedundancyHandling>>
    parseRedundancyHandlings(const FsDeploymentT& dFs, StringView fsName) noexcept
    {
        using RetT = Result<Vector<RedundancyHandling>>;

        Vector<RedundancyHandling> handlings;

        // parse deployment, overriding interface
        if (dFs.redundancyHandling() != nullptr)
        {
            // store all implementations
            for (auto&& rh : *dFs.redundancyHandling())
            {
                Result<void> res;
                RedundancyHandling handling(*rh, fsName, &res);
                if (!res.HasValue())
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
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
                    Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                                  << ", redundancyHandling: " << kind << "] loaded redundancyHandling";
                    handlings.push_back(handling);
                }
            }
        }

        // success
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << "] " << handlings.size() << '/'
                      << handlings.size() << " redundancyHandlings loaded";
        return handlings;
    }

    /// @brief   Helper to parse and combine interface and deployment file elements.
    static Result<Vector<FileElement>>
    parseFileElements(const FsInterfaceT& iFs, const FsDeploymentT& dFs, StringView fsName) noexcept
    {
        using RetT = Result<Vector<FileElement>>;

        // all names
        Set<StringView> fileElementNames;

        // make map of file names to file deployment configurations so that we can search stuff easily
        Map<StringView, const FileDeploymentT*> dFileMap;
        if (dFs.file() != nullptr)
        {
            for (auto&& dFile : *dFs.file())
            {
                // check name is available
                if (dFile->fileName() == nullptr || dFile->fileName()->size() == 0U)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                                   << "] no name in deployment fileElement";
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                StringView dName { dFile->fileName()->c_str(), dFile->fileName()->size() };

                // check name is not duplicate
                if (!dFileMap.insert({ dName, dFile }).second)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                                   << "] multiple deployment fileElements with the same name exist: " << dName;
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                static_cast<void>(fileElementNames.insert(dName));
            }
        }

        // make map of file names to file interface configurations so that we can search stuff easily
        Map<StringView, const FileInterfaceT*> iFileMap;
        if (iFs.fileElement() != nullptr)
        {
            for (auto&& iFile : *iFs.fileElement())
            {
                // check name is available
                if (iFile->fileName() == nullptr || iFile->fileName()->size() == 0U)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                                   << "] no name in interface fileElement";
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                StringView iName { iFile->fileName()->c_str(), iFile->fileName()->size() };

                // check name is not duplicate
                if (!iFileMap.insert({ iName, iFile }).second)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                                   << "] multiple interface fileElements with the same name exist: " << iName;
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                static_cast<void>(fileElementNames.insert(iName));
            }
        }

        // create all file elements
        Vector<FileElement> fileElements;
        for (StringView name : fileElementNames)
        {
            // get configuration iterators
            auto iIt = iFileMap.find(name);
            auto dIt = dFileMap.find(name);

            // get configuration pointers
            const FileInterfaceT* iFile = ((iIt == iFileMap.end()) ? nullptr : iIt->second);
            const FileDeploymentT* dFile = ((dIt == dFileMap.end()) ? nullptr : dIt->second);

            // create file element
            Result<void> res;
            FileElement file(iFile, dFile, fsName, &res);

            // check result
            if (!res.HasValue())
            {
                Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << name
                               << "] config::FileElement construction failed";
                return RetT::FromError(res.Error());
            }
            else
            {
                fileElements.push_back(file);
                Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << ", fileElement: " << name
                              << "] loaded fileElement";
            }
        }

        // success
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << "] " << fileElements.size() << '/'
                      << fileElements.size() << " fileElements loaded";
        return fileElements;
    }

    // data members
    Vector<FileStorageInternalContainer> m_fscList;
};

}  // namespace config

// anonymous namespace, gives internal linkage to all symbols
namespace
{
/// @brief Holds internal configuration state for all FileStorages.
config::FileStorageInternal s_fileStorages;

/// @brief Helper to parse and combine interface and deployment update strategies.
Result<config::StorageUpdateStrategy>
parseUpdateStrategy(const FsDeploymentT& dFs, StringView fsName) noexcept
{
    using RetT = Result<config::StorageUpdateStrategy>;

    // parse interface (read combine section below for more information)
    // static_cast<void>(iFs);

    // parse deployment
    config::StorageUpdateStrategy deploymentUpdateStrategy;
    switch (dFs.updateStrategy())
    {
        case STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum_Delete:
            deploymentUpdateStrategy = config::StorageUpdateStrategy::DELETE;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                          << ", updateStrategy: DELETE] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum_KeepExisting:
            deploymentUpdateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                          << ", updateStrategy: KEEP_EXISTING] loaded updateStrategy";
            break;
        default:
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                           << "] failed to parse deployment updateStrategy value (enum): "
                           << static_cast<int>(dFs.updateStrategy());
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
parseRedundancyGranularity(const FsInterfaceT& iFs, StringView fsName) noexcept
{
    using RetT = Result<config::RedundancyGranularity>;

    // parse deployment
    config::RedundancyGranularity interfaceRedundancyGranularity;
    switch (iFs.redundancy())
    {
        case STRFlatBuffer::PersistencyRedundancyEnum_None:
            interfaceRedundancyGranularity = config::RedundancyGranularity::NONE;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                          << ", redundancyGranularity: NONE] loaded redundancyGranularity";
            break;
        case STRFlatBuffer::PersistencyRedundancyEnum_Redundant:
            interfaceRedundancyGranularity = config::RedundancyGranularity::STORAGE_LEVEL;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                          << ", redundancyGranularity: STORAGE_LEVEL] loaded redundancyGranularity";
            break;
        case STRFlatBuffer::PersistencyRedundancyEnum_RedundantPerElement:
            interfaceRedundancyGranularity = config::RedundancyGranularity::ELEMENT_LEVEL;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                          << ", redundancyGranularity: ELEMENT_LEVEL] loaded redundancyGranularity";
            break;
        default:
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                           << "] failed to parse interface redundancyGranularity value (enum): "
                           << static_cast<int>(iFs.redundancy());
            return RetT::FromError(PerErrc::kExtInternal);
    }

    // success
    return interfaceRedundancyGranularity;
}

}  // namespace

// definitions for declarations from header file
namespace config
{

FileStorage::FileStorage(const FsMappingT& mFs, Result<void>* resOut) noexcept
{
    // port_shortName is guaranteed to exist because we check for it in Config
    StringView fsName = StringView { mFs.iref()->port_shortName()->c_str(), mFs.iref()->port_shortName()->size() };

    // check deployment is available
    if (mFs.fileStorage() == nullptr)
    {
        Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                       << "] fsMapping has no deployment information";
        *resOut = Result<void>::FromError(PerErrc::kExtInternal);
        return;
    }
    const FsDeploymentT* dFs = mFs.fileStorage();

    // parse r/w permissions (and figure out which interface we're using)
    const FsInterfaceT* iFs;
    if (mFs.iref()->providedRequiredInterface() != nullptr)
    {
        m_readable = true;
        m_writable = true;
        iFs = mFs.iref()->providedRequiredInterface();
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << "] fsMapping is readable and writable";
    }
    else if (mFs.iref()->requiredInterface() != nullptr)
    {
        m_readable = true;
        m_writable = false;
        iFs = mFs.iref()->requiredInterface();
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << "] fsMapping is read-only";
    }
    else if (mFs.iref()->providedInterface() != nullptr)
    {
        m_readable = false;
        m_writable = true;
        iFs = mFs.iref()->providedInterface();
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName << "] fsMapping is write-only";
    }
    else
    {
        Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                       << "] fsMapping is neither readable nor writable";
        *resOut = Result<void>::FromError(PerErrc::kExtInternal);
        return;
    }

    // parse update strategy
    auto updateStrategyRes = parseUpdateStrategy(*dFs, fsName);
    if (!updateStrategyRes.HasValue())
    {
        *resOut = Result<void>::FromError(updateStrategyRes.Error());
        return;
    }
    m_updateStrategy = updateStrategyRes.Value();

    // parse redundancy granularity
    auto redundancyGranularityRes = parseRedundancyGranularity(*iFs, fsName);
    if (!redundancyGranularityRes.HasValue())
    {
        *resOut = Result<void>::FromError(redundancyGranularityRes.Error());
        return;
    }
    m_redundancy = redundancyGranularityRes.Value();

    // parse sizes
    m_minimumSustainedSize = dFs->minimumSustainedSize();  // deployment overrides interface
    m_maximumAllowedSize = dFs->maximumAllowedSize();      // only present in deployment
    m_maxNumberOfFiles = iFs->maxNumberOfFiles();          // only present in interface

    // the max sizes default to 0 if not provided, change 0 -> max value (assume 0 means it wasn't set)
    Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                  << ", minimumSustainedSize: " << m_minimumSustainedSize << "] loaded minimumSustainedSize";
    if (m_maximumAllowedSize == 0U)
    {
        m_maximumAllowedSize = std::numeric_limits<decltype(m_maximumAllowedSize)>::max();
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                      << ", maximumAllowedSize: " << m_maximumAllowedSize
                      << "] loaded maximumAllowedSize, value 0 (assumed not set) was changed to UINT64_MAX";
    }
    else
    {
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                      << ", maximumAllowedSize: " << m_maximumAllowedSize << "] loaded maximumAllowedSize";
    }
    if (m_maxNumberOfFiles == 0U)
    {
        m_maxNumberOfFiles = std::numeric_limits<decltype(m_maxNumberOfFiles)>::max();
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                      << ", maxNumberOfFiles: " << m_maxNumberOfFiles
                      << "] loaded maxNumberOfFiles, value 0 (assumed not set) was changed to UINT32_MAX";
    }
    else
    {
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [fsMapping: " << fsName
                      << ", maxNumberOfFiles: " << m_maxNumberOfFiles << "] loaded MaxNumberOfFiles";
    }

    // parse internal container
    auto containerRes = s_fileStorages.parseAndStoreFileStorage(mFs, *iFs, *dFs);
    if (!containerRes.HasValue())
    {
        *resOut = Result<void>::FromError(containerRes.Error());
    }
    m_internalIndex = containerRes.Value();
}

bool
FileStorage::readable() const noexcept
{
    return m_readable;
}

bool
FileStorage::writable() const noexcept
{
    return m_writable;
}

StorageUpdateStrategy
FileStorage::updateStrategy() const noexcept
{
    return m_updateStrategy;
}

RedundancyGranularity
FileStorage::redundancy() const noexcept
{
    return m_redundancy;
}

std::uint64_t
FileStorage::maximumAllowedSize() const noexcept
{
    return m_maximumAllowedSize;
}

std::uint32_t
FileStorage::minimumSustainedSize() const noexcept
{
    return m_minimumSustainedSize;
}

std::uint32_t
FileStorage::maxNumberOfFiles() const noexcept
{
    return m_maxNumberOfFiles;
}

StringView
FileStorage::name() const noexcept
{
    return s_fileStorages.fscList()[m_internalIndex].name;
}

const InstanceSpecifier&
FileStorage::specifier() const noexcept
{
    return s_fileStorages.fscList()[m_internalIndex].specifier;
}

Span<const RedundancyHandling>
FileStorage::redundancyHandlings() const noexcept
{
    return s_fileStorages.fscList()[m_internalIndex].redundancyHandlings;
}

Optional<RedundancyHandling>
FileStorage::redundancyHandling(RedundancyHandling::Kind kind) const noexcept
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
FileStorage::deploymentUris() const noexcept
{
    return s_fileStorages.fscList()[m_internalIndex].uris;
}

StringView
FileStorage::version() const noexcept
{
    return s_fileStorages.fscList()[m_internalIndex].version;
}

Span<const FileElement>
FileStorage::fileElements() const noexcept
{
    return s_fileStorages.fscList()[m_internalIndex].fileElementsList;
}

Optional<FileElement>
FileStorage::fileElement(StringView fileName) const noexcept
{
    auto begin = s_fileStorages.fscList()[m_internalIndex].fileElementsList.begin();
    auto end = s_fileStorages.fscList()[m_internalIndex].fileElementsList.end();

    auto it = std::find_if(begin, end, [=](const FileElement& fileElement) noexcept -> bool {
        return fileElement.name() == fileName;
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
