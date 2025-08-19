//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Time.hpp
/// @brief      Replacements for time related functions
/// @copyright  Robert Bosch GmbH  2019
/// @author     Christopher Serr

#ifndef FUNCTION_REPLACEMENT_TIME_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_TIME_HPP_INCLUDED

namespace exm
{
namespace testing
{

void FailGetTimeIn(int callCount);
void FailNanosleepIn(int callCount);

} // namespace testing
} // namespace exm
#endif