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

/// @file       Signal.hpp
/// @brief      Replacements for kill
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Daniel Unger

#ifndef FUNCTION_REPLACEMENT_SIGNAL_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_SIGNAL_HPP_INCLUDED

namespace exm
{
namespace testing
{

void FailKillIn(int callCount);
void SuccessKillIn(int callCount);
void FailSigactionIn(int callCount);

} // namespace testing
} // namespace exm
#endif
