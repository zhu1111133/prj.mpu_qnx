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
/// @file      Mock_ITimeoutNotificator.hpp
/// @brief     Interface Mock: Mock implementation for the Timeout interface
/// @author    Daniel Unger
//====================================================================================

#ifndef MOCK_ITIMEOUTNOTIFICATOR_HPP_INCLUDED
#define MOCK_ITIMEOUTNOTIFICATOR_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/ITimeoutNotificator.hpp"

namespace exm
{
namespace testing
{

/*! \brief
 */
class Mock_ITimeoutNotificator : public utils::ITimeoutNotificator
{
public:
    MOCK_METHOD1(TimeoutNotification, void(void* userData));
};
} // namespace testing
} // namespace exm

#endif
