/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_DETAIL_INIT_VALUE_PARSER_H
#define CONFIG_DETAIL_INIT_VALUE_PARSER_H

#include "flatc/str_flatcfg_generated.h"

#include <ara/core/result.h>
#include <ara/core/string_view.h>
#include <ara/core/vector.h>

namespace config
{
namespace _detail
{
/// @brief Class with static helper parsing functions for InitValue fields.
class InitValueParser
{
private:
    // helper flatbuffers typedefs
    using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
    using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

public:
    /// @brief Helper to parse required com spec init value as text.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::StringView
    parseInitValueText(const DataRequiredComSpecT& rcsData,
                       ara::core::StringView kvsName,
                       ara::core::StringView key,
                       ara::core::StringView initKind) noexcept;

    /// @brief Helper to parse deployment init value as text.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::StringView
    parseInitValueText(const DataDeploymentT& dData,
                       ara::core::StringView kvsName,
                       ara::core::StringView key,
                       ara::core::StringView initKind) noexcept;

    /// @brief Helper to parse required com spec init value as numerical.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::StringView>
    parseInitValueNumerical(const DataRequiredComSpecT& rcsData,
                            ara::core::StringView kvsName,
                            ara::core::StringView key,
                            ara::core::StringView initKind) noexcept;

    /// @brief Helper to parse deployment init value as numerical.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::StringView>
    parseInitValueNumerical(const DataDeploymentT& dData,
                            ara::core::StringView kvsName,
                            ara::core::StringView key,
                            ara::core::StringView initKind) noexcept;

    /// @brief Helper to parse required com spec init value as array.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::Vector<ara::core::StringView>>
    parseInitValueArray(const DataRequiredComSpecT& rcsData,
                        ara::core::StringView kvsName,
                        ara::core::StringView key,
                        ara::core::StringView initKind) noexcept;

    /// @brief Helper to parse deployment init value as numerical.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<ara::core::Vector<ara::core::StringView>>
    parseInitValueArray(const DataDeploymentT& dData,
                        ara::core::StringView kvsName,
                        ara::core::StringView key,
                        ara::core::StringView initKind) noexcept;
};

}  // namespace _detail
}  // namespace config

#endif  // CONFIG_DETAIL_INIT_VALUE_PARSER_H
