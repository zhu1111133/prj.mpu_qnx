/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_IVERSIONNUMBER_H
#define UPDATE_AND_INSTALL_IVERSIONNUMBER_H

#include "ara/core/string.h"

namespace update_and_install
{

/// \brief   Interface-Class that represents a version number
class IVersionNumber
{
public:
    IVersionNumber() = default;
    virtual ~IVersionNumber() noexcept = default;

    /// \brief    Returns if the version number is valid (means that all parts could be extracted from the string)
    /// \return   true if the version number is valid, false otherwise
    virtual bool
    isValid() const noexcept = 0;

    /// \brief    Returns the version number as string
    /// \return   Version number as string
    virtual ara::core::String
    to_string() const noexcept = 0;

    virtual bool
    isLowerThan(const IVersionNumber& rhs) const noexcept = 0;
    virtual bool
    isEqualTo(const IVersionNumber& rhs) const noexcept = 0;

    bool
    isGreaterThan(const IVersionNumber& rhs) const noexcept
    {
        return rhs.isLowerThan(*this);
    }

    bool
    isGreaterThanOrEqualTo(const IVersionNumber& rhs) const noexcept
    {
        return !(isLowerThan(rhs));
    }

    bool
    isLowerThanOrEqualTo(const IVersionNumber& rhs) const noexcept
    {
        return !(isGreaterThan(rhs));
    }

    bool
    isNotEqualTo(const IVersionNumber& rhs) const noexcept
    {
        return !isEqualTo(rhs);
    }

protected:
    IVersionNumber(const IVersionNumber&) = default;
    IVersionNumber&
    operator=(const IVersionNumber&) = default;
    IVersionNumber(IVersionNumber&&) = default;
    IVersionNumber&
    operator=(IVersionNumber&&) = default;
};

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_IVERSIONNUMBER_H
