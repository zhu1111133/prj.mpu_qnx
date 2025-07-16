/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_VERSIONCHECKER_H
#define UPDATE_AND_INSTALL_VERSIONCHECKER_H

#include "IVersionChecker.h"
#include "IVersionNumber.h"

#include <memory>

namespace update_and_install
{

/// \brief   Class to check the SoftwareCluster.version and the Executable.version
/// \details Each application has a SoftwareCluster.version and an Executable.version
///          These are compared to the stored values to detect if the data needs to be up/downdated
///          or can be used without modification
class VersionChecker final : public IVersionChecker
{
public:
    VersionChecker() noexcept = default;

    // No copy or move
    VersionChecker(const VersionChecker&) = delete;
    VersionChecker&
    operator=(const VersionChecker&) & = delete;

    /// \brief     The destructor stores the version numbers if they changed
    ~VersionChecker() noexcept override = default;

    /// \brief     compareVersions compares the current and stored version
    /// \param[in] currentVersion       current Executable or SoftwareClusster version as String
    /// \param[in] storedVersion        stored Executable or SoftwareClusster version as String
    EComparisonResult
    compareVersions(const ara::core::String& currentVersion,
                    const ara::core::String& storedVersion) const noexcept override;
};

/// \brief Factory to create VersionChecker
/// \note  Always call this method instead of directly using VersionChecker!
std::shared_ptr<IVersionChecker>
make_sharedVersionChecker();
}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_VERSIONCHECKER_H
