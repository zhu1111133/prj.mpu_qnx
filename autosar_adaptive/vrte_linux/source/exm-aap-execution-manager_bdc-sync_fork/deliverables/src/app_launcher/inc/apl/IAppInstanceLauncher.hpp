//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IAppInstanceLauncher.hpp
/// @brief     Interface Definition: IAppInstanceLauncher
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Schwager

#ifndef _IAPPINSTLAUNCHER_HPP_INCLUDED
#define _IAPPINSTLAUNCHER_HPP_INCLUDED

#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"
#include <stdint.h>

namespace exm
{

///  @brief    Abstract class which defines the Interface between the FGM and the APL
class IAppInstanceLauncher
{
public:
    /// Destructor
    virtual ~IAppInstanceLauncher(){}; // Not covered: Deleting destructors of pure virtual base classes can not be called.
    /// @brief Constructor
    IAppInstanceLauncher(){};

    // rule of five
    IAppInstanceLauncher(const IAppInstanceLauncher&) = delete;
    IAppInstanceLauncher(IAppInstanceLauncher&&) = delete;
    IAppInstanceLauncher& operator=(const IAppInstanceLauncher&) = delete;
    IAppInstanceLauncher& operator=(IAppInstanceLauncher&&) = delete;

    /// @brief Start an Application Instance
    ///
    /// @param[in]   appInstId       Id of the Application Instance to be started.
    /// @param[in]   handler         Pointer to a IAppInstanceLauncherNotificator instance.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType StartAppInst(
        const AppInstId& appInstId,
        IAppInstanceLauncherNotificator* const handler)
        = 0;

    /// @brief Stop an Application Instance
    ///
    /// @param[in]   appInstId       Id of the Application Instance to be stopped.
    /// @param[in]   handler         Pointer to a IAppInstanceLauncherNotificator instance.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType StopAppInst(
        const AppInstId& appInstId,
        IAppInstanceLauncherNotificator* const handler)
        = 0;
};
}

#endif
