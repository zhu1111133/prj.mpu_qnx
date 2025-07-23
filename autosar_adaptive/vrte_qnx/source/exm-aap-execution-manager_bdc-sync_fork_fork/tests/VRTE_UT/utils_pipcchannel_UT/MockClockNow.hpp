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
//
/// @file      MockClockNow.hpp
/// @brief     Mock class for std::chrono::steady_clock::now
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Maria Sumedre
//====================================================================================

#ifndef MOCK_CLOCK_NOW
#define MOCK_CLOCK_NOW

#include <gmock/gmock.h>

#include <chrono>


using time_point_alias = std::chrono::time_point<std::chrono::steady_clock,  std::chrono::nanoseconds>;

class MockClockNow
{
public:
    MOCK_METHOD(time_point_alias, GetNow, ());
};
static MockClockNow* mock_clock_now = nullptr;

namespace std
{
namespace chrono
{
struct mock_steady_clock
{
      typedef chrono::nanoseconds 			                duration;
      typedef duration::rep	  				                rep;
      typedef duration::period	  			                period;
      typedef chrono::time_point<steady_clock, duration> 	time_point;

      static constexpr bool is_steady = true;

      static time_point now() noexcept {
        auto result = mock_clock_now->GetNow();
        return result;
      }
};
}
}

#define steady_clock mock_steady_clock


#endif  // MOCK_POSIX
