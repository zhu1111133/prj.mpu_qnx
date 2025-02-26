//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IAppInstanceWorkerNotificator.hpp
/// @brief     Interface Definition: FGM <-> APW IAppInstanceWorkerNotificator
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Schwager


#ifndef _IAPPINSTWORKERNOTIFICATOR_HPP_INCLUDED
#define _IAPPINSTWORKERNOTIFICATOR_HPP_INCLUDED

#include <stdint.h>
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
    virtual ~IAppInstanceWorkerNotificator()
    {
    }; // Not covered: Deleting destructors of pure virtual base classes can not be called.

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
    virtual void AppInstStatusChanged(
            const AppInstId &appInstId,
            const AppInstStatus &appInstStatus,
            const apl::IProcess::AppTermState termState) = 0;
};
}

#endif
