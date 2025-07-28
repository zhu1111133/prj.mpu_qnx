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
/// @file      Mock_IExecutor.hpp
/// @brief     Mock for the Interface: PRD <-> APL AppInstanceLauncher
/// @author    Arnaud Riess
//====================================================================================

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

} // namespace testing
} // namespace exm

#endif
