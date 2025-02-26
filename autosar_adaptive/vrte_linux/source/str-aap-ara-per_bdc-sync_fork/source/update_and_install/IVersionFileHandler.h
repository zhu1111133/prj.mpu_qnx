/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_IVERSIONFILEHANDLER_H
#define UPDATE_AND_INSTALL_IVERSIONFILEHANDLER_H

#include "ara/core/string.h"

namespace update_and_install
{

/// \brief   Interface-Class that is intended to handle all file operations of the version-file
class IVersionFileHandler
{
public:
    IVersionFileHandler() = default;
    virtual ~IVersionFileHandler() noexcept = default;

    virtual bool
    getVersionFileAvailable() const noexcept = 0;
    virtual const ara::core::String&
    getSoftwareClusterVersionString() const noexcept = 0;
    virtual const ara::core::String&
    getExecutableVersionString() const noexcept = 0;

    virtual void
    setSoftwareClusterVersionString(const ara::core::String& version) noexcept = 0;
    virtual void
    setExecutableVersionString(const ara::core::String& version) noexcept = 0;

    virtual void
    save() noexcept = 0;

protected:
    IVersionFileHandler(const IVersionFileHandler&) = default;
    IVersionFileHandler&
    operator=(const IVersionFileHandler&) = default;
    IVersionFileHandler(IVersionFileHandler&&) = default;
    IVersionFileHandler&
    operator=(IVersionFileHandler&&) = default;
};

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_IVERSIONFILEHANDLER_H
