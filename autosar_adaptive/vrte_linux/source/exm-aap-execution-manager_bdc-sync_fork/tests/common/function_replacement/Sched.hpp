//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Sched.hpp
/// @brief      Replacements for scheduler functions
/// @copyright  Robert Bosch GmbH  2019
/// @author     

#ifndef FUNCTION_REPLACEMENT_SCHED_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_SCHED_HPP_INCLUDED

namespace exm
{
namespace testing
{

void SetInvalidScheduler (void);
void ClearScheduler(void);
void FailSetSchedulerIn(int callCount);
void FailGetSchedulerIn(int callCount);
void FailGetParamIn(int callCount);

} // namespace testing
} // namespace exm
#endif
