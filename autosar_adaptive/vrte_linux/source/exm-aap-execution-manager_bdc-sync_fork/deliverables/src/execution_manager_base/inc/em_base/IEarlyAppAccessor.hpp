//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IEarlyAppAccessor.hpp
/// @brief     Interface Definition: EM <-> MFE Early application accessor interface
/// @copyright Robert Bosch GmbH  2018
/// @author

#ifndef _IEARLYAPPACCESSOR_HPP_INCLUDED
#define _IEARLYAPPACCESSOR_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/AppRole.hpp"
#include "utils/StdReturnType.hpp"

#include <stdint.h>

namespace exm
{
namespace em
{

/// @class    IEarlyAppAccessor
/// @brief    Abstract class defines the interface between EM and MFE
class IEarlyAppAccessor
{
public:
    /// @brief Destructor
    virtual ~IEarlyAppAccessor() {}; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IEarlyAppAccessor() = default;
    IEarlyAppAccessor(const IEarlyAppAccessor&) = delete;
    IEarlyAppAccessor(IEarlyAppAccessor&&) = delete;
    IEarlyAppAccessor& operator=(const IEarlyAppAccessor&) = delete;
    IEarlyAppAccessor& operator=(IEarlyAppAccessor&&) = delete;

    /// @brief Get the list of application based on their roles
    /// @param[in]   role                    Application role
    /// @param[out]  appInstIds              Reference to vector of AppInstId
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetListOfAppByRole(utils::AppRole role, AppInstIds& appInstIds) = 0;

    /// @brief Get the full list of configured applications.
    /// @param[out]  appInstIds              Reference to vector of AppInstId
    /// @return OK, if the list could successfully be returned, an error code otherwise.
    virtual StdReturnType GetFullListOfApps(AppInstIds& appInstIds) = 0;

}; // class IEarlyAppAccessor
} // namespace em
} // namespace exm
#endif
