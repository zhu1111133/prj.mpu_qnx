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

/// @file       Thread.hpp
/// @brief      Replacements for pthread_t
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Christopher Serr

#ifndef FUNCTION_REPLACEMENT_THREAD_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_THREAD_HPP_INCLUDED

namespace exm
{
namespace testing
{

void FailThreadCreateIn(int callCount);
void ReplaceThreadCreateArgWithNullptrIn(int callCount);
void FailThreadJoinIn(int callCount);
void FailThreadCancelIn(int callCount);
void FailThreadSetNameNpIn(int callCount);
void FailThreadAttrInitIn(int callCount);
void FailThreadAttrDestroyIn(int callCount);
void FailThreadSetSchedParam(int callCount);
void FailThreadSetSchedPolicy(int callCount);
void FailThreadSetStackSize(int callCount);
void FailThreadSetInheritSched(int callCount);
void FailThreadCtl_rIn(int callCount);
// void FailThreadGetSchedParam(int callCount); // Disabled because it does not work with QNX

} // namespace testing
} // namespace exm
#endif