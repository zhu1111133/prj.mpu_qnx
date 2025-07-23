/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "file_storage.h"

#include "_detail/file_storage_parser.h"
#include "flatc/str_flatcfg_generated.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/vector.h>

using ara::core::InstanceSpecifier;
using ara::core::Optional;
using ara::core::Result;
using ara::core::Span;
using ara::core::StringView;
using ara::core::Vector;
using ara::per::PerErrc;

// anonymous namespace, gives internal linkage to all symbols
namespace
{
/// @brief   Basic struct to group FileStorage members that act as views or spans, in order to decrease class size.
/// @details Reasoning is that these types already have a layer of indirection, so how much damage can one more do.
/// @note    All other members will be stored directly in the FileStorage class.
struct FileStorageInternal
{
    StringView name;
    StringView version;
    InstanceSpecifier specifier = InstanceSpecifier("init");  // not default constructible
    Vector<StringView> uris;
    Vector<config::RedundancyHandling> redundancyHandlingList;
    Vector<config::FileElement> fileElementList;
};

/// @brief Holds immutable internal configuration state for all FileStorages.
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "If modify it, the change in data structure will break the current design.", true);
Vector<FileStorageInternal> s_fsiMutableList {};
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Reference types are not covered by this rule.", false);
const Vector<FileStorageInternal>& s_fsiList { s_fsiMutableList };

}  // namespace

