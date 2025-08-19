//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       RLimit.hpp
/// @brief      Replacements for posix rlimit API
/// @copyright  Robert Bosch GmbH  2020
/// @author     Yohan Pistor

#ifndef FUNCTION_REPLACEMENT_RLIMIT_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_RLIMIT_HPP_INCLUDED

namespace exm
{
namespace testing
{

void FailSetRlimitIn(int callCount);
void FailGetRlimitIn(int callCount);

} // namespace testing
} // namespace exm
#endif