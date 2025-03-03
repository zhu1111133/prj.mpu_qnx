//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Thread.hpp
/// @brief      Replacements for pthread_t
/// @copyright  Robert Bosch GmbH  2019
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
void FailThreadAttrInitIn(int callCount);
void FailThreadSetSchedParam(int callCount);
void FailThreadSetSchedPolicy(int callCount);
void FailThreadSetStackSize(int callCount);
void FailThreadSetInheritSched(int callCount);
void FailThreadCtl_rIn(int callCount);

} // namespace testing
} // namespace exm
#endif