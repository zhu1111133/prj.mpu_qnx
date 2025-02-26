//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Stdio.hpp
/// @brief      Replacements for stdio functions
/// @copyright  Robert Bosch GmbH  2019
/// @author     Christopher Serr

#ifndef FUNCTION_REPLACEMENT_STDIO_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_STDIO_HPP_INCLUDED

#include <unistd.h>

namespace exm
{
namespace testing
{

void FailWriteIn(int callCount, ssize_t returnValue);
void FailReadIn(int callCount, ssize_t returnValue, int errnoValue = 0);
void FailPollIn(int callCount, int returnValue);

} // namespace testing
} // namespace exm
#endif
