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

/// @file       Mutex.hpp
/// @brief      Replacements for pthread_mutex_t
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Christopher Serr

#ifndef FUNCTION_REPLACEMENT_MUTEX_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_MUTEX_HPP_INCLUDED

namespace exm
{
namespace testing
{

void FailLockingIn(int callCount);
void FailTryLockIn(int callCount);
void FailLockingInThreadLocal(int callCount);
void FailUnlockingIn(int callCount);
void FailUnlockingInThreadLocal(int callCount);
void FailMutexInitIn(int callCount);
void FailMutexDestroyIn(int callCount);
void FailMutexAttrInitIn(int callCount);
void FailMutexAttrSetTypeIn(int callCount);
void FailMutexAttrDestroyIn(int callCount);
} // namespace testing
} // namespace exm
#endif
