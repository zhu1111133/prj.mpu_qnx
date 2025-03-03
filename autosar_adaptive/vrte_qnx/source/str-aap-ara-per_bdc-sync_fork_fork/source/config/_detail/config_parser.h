/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_DETAIL_CONFIG_PARSER_H
#define CONFIG_DETAIL_CONFIG_PARSER_H

#include "config/file_storage.h"
#include "config/key_value_storage.h"
#include "flatc/str_flatcfg_generated.h"

#include <ara/core/map.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/core/vector.h>

#include <memory>
#include <set>
#include <utility>

namespace config
{
namespace _detail
{
/// @brief Class with static helper parsing functions for Config fields.
class ConfigParser
{
public:
    /// @brief   Finds and loads flatcfg.bin configuration files into memory.
    /// @returns Mapping of file names to in-memory buffers.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::Map<ara::core::String, std::shared_ptr<const void>>>
    loadConfigurationFiles() noexcept;

    /// @brief Parses centralStorageURI values from all mappings for current process, and succeeds if all are identical.
    /// @param[in] swclMap Mapping of file names to in-memory buffers.
    /// @returns Name file that was used, and centralStorageURI value.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<std::pair<ara::core::String, ara::core::StringView>>
    parseCentralStorageUri(const ara::core::Map<ara::core::String, std::shared_ptr<const void>>& swclMap) noexcept;

    /// @brief Parses all FileStorage mappings from the provided buffers.
    /// @param[in] swclMap Mapping of file names to in-memory buffers.
    /// @returns Names of files that were used, and list of parsed FileStorage objects.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<std::pair<std::set<ara::core::String>, ara::core::Vector<FileStorage>>>
    parseFileStorageMappings(const ara::core::Map<ara::core::String, std::shared_ptr<const void>>& swclMap) noexcept;

    /// @brief Parses all KeyValueStorage mappings from the provided buffers.
    /// @param[in] swclMap Mapping of file names to in-memory buffers.
    /// @returns Names of files that were used, and list of parsed KeyValueStorage objects.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<std::pair<std::set<ara::core::String>, ara::core::Vector<KeyValueStorage>>>
    parseKeyValueStorageMappings(const ara::core::Map<ara::core::String, std::shared_ptr<const void>>& swclMap) noexcept;
};

}  // namespace _detail
}  // namespace config

#endif  // CONFIG_DETAIL_CONFIG_PARSER_H
