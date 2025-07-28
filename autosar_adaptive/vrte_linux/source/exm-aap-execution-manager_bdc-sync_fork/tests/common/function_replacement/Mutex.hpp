//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Mutex.hpp
/// @brief      Replacements for pthread_mutex_t
/// @copyright  Robert Bosch GmbH  2019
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
void FailMutexAttrInitIn(int callCount);
void FailMutexAttrSetTypeIn(int callCount);

} // namespace testing
} // namespace exm
#endif
