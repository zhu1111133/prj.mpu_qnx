//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      Mock_IAppInstanceLauncherNotificator.hpp
 *  \brief     Interface Mock: Notificator <-> APL AppInstanceLauncher
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef _MOCK_MOCK_IAPPINSTANCELAUNCHERNOTIFICATOR_HPP_INCLUDED
#define _MOCK_MOCK_IAPPINSTANCELAUNCHERNOTIFICATOR_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{
namespace testing
{

/*! \class    Mock_IAppInstanceLauncherNotificator
 *  \brief    Mock class which defines the Interface between the APL and the start/stop Notificator
 */
class Mock_IAppInstanceLauncherNotificator : public IAppInstanceLauncherNotificator
{
    public:
        /*! Callback to be called if the status of an AppInstId changed
         *
         * \param[in]   appInstId       Id of the Application Instance to be started
         * \param[in]   appInstStatus   New status of the AppInstId
         * \param[in]   termState       Termination status of an application
         *
         * \return  void
         */
        MOCK_METHOD3(AppInstStatusChanged, StdReturnType(const AppInstId &appInstId, const AppInstStatus &appInstStatus, const apl::IProcess::AppTermState termState));
};

}
}

#endif
