/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_PER_VALIDATION_H
#define ARA_PER_VALIDATION_H

#include <ara/core/result.h>
#include <ara/core/string_view.h>

namespace config
{
namespace _detail
{
/// @brief Class with static helper validation functions for strings.
class Validation
{
public:
    /// @brief     Validates the input URI string according to certain rules.
    /// @param[in] uriString The URI string to be validated.
    /// @returns   true if the URI string is valid, false otherwise.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static bool
    isUriStringValid(ara::core::StringView uriString) noexcept;
};

}  // namespace _detail
}  // namespace config

#endif  //ARA_PER_VALIDATION_H
