//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/eh_eventhandler_UT/utesteventhandlereventconfig.hpp
/// @brief     Configure events in event handler for internal communication header file
///            in unit test  for EH core
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef UTESTEVENTHANDLEREVENTCONFIG_HPP_INCLUDED
#define UTESTEVENTHANDLEREVENTCONFIG_HPP_INCLUDED

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/types.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

// Unique State machine ID for EH
constexpr uint64_t UTEST_EH_STATEMACHINE_ID_DEFAULT = 99UL << EV_OFFS_STATEMACHINE;

//***************************************************************************************
// EH  internal events, not an enum, since it will be extended by the user
constexpr uint64_t EH_TEST_INTERNAL_INVALID = EV_VERSION | EV_EH | UTEST_EH_STATEMACHINE_ID_DEFAULT | 0x000000001UL;
constexpr uint64_t EH_TEST_INTERNAL_STOP    = EV_VERSION | EV_EH | UTEST_EH_STATEMACHINE_ID_DEFAULT | 0x000000002UL;
constexpr uint64_t EH_TEST_EH_CONTEXT       = EV_VERSION | EV_EH | UTEST_EH_STATEMACHINE_ID_DEFAULT | 0x000000003UL;
#ifdef CM_ACTIVATED
constexpr uint64_t EH_TEST_CM_CONTEXT = EV_VERSION | EV_CM | UTEST_EH_STATEMACHINE_ID_DEFAULT | 0x000000004UL;
#endif
constexpr uint64_t EH_TEST_FGM_CONTEXT = EV_VERSION | EV_FGM | UTEST_EH_STATEMACHINE_ID_DEFAULT | 0x000000005UL;
constexpr uint64_t EH_TEST_OSM_CONTEXT = EV_VERSION | EV_OSM | UTEST_EH_STATEMACHINE_ID_DEFAULT | 0x000000006UL;
constexpr uint64_t EH_TEST_SMM_CONTEXT = EV_VERSION | EV_SMM | UTEST_EH_STATEMACHINE_ID_DEFAULT | 0x000000007UL;

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // UTESTEVENTHANDLEREVENTCONFIG_HPP_INCLUDED
