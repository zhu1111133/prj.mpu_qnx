//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IAppInstanceLauncherNotificator.hpp
/// @brief     Interface Definition: FGM <-> APL AppInstanceLauncherNotificator
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Schwager

#ifndef _IAPPINSTLAUNCHERNOTIFICATOR_HPP_INCLUDED
#define _IAPPINSTLAUNCHERNOTIFICATOR_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/AppInstStatus.hpp"
#include "utils/StdReturnType.hpp"
#include "apl/IProcess.hpp"
#include <stdint.h>

namespace exm
{

///  @brief    Abstract class which defines the Interface between the FGM and the SCL
class IAppInstanceLauncherNotificator
{
public:
    /// Destructor
    virtual ~IAppInstanceLauncherNotificator(){}; // Not covered: Deleting destructors of pure
                                                  // virtual base classes can not be called.

    // rule of five
    IAppInstanceLauncherNotificator() = default;
    IAppInstanceLauncherNotificator(const IAppInstanceLauncherNotificator&) = delete;
    IAppInstanceLauncherNotificator(IAppInstanceLauncherNotificator&&) = delete;
    IAppInstanceLauncherNotificator& operator=(const IAppInstanceLauncherNotificator&) = delete;
    IAppInstanceLauncherNotificator& operator=(IAppInstanceLauncherNotificator&&) = delete;


    /// @brief Callback to be called if the status of an AppInstId changed
    ///
    /// @param[in]   appInstId       Id of the Application Instance to be started
    /// @param[in]   appInstStatus   New status of the AppInstId
    /// @param[in]   termState       Termination status of an application
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  Any other value: a critical error happened.

    virtual StdReturnType
    AppInstStatusChanged(const AppInstId& appInstId, const AppInstStatus& appInstStatus, const apl::IProcess::AppTermState termState)
        = 0;
};
}

#endif
