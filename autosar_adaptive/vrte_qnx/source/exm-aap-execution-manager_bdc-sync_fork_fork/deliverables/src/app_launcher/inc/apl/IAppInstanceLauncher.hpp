//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      IAppInstanceLauncher.hpp
/// @brief     Interface Definition: IAppInstanceLauncher
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#ifndef _IAPPINSTLAUNCHER_HPP_INCLUDED
#define _IAPPINSTLAUNCHER_HPP_INCLUDED

#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{

///  @brief    Abstract class which defines the Interface between the FGM and the APL
class IAppInstanceLauncher
{
public:
    /// Destructor
    virtual ~IAppInstanceLauncher() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.
    /// @brief Constructor
    IAppInstanceLauncher() = default;

    // rule of five
    IAppInstanceLauncher(const IAppInstanceLauncher&) = delete;
    IAppInstanceLauncher(IAppInstanceLauncher&&) = delete;
    IAppInstanceLauncher& operator=(const IAppInstanceLauncher&) = delete;
    IAppInstanceLauncher& operator=(IAppInstanceLauncher&&) = delete;

    /// @brief Start an Application Instance
    ///
    /// @param[in]   appInstId       Id of the Application Instance to be started.
    /// @param[in]   notificator         Pointer to a IAppInstanceLauncherNotificator instance.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType StartAppInst(const AppInstId& appInstId, IAppInstanceLauncherNotificator* const notificator) = 0;

    /// @brief Start a request for verification of unexpected termination outside a state transition.
    /// @param[in]   appInstId       Id of the Application Instance to be started for verification
    /// @param[in]   notificator         Pointer to a IAppInstanceLauncherNotificator instance.
    /// @return StdReturnType
    /// @retval OK for success
    virtual StdReturnType
    StartCheckingForUnexpectedTermination(const AppInstId appInstId, IAppInstanceLauncherNotificator* const notificator) = 0;

    /// @brief Stop an Application Instance
    ///
    /// @param[in]   appInstId       Id of the Application Instance to be stopped.
    /// @param[in]   notificator         Pointer to a IAppInstanceLauncherNotificator instance.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType StopAppInst(const AppInstId& appInstId, IAppInstanceLauncherNotificator* const notificator) = 0;
};
} // namespace exm

#endif
