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
/// @file      Mock_IAppInstanceLauncherNotificator.hpp
/// @brief     Interface Mock: Notificator <-> APL AppInstanceLauncher
/// @author    Arnaud Riess
//====================================================================================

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
    MOCK_METHOD3(
            AppInstStatusChanged,
            StdReturnType(const AppInstId& appInstId, const AppInstStatus& appInstStatus, const apl::IProcess::AppTermState termState));
};

} // namespace testing
} // namespace exm

#endif
