//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Unistd.hpp
/// @brief      Replacements for getgrouplist/getgroups/setgroups function
/// @copyright  Robert Bosch GmbH  2019
/// @author     Daniel Unger

#ifndef FUNCTION_REPLACEMENT_UNISTD_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_UNISTD_HPP_INCLUDED

namespace exm
{
namespace testing
{

void FailGetGroupsIn(int callCount);
void FailGetGroupListIn(int callCount);
void FailSetGroupsIn(int callCount);

} // namespace testing
} // namespace exm
#endif
