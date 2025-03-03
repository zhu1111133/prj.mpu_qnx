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

/// @file       Sched.hpp
/// @brief      Replacements for scheduler functions
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#ifndef FUNCTION_REPLACEMENT_SCHED_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_SCHED_HPP_INCLUDED

namespace exm
{
namespace testing
{

void SetInvalidScheduler(void);
void ClearScheduler(void);
void FailSetSchedulerIn(int callCount);
void FailGetSchedulerIn(int callCount);
void FailGetParamIn(int callCount);

} // namespace testing
} // namespace exm
#endif
