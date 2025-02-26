/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_VERSIONNUMBER_H
#define UPDATE_AND_INSTALL_VERSIONNUMBER_H

#include "IVersionNumber.h"

#include <memory>

namespace update_and_install
{

/// \brief   Class that represents a version number
/// \details A version number is defined in Autosar r19-11 as StrongRevisionLabelString.
///          It has the pattern [0-9]+\.[0-9]+\.[0-9]+\.[0-9]+. Thus the constructor takes a string
///          and internally extracts the version parts (major.minor.patch.build) which enables the
///          comparison of version numbers
class VersionNumber : public IVersionNumber
{
public:
    /// \brief     C'tor without parameters creates a "0.0.0.0"-version number
    VersionNumber() noexcept;

    /// \brief     This c'tor takes a version string and splits it according to the rules into its parts
    /// \details   It is tried to split the string following the rules and if that does not succeed,
    ///            the flag isValidVersion is set to false.
    /// \param[in] version  string conforming to the defined pattern that holds the version number
    VersionNumber(const ara::core::String& version) noexcept;

    ~VersionNumber() noexcept override = default;

    /// \brief     Returns if the version number is valid (means that all parts could be extracted from the string)
    /// \return    true if the version number is valid, false otherwise
    bool
    isValid() const noexcept override;

    /// \brief     Returns the version number as string
    /// \return    Version number as string
    ara::core::String
    to_string() const noexcept override;

    /// \brief     Check if the current object is lower than the given object
    /// \param[in] rhs  Object to be used for comparison
    /// \return    Current object is lower than rhs
    bool
    isLowerThan(const IVersionNumber& rhs) const noexcept override;

    /// \brief     Check if the current object is equal to the given object
    /// \param[in] rhs  Object to be used for comparison
    /// \return    Current object is equal to rhs
    bool
    isEqualTo(const IVersionNumber& rhs) const noexcept override;

private:
    /// \brief     Check if the one string is less than other
    /// \param[in] lhs  String to compare
    /// \param[in] rhs  String to be comapred with
    /// \return    true if lower, false otherwise
    static bool
    isStringLower(const ara::core::String& lhs, const ara::core::String& rhs);

    bool isValidVersion { false };  ///< Flag to mark if the version number is valid or not
    ara::core::String major {};     ///< Major version number
    ara::core::String minor {};     ///< Minor version number
    ara::core::String patch {};     ///< Patch version number
    ara::core::String build {};     ///< Build label

    // Do not format the following lines as it will break doxygen and thus sphinx
    // clang-format off
    
    // static constexpr auto regexRevisionLabel  = "(0|[1-9]\\d*)\\.(0|[1-9]\\d*)\\.(0|[1-9]\\d*)(-((0|[1-9]\\d*|\\d*[a-zA-Z-][0-9a-zA-Z-]*)(\\.(0|[1-9]\\d*|\\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?(\\+([0-9a-zA-Z-]+(\\.[0-9a-zA-Z-]+)*))?";

    // Regex pattern for SW Cluster and Executable version
    static constexpr auto regexRevisionLabel = "(0|[1-9]\\d*)\\.(0|[1-9]\\d*)\\.(0|[1-9]\\d*)(-((0|[1-9]\\d*|\\d*[a-zA-Z-][0-9a-zA-Z-]*)(\\.(0|[1-9]\\d*|\\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?(\\+([0-9a-zA-Z-]+(\\.[0-9a-zA-Z-]+)*))?(\\.(0|[1-9]\\d*))?";

    // clang-format on
};

/// \brief Factory to create VersionNumbers
/// \note  Always call this method instead of directly using VersionNumber!
std::shared_ptr<IVersionNumber>
make_sharedVersionNumber(const ara::core::String& version);

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_VERSIONNUMBER_H
