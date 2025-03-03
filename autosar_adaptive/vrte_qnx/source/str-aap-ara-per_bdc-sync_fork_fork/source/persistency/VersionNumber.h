/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_VERSIONNUMBER_H
#define PERSISTENCY_VERSIONNUMBER_H

#include "IVersionNumber.h"

#include "utils/pmr.h"
#include <ara/core/pmr/memory_resource.h>

#include <memory>

namespace persistency
{

/// @brief   Class that represents a version number
/// @details A version number is defined in Autosar r21-11 as StrongRevisionLabelString. It has the following pattern:
///          (0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)(-((0|[1-9]\d*|\d*[a-zA-Z-][0-9a-z A-Z-]*)(\.(0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?(\+([0-9a-zA-Z-]+(\.[0-9a-zA-Z-]+)*))?.
///          The constructor takes a string and internally extracts the version parts (major.minor.patch.build) which
///          enables the comparison of version numbers. Major, minor and patch versions are parsed as expected, the build
///          version will contain any existing pre-release and build information.
class VersionNumber : public IVersionNumber
{
public:
    /// @brief     Constructor without parameters creates a "0.0.0.0"-version number
    VersionNumber() noexcept;

    /// @brief     This constructor takes a version string and splits it according to the rules into its parts
    /// @details   It tries to split the string following the rules and if that does not succeed, the flag isValidVersion
    ///            is set to false (if both major, minor and patch versions can be extracted from the string, the flag
    ///            isValidVersion is set to true, otherwise it is set to false. The presence of the build version is not
    ///            required for the version number to be valid), both the pre-release and build components of the version
    ///            string are parsed into the build member.
    /// @param[in] version  string conforming to the defined pattern that holds the version number
    VersionNumber(const ara::core::StringView& version) noexcept;

    ~VersionNumber() noexcept override = default;

    /// @brief     Returns if the version number is valid (isValidVersion member variable - it means that both major,
    ///            minor and patch versions can be extracted from the string, the presence of the build version is not
    ///            required for the version number to be valid), both the pre-release and build components of the version
    ///            string are parsed into the build member.
    /// @return    true if the version number is valid, false otherwise
    bool
    isValid() const noexcept override;

    /// @brief     Check if the current version number is lower than the given version number
    /// @param[in] rhs The version number to be used for comparison
    /// @return    true if the current version number is lower than rhs, false otherwise
    bool
    isLowerThan(const IVersionNumber& rhs) const noexcept override;

    /// @brief     Check if the current version number is equal to the given version number
    /// @param[in] rhs The version number to be used for comparison
    /// @return    true if the current version number is equal to rhs, false otherwise
    bool
    isEqualTo(const IVersionNumber& rhs) const noexcept override;

private:
    ara::core::pmr::polymorphic_allocator<void> m_alloc;

    /// @brief     Compare 2 string lexicographically
    /// @param[in] lhs  Left string to be compared
    /// @param[in] rhs  Right string to be compared
    /// @return    true if lhs is lower, false otherwise
    static bool
    isStringLower(const ara::core::StringView& lhs,
                  const ara::core::StringView& rhs);

    bool isValidVersion { false };  ///< Flag to mark if the version number is valid or not
    utils::pmr::String major { m_alloc };     ///< Major version number
    utils::pmr::String minor { m_alloc };     ///< Minor version number
    utils::pmr::String patch { m_alloc };     ///< Patch version number

    // Do not format the following lines as it will break doxygen and thus sphinx
    // clang-format off
    
    // Regex pattern for Storage and Executable version, comes from the TPS manifest's StrongRevisionLabelString
    static constexpr auto regexRevisionLabel {"(0|[1-9]\\d*)\\.(0|[1-9]\\d*)\\.(0|[1-9]\\d*)(-((0|[1-9]\\d*|\\d*[a-zA-Z-][0-9a-zA-Z-]*)(\\.(0|[1-9]\\d*|\\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?(\\+([0-9a-zA-Z-]+(\\.[0-9a-zA-Z-]+)*))?(\\.(0|[1-9]\\d*))?"};

    // clang-format on
};

/// @brief  Factory method to create VersionNumber
/// @note   Always call this method instead of directly using VersionNumber!
/// @return Shared pointer to VersionNumber
std::shared_ptr<IVersionNumber>
make_sharedVersionNumber(const ara::core::StringView& version);

}  // namespace persistency

#endif  // PERSISTENCY_VERSIONNUMBER_H