// definitions for declarations from header file
namespace config
{

// RULECHECKER_comment(1, 1, check_max_number_of_called_functions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
FileStorage::FileStorage(const FsMappingT& mFs, Result<void>& resOut) noexcept : Storage {}
{
    using _detail::FileStorageParser;
    using _detail::FileStorageSizes;
    using _detail::Permissions;
    using FsInterfaceT = STRFlatBuffer::PersistencyFileStorageInterface;
    using FsDeploymentT = STRFlatBuffer::PersistencyFileStorage;

    FileStorageInternal fsi {};

    // get name first so we can use it in logging
    auto nameRes { FileStorageParser::parseName(mFs) };
    if (!nameRes.HasValue())
    {
        resOut = Result<void>::FromError(nameRes.Error());
        return;
    }
    fsi.name = nameRes.Value();

    // check deployment is available
    const FsDeploymentT* dFsPtr { mFs.fileStorage() };
    if (dFsPtr == nullptr)
    {
        ARA_PER_LOG_ERROR() << "[fsMapping: " << fsi.name << "] fsMapping has no deployment";
        resOut = Result<void>::FromError(PerErrc::kExtConfigFieldNotSet);
        return;
    }
    const FsDeploymentT& dFs { *dFsPtr };

    // parse r/w permissions and figure out which interface we're using
    auto permsIfacePairRes { FileStorageParser::parsePermissionsAndInterface(mFs, fsi.name) };
    if (!permsIfacePairRes.HasValue())
    {
        resOut = Result<void>::FromError(permsIfacePairRes.Error());
        return;
    }
    m_readable = (permsIfacePairRes->first == Permissions::READ_WRITE) || (permsIfacePairRes->first == Permissions::READ);
    m_writable = (permsIfacePairRes->first == Permissions::READ_WRITE) ||
                 (permsIfacePairRes->first == Permissions::WRITE);
    const FsInterfaceT& iFs { *permsIfacePairRes->second };

    // parse update strategy
    auto updateStrategyRes { FileStorageParser::parseUpdateStrategy(dFs, fsi.name) };
    if (!updateStrategyRes.HasValue())
    {
        resOut = Result<void>::FromError(updateStrategyRes.Error());
        return;
    }
    m_updateStrategy = updateStrategyRes.Value();

    // parse redundancy granularity
    auto redundancyGranularityRes { FileStorageParser::parseRedundancyGranularity(iFs, fsi.name) };
    if (!redundancyGranularityRes.HasValue())
    {
        resOut = Result<void>::FromError(redundancyGranularityRes.Error());
        return;
    }
    m_redundancy = redundancyGranularityRes.Value();

    // parse sizes
    FileStorageSizes sizes { FileStorageParser::parseSizes(iFs, dFs, fsi.name) };
    m_minimumSustainedSize = sizes.minimumSustainedSize;
    m_maximumAllowedSize = sizes.maximumAllowedSize;
    m_maxNumberOfFiles = sizes.maxNumberOfFiles;

    // parse specifier
    auto specifierRes { FileStorageParser::parseSpecifier(fsi.name) };
    if (!specifierRes.HasValue())
    {
        resOut = Result<void>::FromError(specifierRes.Error());
        return;
    }
    fsi.specifier = std::move(specifierRes).Value();

    // parse version
    auto versionRes { FileStorageParser::parseVersion(dFs, fsi.name) };
    if (!versionRes.HasValue())
    {
        resOut = Result<void>::FromError(versionRes.Error());
        return;
    }
    fsi.version = versionRes.Value();

    // parse deployment uris (single uri for now)
    auto urisRes { FileStorageParser::parseDeploymentUris(dFs, fsi.name) };
    if (!urisRes.HasValue())
    {
        resOut = Result<void>::FromError(urisRes.Error());
        return;
    }
    fsi.uris.push_back(urisRes.Value());

    // parse redundancy handling implementations
    auto rhRes { FileStorageParser::parseRedundancyHandlings(dFs, fsi.name) };
    if (!rhRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "[fsMapping: " << fsi.name << "] failed to parse redundancyHandlings";
        resOut = Result<void>::FromError(rhRes.Error());
        return;
    }
    fsi.redundancyHandlingList = std::move(rhRes).Value();

    // parse file elements
    auto filesRes { FileStorageParser::parseFileElements(iFs, dFs, fsi.name) };
    if (!filesRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "[fsMapping: " << fsi.name << "] failed to parse fileElements";
        resOut = Result<void>::FromError(filesRes.Error());
        return;
    }
    fsi.fileElementList = std::move(filesRes).Value();

    // success - save internal and get index
    s_fsiMutableList.emplace_back(std::move(fsi));
    // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
    m_internalIndex = s_fsiList.size() - 1U;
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
    return s_fsiList[m_internalIndex].name;
}

const InstanceSpecifier&
FileStorage::specifier() const noexcept
{
    return s_fsiList[m_internalIndex].specifier;
}

Span<const RedundancyHandling>
FileStorage::redundancyHandlings() const noexcept
{
    return s_fsiList[m_internalIndex].redundancyHandlingList;
}

Optional<RedundancyHandling>
FileStorage::redundancyHandling(RedundancyHandling::Kind kind) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #62781: This initialization has been changed to Braced-initialization {}
    auto isKind { [=](const RedundancyHandling& rh) noexcept -> bool {
        return rh.kind() == kind;
    } };

    // check kind exists
    auto rhs { redundancyHandlings() };
    auto it1 { std::find_if(rhs.begin(), rhs.end(), isKind) };
    bool foundOnce { (it1 != rhs.end()) };

    // check kind doesn't exist twice
    if (foundOnce)
    {
        auto it2 { std::find_if(std::next(it1), rhs.end(), isKind) };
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
    return s_fsiList[m_internalIndex].uris;
}

StringView
FileStorage::version() const noexcept
{
    return s_fsiList[m_internalIndex].version;
}

Span<const FileElement>
FileStorage::fileElements() const noexcept
{
    return s_fsiList[m_internalIndex].fileElementList;
}

Optional<FileElement>
FileStorage::fileElement(StringView fileName) const noexcept
{
    auto begin { s_fsiList[m_internalIndex].fileElementList.begin() };
    auto end { s_fsiList[m_internalIndex].fileElementList.end() };

    auto it { std::find_if(begin, end, [=](const FileElement& fileElement) noexcept -> bool {
        return fileElement.name() == fileName;
    }) };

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
