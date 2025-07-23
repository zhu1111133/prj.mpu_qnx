//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Wait.hpp
/// @brief      Replacements for waitid
/// @copyright  Robert Bosch GmbH  2019
/// @author     Daniel Unger

#ifndef FUNCTION_REPLACEMENT_WAIT_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_WAIT_HPP_INCLUDED

#include <sys/wait.h>

namespace exm
{
namespace testing
{

void SetSigInfo(siginfo_t __siginfo_ret);
void FailWaitIdIn(int callCount);

} // namespace testing
} // namespace exm
#endif
