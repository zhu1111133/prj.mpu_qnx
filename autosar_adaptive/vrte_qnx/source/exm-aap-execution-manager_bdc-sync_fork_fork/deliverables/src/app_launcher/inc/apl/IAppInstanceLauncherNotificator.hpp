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

/// @file      IAppInstanceLauncherNotificator.hpp
/// @brief     Interface Definition: FGM <-> APL AppInstanceLauncherNotificator
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#ifndef _IAPPINSTLAUNCHERNOTIFICATOR_HPP_INCLUDED
#define _IAPPINSTLAUNCHERNOTIFICATOR_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/AppInstStatus.hpp"
#include "utils/StdReturnType.hpp"
#include "apl/IProcess.hpp"

namespace exm
{

///  @brief    Abstract class which defines the Interface between the FGM and the SCL
class IAppInstanceLauncherNotificator
{
public:
    /// Destructor
    virtual ~IAppInstanceLauncherNotificator() = default; // Not covered: Deleting destructors of pure
                                                          // virtual base classes can not be called.

    // rule of five
    IAppInstanceLauncherNotificator() = default;
    IAppInstanceLauncherNotificator(const IAppInstanceLauncherNotificator&) = delete;
    IAppInstanceLauncherNotificator(IAppInstanceLauncherNotificator&&) = delete;
    IAppInstanceLauncherNotificator& operator=(const IAppInstanceLauncherNotificator&) = delete;
    IAppInstanceLauncherNotificator& operator=(IAppInstanceLauncherNotificator&&) = delete;

    /// @brief Callback to be called if the status of an AppInstId changed
    ///
    /// @param[in]   appInstId_       Id of the Application Instance to be started
    /// @param[in]   appInstStatus_   New status of the AppInstId
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  Any other value: a critical error happened.

    virtual StdReturnType
    AppInstStatusChanged(const AppInstId& appInstId_, const AppInstStatus& appInstStatus_, const apl::IProcess::AppTermState termState) = 0;
};
} // namespace exm

#endif
