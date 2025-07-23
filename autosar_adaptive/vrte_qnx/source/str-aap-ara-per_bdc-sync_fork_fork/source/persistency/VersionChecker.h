/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_VERSIONCHECKER_H
#define PERSISTENCY_VERSIONCHECKER_H

#include "IVersionChecker.h"
#include "IVersionNumber.h"

#include <memory>

namespace persistency
{

/// @brief   Class to check the Storage.version and the Executable.version
/// @details Each application has a Storage.version and an Executable.version
///          These are compared to the stored values to detect if the data needs to be up/down dated
///          or can be used without modification
class VersionChecker final : public IVersionChecker
{
public:
    VersionChecker() noexcept = default;

    // No copy or move
    VersionChecker(const VersionChecker&) = delete;
    VersionChecker&
    operator=(const VersionChecker&) & = delete;

    /// @brief     The destructor stores the version numbers if they changed
    ~VersionChecker() noexcept override = default;

    /// @brief     Compares the current and stored version
    /// @param[in] currentVersion current Executable or SoftwareCluster version as String
    /// @param[in] storedVersion stored Executable or SoftwareCluster version as String
    /// @return    result EComparisonResult enum value
    EComparisonResult
    compareVersions(const ara::core::StringView& currentVersion,
                    const ara::core::StringView& storedVersion) const noexcept override;
};

/// @brief  Factory method to create VersionChecker
/// @note   Always call this method instead of directly using VersionChecker!
/// @return Shared pointer to VersionChecker
std::shared_ptr<IVersionChecker>
make_sharedVersionChecker();

}  // namespace persistency

#endif  // PERSISTENCY_VERSIONCHECKER_H
