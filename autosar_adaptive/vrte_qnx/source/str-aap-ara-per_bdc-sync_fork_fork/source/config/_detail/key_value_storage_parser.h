/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_DETAIL_KEY_VALUE_STORAGE_PARSER_H
#define CONFIG_DETAIL_KEY_VALUE_STORAGE_PARSER_H

#include "enums_ext.h"

#include "config/data_element.h"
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
struct KeyValueStorageSizes
{
    std::uint32_t minimumSustainedSize;
    std::uint64_t maximumAllowedSize;
};

/// @brief Class with static helper parsing functions for KeyValueStorage fields.
class KeyValueStorageParser
{
private:
    // helper flatbuffers typedefs for storage
    using KvsMappingT = STRFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping;
    using KvsPortT = STRFlatBuffer::PersistencyPortPrototype;
    using KvsInterfaceT = STRFlatBuffer::PersistencyKeyValueStorageInterface;
    using KvsDeploymentT = STRFlatBuffer::PersistencyKeyValueStorage;

    // helper flatbuffers typedefs for element
    using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
    using DataInterfaceT = STRFlatBuffer::PersistencyDataElement;
    using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

public:
    /// @brief Helper to parse the permissions of the storage and interface to be used.
    /// @post  Pointer will be valid and non-null.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<std::pair<Permissions, const KvsInterfaceT*>>
    parsePermissionsAndInterface(const KvsMappingT& mKvs, ara::core::StringView kvsName) noexcept;

    /// @brief Helper to parse and combine interface and deployment update strategy.
    /// @note  Only deployment is considered here since it's always available and takes priority.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<StorageUpdateStrategy>
    parseUpdateStrategy(const KvsDeploymentT& dKvs, ara::core::StringView kvsName) noexcept;

    /// @brief Helper to parse and combine interface and deployment redundancy granularity.
    /// @note  Only interface is considered here since there is no deployment counterpart available.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<RedundancyGranularity>
    parseRedundancyGranularity(const KvsInterfaceT& iKvs, ara::core::StringView kvsName) noexcept;

    /// @brief Helper to parse and combine interface and deployment minimum sustained size.
    /// @note  Only deployment is considered here since it's always available and takes priority.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static KeyValueStorageSizes
    parseSizes(const KvsDeploymentT& dKvs, ara::core::StringView kvsName) noexcept;

    /// @brief Helper to parse the name of the storage.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::StringView>
    parseName(const KvsMappingT& mKvs) noexcept;

    /// @brief Helper to parse the specifier of the storage.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::InstanceSpecifier>
    parseSpecifier(ara::core::StringView kvsName) noexcept;

    /// @brief Helper to parse deployment redundancy handling implementations.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::Vector<RedundancyHandling>>
    parseRedundancyHandlings(const KvsDeploymentT& dKvs, ara::core::StringView kvsName) noexcept;

    /// @brief Helper to parse and combine interface and deployment data elements.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::Vector<DataElement>>
    parseDataElements(const KvsPortT& pKvs,
                      const KvsInterfaceT& iKvs,
                      const KvsDeploymentT& dKvs,
                      ara::core::StringView kvsName) noexcept;

    /// @brief Helper to parse deployment uris.
    /// @note  Currently only a single URI is present per storage.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::StringView>
    parseDeploymentUris(const KvsDeploymentT& dKvs, ara::core::StringView kvsName) noexcept;

    /// @brief Helper to parse deployment version.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::StringView>
    parseVersion(const KvsDeploymentT& dKvs, ara::core::StringView kvsName) noexcept;
};

}  // namespace _detail
}  // namespace config

#endif  // CONFIG_DETAIL_KEY_VALUE_STORAGE_PARSER_H
