//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/sota.hpp
/// @brief     Global definitions for SOTA.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SOTA_HPP_INCLUDED
#define BOSCH_VRTE_STM_SOTA_HPP_INCLUDED

namespace bosch
{
namespace vrte
{
namespace stm
{

///< AfterUpdate is a state that the SOTA sequence will request on function groups after an update.
///< Every function group can match it to the state it wants to enter in that case.
constexpr const char* SPECIAL_FUNCTION_GROUP_STATE_AFTER_UPDATE = "AfterUpdate";

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SOTA_HPP_INCLUDED
