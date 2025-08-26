//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef WATCHDOGHELPER_HPP_INCLUDED
#define WATCHDOGHELPER_HPP_INCLUDED

#include "bosch/vrte/saf/watchdog/WatchdogImpl.hpp"
#include "gmock/gmock.h"

namespace tests
{
namespace watchdog
{

/// @brief Overwrites the waitForever function so that we can execute it in tests
class WatchdogImplTest : public bosch::vrte::saf::watchdog::WatchdogImpl
{
public:
    explicit WatchdogImplTest() noexcept : bosch::vrte::saf::watchdog::WatchdogImpl()
    {
    }

    MOCK_METHOD(void, waitForever, (), (const, noexcept, override));
};

}  // namespace watchdog
}  // namespace tests

#endif