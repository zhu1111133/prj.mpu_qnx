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

/// @file      IAppInstanceWorkerNotificator.hpp
/// @brief     Interface Definition: FGM <-> APW IAppInstanceWorkerNotificator
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#ifndef _IAPPINSTWORKERNOTIFICATOR_HPP_INCLUDED
#define _IAPPINSTWORKERNOTIFICATOR_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/AppInstStatus.hpp"
#include "apl/IProcess.hpp"

namespace exm
{

/// @class    IAppInstanceWorkerNotificator
/// @brief    Abstract class which defines the Interface between the FGM and the APW

class IAppInstanceWorkerNotificator
{
public:
    /// @brief Destructor
    virtual ~IAppInstanceWorkerNotificator() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IAppInstanceWorkerNotificator() = default;
    IAppInstanceWorkerNotificator(const IAppInstanceWorkerNotificator&) = delete;
    IAppInstanceWorkerNotificator(IAppInstanceWorkerNotificator&&) = delete;
    IAppInstanceWorkerNotificator& operator=(const IAppInstanceWorkerNotificator&) = delete;
    IAppInstanceWorkerNotificator& operator=(IAppInstanceWorkerNotificator&&) = delete;

    /// @brief Callback to be called if the status of an AppInstId changed
    /// @param[in]   appInstId       Id of the Application Instance to be started
    /// @param[in]   appInstStatus   New status of the AppInstId
    /// @param[in]   termState       Termination status of an application
    /// @return  void
    virtual void
    AppInstStatusChanged(const AppInstId& appInstId, const AppInstStatus& appInstStatus, const apl::IProcess::AppTermState termState) = 0;
};
} // namespace exm

#endif
