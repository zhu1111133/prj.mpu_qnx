/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_DETAIL_FILE_STORAGE_PARSER_H
#define CONFIG_DETAIL_FILE_STORAGE_PARSER_H

#include "enums_ext.h"

#include "config/file_element.h"
#include "config/redundancy.h"
#include "flatc/str_flatcfg_generated.h"

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>
#include <ara/core/string_view.h>
#include <ara/core/vector.h>

#include <cstdint>
#include <utility>

namespace config
{
namespace _detail
{
/// @brief Helper struct to hold sizes so that they can be parsed together in a single function.
struct FileStorageSizes
{
    std::uint32_t minimumSustainedSize;
    std::uint64_t maximumAllowedSize;
    std::uint32_t maxNumberOfFiles;
};

/// @brief Class with static helper parsing functions for FileStorage fields.
class FileStorageParser
{
private:
    // helper flatbuffers typedefs for storage
    using FsMappingT = STRFlatBuffer::PersistencyPortPrototypeToFileStorageMapping;
    using FsInterfaceT = STRFlatBuffer::PersistencyFileStorageInterface;
    using FsDeploymentT = STRFlatBuffer::PersistencyFileStorage;

    // helper flatbuffers typedefs for element
    using FileInterfaceT = STRFlatBuffer::PersistencyFileElement;
    using FileDeploymentT = STRFlatBuffer::PersistencyFile;

public:
    /// @brief Helper to parse the permissions of the storage and interface to be used.
    /// @post  Pointer will be valid and non-null.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<std::pair<Permissions, const FsInterfaceT*>>
    parsePermissionsAndInterface(const FsMappingT& mFs, ara::core::StringView fsName) noexcept;

    /// @brief Helper to parse and combine interface and deployment update strategy.
    /// @note  Only deployment is considered here since it's always available and takes priority.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<StorageUpdateStrategy>
    parseUpdateStrategy(const FsDeploymentT& dFs, ara::core::StringView fsName) noexcept;

    /// @brief Helper to parse and combine interface and deployment redundancy granularity.
    /// @note  Only interface is considered here since there is no deployment counterpart available.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<RedundancyGranularity>
    parseRedundancyGranularity(const FsInterfaceT& iFs, ara::core::StringView fsName) noexcept;

    /// @brief Helper to parse and combine interface and deployment minimum sustained size.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static FileStorageSizes
    parseSizes(const FsInterfaceT& iFs, const FsDeploymentT& dFs, ara::core::StringView fsName) noexcept;

    /// @brief Helper to parse the name of the storage.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::StringView>
    parseName(const FsMappingT& mFs) noexcept;

    /// @brief Helper to parse the specifier of the storage.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::InstanceSpecifier>
    parseSpecifier(ara::core::StringView fsName) noexcept;

    /// @brief Helper to parse deployment redundancy handling implementations.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::Vector<RedundancyHandling>>
    parseRedundancyHandlings(const FsDeploymentT& dFs, ara::core::StringView fsName) noexcept;

    /// @brief Helper to parse and combine interface and deployment file elements.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::Vector<FileElement>>
    parseFileElements(const FsInterfaceT& iFs, const FsDeploymentT& dFs, ara::core::StringView fsName) noexcept;

    /// @brief Helper to parse deployment uris.
    /// @note  Currently only a single URI is present per storage.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::StringView>
    parseDeploymentUris(const FsDeploymentT& dFs, ara::core::StringView fsName) noexcept;

    /// @brief Helper to parse deployment version.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::StringView>
    parseVersion(const FsDeploymentT& dFs, ara::core::StringView fsName) noexcept;
};

}  // namespace _detail
}  // namespace config

#endif  // CONFIG_DETAIL_FILE_STORAGE_PARSER_H
