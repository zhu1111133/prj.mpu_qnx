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
/// @file      Mock_ICriticalError.hpp
/// @brief     Mock for the Interface: REP <-> Any other component
/// @author    baetz
//====================================================================================

#ifndef _MOCK_ICRITICALERROR_HPP_INCLUDED
#define _MOCK_ICRITICALERROR_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "rep/ICriticalError.hpp"

namespace exm
{
namespace testing
{

/*! \class    Mock_ICriticalError
 *  \brief    Mock class which defines the Interface between the APL and the REP
 */
class Mock_ICriticalError : public rep::ICriticalError
{
public:
    /**
     * \brief Report critical error mock.
     *
     * \param[in]   errortype       Type of error as defined in ICriticalError.
     *
     * \return void
     */
    MOCK_METHOD1(report, void(const CriticalError errortype));
};

} // namespace testing
} // namespace exm

#endif
