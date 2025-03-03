//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/src/bosch/vrte/stm/version.cpp
/// @brief     Implementation of the logging API helper functions.
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/version.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

const char* GitHash()
{
#ifdef _GIT_HASH_
    return _GIT_HASH_;
#else
    return "undefined";
#endif
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
