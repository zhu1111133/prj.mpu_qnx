/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_IVERSIONCHECKER_H
#define PERSISTENCY_IVERSIONCHECKER_H

#include "utils/pmr.h"
#include <memory>

namespace persistency
{

/// @brief   Class to check the Storage.version and the Executable.version
/// @details Each application has a Storage.version and an Executable.version
///          These are compared to the stored values to detect if the data needs to be up/down dated
///          or can be used without modification
class IVersionChecker
{
public:
    /// @brief Enum to define the possible comparison results
    enum class EComparisonResult : uint8_t
    {
        equal = 0,   ///< the versions are equal
        newer = 1,   ///< the given version is newer than the stored version
        older = 2,   ///< the given version is older than the stored version
        invalid = 3  ///< at least one of the version-strings could not be parsed to a version number
    };

    /// @brief Default constructor
    IVersionChecker() = default;

    /// @brief Virtual destructor
    virtual ~IVersionChecker() noexcept = default;

    /// @brief     Compares the current and stored version
    /// @param[in] currentVersion current Executable or SoftwareCluster version as String
    /// @param[in] storedVersion stored Executable or SoftwareCluster version as String
    /// @return    result EComparisonResult enum value
    virtual EComparisonResult
    compareVersions(
        const ara::core::StringView& currentVersion,
        const ara::core::StringView& storedVersion) const noexcept = 0;

protected:
    IVersionChecker(const IVersionChecker&) = default;
    IVersionChecker&
    operator=(const IVersionChecker&) = default;
    IVersionChecker(IVersionChecker&&) = default;
    IVersionChecker&
    operator=(IVersionChecker&&) = default;
};

}  // namespace persistency

#endif  // PERSISTENCY_IVERSIONCHECKER_H
