//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     Interface Mock: FGC <-> SCL AppInstanceLauncher
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Christopher Schwager
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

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
    MOCK_METHOD2(StartAppInst, StdReturnType(
            const AppInstId &appInstId,
            IAppInstanceLauncherNotificator * const handler));

    /*! Stop an Application Instance Mock
     *
     * \param[in]   appInstId       Id of the Application Instance to be stopped
     * \param[in]   handler         Pointer to a IAppInstanceLauncherNotificator instance
     *
     * \return  StdReturnType
     * \retval  OK              OK
     * \retval  GENERAL_ERROR   Error occurred
     */
    MOCK_METHOD2(StopAppInst, StdReturnType(
            const AppInstId &appInstId, IAppInstanceLauncherNotificator * const handler));
};

}
}

#endif
