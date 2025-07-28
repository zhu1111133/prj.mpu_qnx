//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IAppInstanceWorker.hpp
/// @brief     Interface Definition: FGM <-> SCL AppInstanceWorker
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Schwager


#ifndef _IAPPINSTWORKER_HPP_INCLUDED
#define _IAPPINSTWORKER_HPP_INCLUDED

#include <stdint.h>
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
    virtual ~IAppInstanceWorker()
    {
    }; // Not covered: Deleting destructors of pure virtual base classes can not be called.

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
    virtual StdReturnType StartAppInst(
            const AppInstId &appInstId,
            IAppInstanceWorkerNotificator * const handler) = 0;

    /// @brief Stop an Application Instance
    /// @param[in]   appInstId       Id of the Application Instance to be stopped.
    /// @param[in]   handler         Pointer to a IAppInstanceWorkerNotificator instance.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType StopAppInst(
            const AppInstId &appInstId,
            IAppInstanceWorkerNotificator * const handler) = 0;
};
}

#endif
