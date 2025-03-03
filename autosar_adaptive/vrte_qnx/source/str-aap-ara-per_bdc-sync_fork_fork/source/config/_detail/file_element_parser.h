/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_DETAIL_FILE_ELEMENT_PARSER_H
#define CONFIG_DETAIL_FILE_ELEMENT_PARSER_H

#include "enums_ext.h"

#include "flatc/str_flatcfg_generated.h"
#include "utils/common.h"

#include <ara/core/optional.h>
#include <ara/core/result.h>
#include <ara/core/string_view.h>

#include <utility>

namespace config
{
namespace _detail
{
/// @brief Class with static helper parsing functions for FileElement fields.
class FileElementParser
{
private:
    // helper flatbuffers typedefs
    using FileInterfaceT = STRFlatBuffer::PersistencyFileElement;
    using FileDeploymentT = STRFlatBuffer::PersistencyFile;

public:
    /// @brief Helper to parse and combine interface and deployment file name.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::StringView>
    parseName(const FileInterfaceT* iFileNullable,
              const FileDeploymentT* dFileNullable,
              ara::core::StringView fsName) noexcept;

    /// @brief Helper to parse and combine interface and deployment update strategy.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>
    parseUpdateStrategy(const FileInterfaceT* iFileNullable,
                        const FileDeploymentT* dFileNullable,
                        ara::core::StringView fsName,
                        ara::core::StringView fileName) noexcept;

    /// @brief Helper to parse and combine interface and deployment content uri.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Optional<std::pair<ara::core::StringView, ParsedFrom>>
    parseContentUri(const FileInterfaceT* iFileNullable,
                    const FileDeploymentT* dFileNullable,
                    ara::core::StringView fsName,
                    ara::core::StringView fileName) noexcept;
};

}  // namespace _detail
}  // namespace config

#endif  // CONFIG_DETAIL_FILE_ELEMENT_PARSER_H
