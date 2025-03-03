//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       SysConf.hpp
/// @brief      Replacements for sysconf and co.
/// @copyright  Robert Bosch GmbH  2019
/// @author     Christopher Serr

#ifndef FUNCTION_REPLACEMENT_SYSCONF_HPP_INCLUDED
#define FUNCTION_REPLACEMENT_SYSCONF_HPP_INCLUDED

namespace exm
{
namespace testing
{

void FailSysConfIn(int callCount, long int returnValue);

} // namespace testing
} // namespace exm
#endif
