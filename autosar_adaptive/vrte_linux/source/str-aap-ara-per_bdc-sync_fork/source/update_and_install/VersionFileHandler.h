/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_VERSIONFILEHANDLER_H
#define UPDATE_AND_INSTALL_VERSIONFILEHANDLER_H

#include "IVersionFileHandler.h"

#include "ara/core/result.h"

#include <memory>

namespace update_and_install
{

/// \brief   Class that represents a version number
/// \details A version number is defined in Autosar r19-11 as StrongRevisionLabelString.
///          It has the pattern [0-9]+\.[0-9]+\.[0-9]+\.[0-9]+. Thus the constructor takes a string
///          and internally extracts the version parts (major.minor.patch.build) which enables the
///          comparison of version numbers
class VersionFileHandler final : public IVersionFileHandler
{
public:
    /// \brief     C'tor without parameters does not make sense -> delete
    VersionFileHandler() = delete;

    /// \brief     This c'tor reads the versions and checksum from the file
    /// \details   The given file is opened and the versions are read
    ///            and checked against the CRC also contained in the file.
    /// \param[in] fileName  filename (and path) of the file that shall be read and written
    VersionFileHandler(const ara::core::String& fileName) noexcept;

    /// \brief     The destructor automatically saves any changes to the file using the save() method
    ~VersionFileHandler() noexcept override = default;

    /// \brief     Returns whether the version file exists
    /// \return    true if the versions file could be read false otherwise
    bool
    getVersionFileAvailable() const noexcept override;

    /// \brief     Returns the SoftwareCluster.Version that was read from file
    ///            (or set using setSoftwareClusterVersionString before)
    /// \return    String representation of the version number
    const ara::core::String&
    getSoftwareClusterVersionString() const noexcept override;

    /// \brief     Returns the Executable.Version that was read from file
    ///            (or set using setExecutableVersionString before)
    /// \return    String representation of the version number
    const ara::core::String&
    getExecutableVersionString() const noexcept override;

    /// \brief     Set a new SoftwareCluster.Version that shall be written to file
    /// \param[in] version String containing the new SoftwareCluster.Version
    void
    setSoftwareClusterVersionString(const ara::core::String& version) noexcept override;

    /// \brief     Set a new Executable.Version that shall be written to file
    /// \param[in] version String containing the new Executable.Version
    void
    setExecutableVersionString(const ara::core::String& version) noexcept override;

    /// \brief     Save the SoftwareCluster.Version and Executable.Version to file
    void
    save() noexcept override;

private:
    /// \brief     Calculate checksum 32(Ethernet) for the given string
    /// \param[in] data String for which the CRC shall be calculated
    /// \return    Checksum if the calculation was successful
    static ara::core::Result<uint64_t>
    calculateCrc32(ara::core::String& data) noexcept;

    ara::core::String versionFile {};  ///< path and name of the version file to be used
    ara::core::String versionSWC {};   ///< Variable to store the SoftwareCluster.Version
    ara::core::String versionExec {};  ///< Variable to store the Executable.Version

    bool fileExists { false };         ///< Flag that shows if the version file exists
};

/// \brief Factory to create VersionFileHandler
/// \note  Always call this method instead of directly using VersionFileHandler!
std::shared_ptr<IVersionFileHandler>
make_sharedVersionFileHandler(const ara::core::String& fileName);

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_VERSIONFILEHANDLER_H
