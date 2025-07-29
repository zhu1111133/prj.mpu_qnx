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
/// @file      Mock_IApplicationError.hpp
/// @brief     Mock for the Interface: REP <-> APL AppInstanceLauncher
/// @author    Arnaud Riess
//====================================================================================

#ifndef _MOCK_IAPPLICATIONERROR_HPP_INCLUDED
#define _MOCK_IAPPLICATIONERROR_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/AppInstId.hpp"
#include "rep/IApplicationError.hpp"

namespace exm
{
namespace testing
{

/*! \class    IApplicationError
 *  \brief    Mock class which defines the Interface between the APL and the REP
 */
class Mock_IApplicationError : public rep::IApplicationError
{
public:
    MOCK_METHOD3(report, void(const ApplicationError errortype, const AppInstId appid, const void* const errordata));
};

} // namespace testing
} // namespace exm

#endif
