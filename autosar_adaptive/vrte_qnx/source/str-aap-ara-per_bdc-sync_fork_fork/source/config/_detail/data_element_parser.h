/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_DETAIL_DATA_ELEMENT_PARSER_H
#define CONFIG_DETAIL_DATA_ELEMENT_PARSER_H

#include "enums_ext.h"

#include "flatc/str_flatcfg_generated.h"

#include <ara/core/optional.h>
#include <ara/core/result.h>
#include <ara/core/span.h>
#include <ara/core/string_view.h>
#include <ara/core/variant.h>
#include <ara/core/vector.h>

#include <utility>

namespace config
{
namespace _detail
{
/// @brief Class with static helper parsing functions for DataElement fields.
class DataElementParser
{
private:
    // helper flatbuffers typedefs
    using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
    using DataInterfaceT = STRFlatBuffer::PersistencyDataElement;
    using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

    // helper config typedefs
    using InitValueT = ara::core::Variant<ara::core::StringView, ara::core::Vector<ara::core::StringView>>;

public:
    /// @brief Helper to parse and combine interface and deployment key name.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::StringView>
    parseKey(const DataInterfaceT* iDataNullable,
             const DataDeploymentT* dDataNullable,
             ara::core::StringView kvsName) noexcept;

    /// @brief Helper to parse and combine interface and deployment update strategy.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>
    parseUpdateStrategy(const DataInterfaceT* iDataNullable,
                        const DataDeploymentT* dDataNullable,
                        ara::core::StringView kvsName,
                        ara::core::StringView key) noexcept;

    /// @brief Helper to parse and combine interface and deployment type name.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::StringView>
    parseTypeName(const DataInterfaceT* iDataNullable,
                  const DataDeploymentT* dDataNullable,
                  ara::core::StringView kvsName,
                  ara::core::StringView key) noexcept;

    /// @brief Helper to parse either deployment or required com spec init value if available.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::Optional<std::pair<InitValueT, ParsedFrom>>>
    parseInitValue(const DataRequiredComSpecT* rcsDataNullable,
                   const DataDeploymentT* dDataNullable,
                   ara::core::StringView kvsName,
                   ara::core::StringView key) noexcept;
};

}  // namespace _detail
}  // namespace config

#endif  // CONFIG_DETAIL_DATA_ELEMENT_PARSER_H
