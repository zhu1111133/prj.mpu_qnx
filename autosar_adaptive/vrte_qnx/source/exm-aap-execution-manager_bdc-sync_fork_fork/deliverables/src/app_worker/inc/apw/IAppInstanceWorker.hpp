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

/// @file      IAppInstanceWorker.hpp
/// @brief     Interface Definition: FGM <-> SCL AppInstanceWorker
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#ifndef _IAPPINSTWORKER_HPP_INCLUDED
#define _IAPPINSTWORKER_HPP_INCLUDED

#include "apw/IAppInstanceWorkerNotificator.hpp"
#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{

/// @class    IAppInstanceWorker
/// @brief    Abstract class which defines the Interface between the FGM and the SCL
class IAppInstanceWorker
{
public:
    /// @brief Destructor
    virtual ~IAppInstanceWorker() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IAppInstanceWorker() = default;
    IAppInstanceWorker(const IAppInstanceWorker&) = delete;
    IAppInstanceWorker(IAppInstanceWorker&&) = delete;
    IAppInstanceWorker& operator=(const IAppInstanceWorker&) = delete;
    IAppInstanceWorker& operator=(IAppInstanceWorker&&) = delete;

    /// @brief Start an Application Instance
    /// @param[in]   appInstId       Id of the Application Instance to be started.
    /// @param[in]   handler         Pointer to a IAppInstanceWorkerNotificator instance.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  Any other value: a critical error happened.
    virtual StdReturnType StartAppInst(const AppInstId& appInstId, IAppInstanceWorkerNotificator* const handler) = 0;

    /// @brief Request for verification of unexpected termination outside a state transition.
    /// @param[in]  appInstId       Application Instance ID
    /// @param[in]  handler         Notification handler
    /// @return StdReturnType
    /// @retval OK for success
    virtual StdReturnType
    StartCheckingForUnexpectedTermination(const AppInstId appInstId, IAppInstanceWorkerNotificator* const handler) = 0;

    /// @brief Stop an Application Instance
    /// @param[in]   appInstId       Id of the Application Instance to be stopped.
    /// @param[in]   handler         Pointer to a IAppInstanceWorkerNotificator instance.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType StopAppInst(const AppInstId& appInstId, IAppInstanceWorkerNotificator* const handler) = 0;
};
} // namespace exm

#endif
