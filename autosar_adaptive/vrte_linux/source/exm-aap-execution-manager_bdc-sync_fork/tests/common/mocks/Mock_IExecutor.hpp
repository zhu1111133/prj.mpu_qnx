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
 *  \brief     Interface Mock: PRD <-> APL AppInstanceLauncher
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef _MOCK_IEXECUTOR_HPP_INCLUDED
#define _MOCK_IEXECUTOR_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/AppInstId.hpp"
#include "apl/IExecutor.hpp"

namespace exm
{
namespace testing
{

/*! \class    Mock_IExecutor
 *  \brief    Mock class which defines the Interface between the APL and the PRD
 */
class Mock_IExecutor : public apl::IExecutor
{
public:
    /*! Spawn a process
     * \param[in]   app_id        Instance Id of Application
     * \param[in]   isReporting   Application Reporting Flag
     *
     * \return  StdReturnType
     * \retval  OK                OK
     * \retval  GENERAL_ERROR     Error occurred
     */
    MOCK_METHOD2(spawn, StdReturnType(const AppInstId appInstId, const bool isReporting));

    /*! Kill a process
     * \param[in]   app_id        Instance Id of Application
     * \param[in]   isReporting   Application Reporting Flag
     *
     * \return  StdReturnType
     * \retval  OK                OK
     * \retval  GENERAL_ERROR     Error occurred
     */
    MOCK_METHOD2(terminateForced, StdReturnType(const AppInstId appInstId, const bool isReporting));

    /*! Terminate a process
     * \param[in]   app_id        Instance Id of Application
     * \param[in]   isReporting   Application Reporting Flag
     *
     * \return  StdReturnType
     * \retval  OK                OK
     * \retval  GENERAL_ERROR     Error occurred
     */
    MOCK_METHOD2(terminate, StdReturnType(const AppInstId appInstId, const bool isReporting));

};

}
}

#endif
