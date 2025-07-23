//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       CondVar.hpp
/// @brief      Replacements for pthread_cond*
/// @copyright  Robert Bosch GmbH  2019
/// @author     Christopher Serr

#ifndef FUNCTION_REPLACEMENT_CONDVAR_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_CONDVAR_HPP_INCLUDED

namespace exm
{
namespace testing
{

void FailCondAttrInitIn(int callCount);
void FailCondAttrSetClockIn(int callCount);
void FailCondAttrSetPSharedIn(int callCount);
void FailCondInitIn(int callCount);
void FailCondBroadcastIn(int callCount);
void FailCondSignalIn(int callCount);
void FailCondTimedWaitIn(int callCount);

} // namespace testing
} // namespace exm
#endif
