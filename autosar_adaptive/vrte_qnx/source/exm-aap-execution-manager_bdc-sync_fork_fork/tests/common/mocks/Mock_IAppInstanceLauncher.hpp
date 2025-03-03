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
/// @file      Mock_IAppInstanceLauncher.hpp
/// @brief     Mock for the Interface: FGC <-> SCL AppInstanceLauncher
/// @author    Christopher Schwager
//====================================================================================

#ifndef _IMOCKAPPINSTLAUNCHER_HPP_INCLUDED
#define _IMOCKAPPINSTLAUNCHER_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/AppInstId.hpp"
#include "apl/IAppInstanceLauncher.hpp"

namespace exm
{
namespace testing
{

/*! \class    Mock_IAppInstanceLauncher
 *  \brief    Mock class which defines the Interface between the FGC and the SCL
 */
class Mock_IAppInstanceLauncher : public IAppInstanceLauncher
{
public:
    /*! Start an Application Instance Mock
     *
     * \param[in]   appInstId       Id of the Application Instance to be started
     * \param[in]   handler         Pointer to a IAppInstanceLauncherNotificator instance
     *
     * \return  StdReturnType
     * \retval  OK              OK
     * \retval  GENERAL_ERROR   Error occurred
     */
    MOCK_METHOD2(StartAppInst, StdReturnType(const AppInstId& appInstId, IAppInstanceLauncherNotificator* const handler));

    /*! Start a request for verification of unexpected termination outside a state transition for Application Instance Mock
     *
     * \param[in]   appInstId       Id of the Application Instance to be started for verification
     * \param[in]   handler         Pointer to a IAppInstanceLauncherNotificator instance
     *
     * \return  StdReturnType
     * \retval  OK              OK
     * \retval  GENERAL_ERROR   Error occurred
     */
    MOCK_METHOD2(
            StartCheckingForUnexpectedTermination,
            StdReturnType(const AppInstId appInstId, IAppInstanceLauncherNotificator* const handler));

    /*! Stop an Application Instance Mock
     *
     * \param[in]   appInstId       Id of the Application Instance to be stopped
     * \param[in]   handler         Pointer to a IAppInstanceLauncherNotificator instance
     *
     * \return  StdReturnType
     * \retval  OK              OK
     * \retval  GENERAL_ERROR   Error occurred
     */
    MOCK_METHOD2(StopAppInst, StdReturnType(const AppInstId& appInstId, IAppInstanceLauncherNotificator* const handler));
};

} // namespace testing
} // namespace exm

#endif
