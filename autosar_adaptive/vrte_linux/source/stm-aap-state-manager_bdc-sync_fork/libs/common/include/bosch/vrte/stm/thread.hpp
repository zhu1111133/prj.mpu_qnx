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
/// @file      libs/common/include/bosch/vrte/stm/thread.hpp
/// @brief     CThread class as facade for exm::Thread/std::thread
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_THREAD_HPP_INCLUDED
#define BOSCH_VRTE_STM_THREAD_HPP_INCLUDED

#ifdef STM_USE_EXM_THREAD
#include "bosch/vrte/stm/thread_exm.hpp"
#else
#include "bosch/vrte/stm/thread_std.hpp"
#endif

// Specifying empty namespace for stmcheck.py error
//  "File is in wrong namespace (expected bosch::vrte::stm)"
namespace bosch
{
namespace vrte
{
namespace stm
{

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // #ifndef BOSCH_VRTE_STM_THREAD_HPP_INCLUDED
