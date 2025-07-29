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

/// @file       SysConf.hpp
/// @brief      Replacements for sysconf and co.
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Christopher Serr

#ifndef FUNCTION_REPLACEMENT_SYSCONF_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_SYSCONF_HPP_INCLUDED

namespace exm
{
namespace testing
{

void FailSysConfIn(int callCount, long int returnValue);

} // namespace testing
} // namespace exm
#endif
