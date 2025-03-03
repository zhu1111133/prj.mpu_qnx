/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_IVERSIONCHECKER_H
#define UPDATE_AND_INSTALL_IVERSIONCHECKER_H

#include "ara/core/string.h"

#include <memory>

namespace update_and_install
{

/// \brief   Class to check the SoftwareCluster.version and the Executable.version
/// \details Each application has a SoftwareCluster.version and an Executable.version
///          These are compared to the stored values to detect if the data needs to be up/downdated
///          or can be used without modification
class IVersionChecker
{
public:
    /// \brief Enum to define the possible comparison-results
    enum class EComparisonResult : uint8_t
    {
        equal = 0,   ///< the versions are equal
        newer = 1,   ///< the given version is newer than the stored version
        older = 2,   ///< the given version is older than the stored version
        invalid = 3  ///< at least one of the version-strings could not be parsed to a version number
    };

    IVersionChecker() = default;
    virtual ~IVersionChecker() noexcept = default;

    /// \brief     compareVersions compares the current and stored version
    /// \param[in] currentVersion       current Executable or SoftwareClusster version as String
    /// \param[in] storedVersion        stored Executable or SoftwareClusster version as String
    /// \return result EComparisonResult enum value
    virtual EComparisonResult
    compareVersions(const ara::core::String& currentVersion, const ara::core::String& storedVersion) const noexcept = 0;

protected:
    IVersionChecker(const IVersionChecker&) = default;
    IVersionChecker&
    operator=(const IVersionChecker&) = default;
    IVersionChecker(IVersionChecker&&) = default;
    IVersionChecker&
    operator=(IVersionChecker&&) = default;
};

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_IVERSIONCHECKER_H
