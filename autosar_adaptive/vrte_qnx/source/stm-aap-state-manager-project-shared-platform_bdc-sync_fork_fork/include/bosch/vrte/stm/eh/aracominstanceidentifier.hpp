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
/// @file      include/bosch/vrte/stm/eh/aracominstanceidentifier.hpp
/// @brief     Central configuration header for ARA::COM instance identifiers
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_EH_ARACOMINSTANCEIDENTIFIER_HPP_INCLUDED
#define BOSCH_VRTE_STM_EH_ARACOMINSTANCEIDENTIFIER_HPP_INCLUDED

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* ARACOM_INSTANCEID_UPDATE_REQUEST{"1"};
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* ARACOM_INSTANCESPECIFIER_UPDATE_ALLOWED{"rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_UPAL/PP_UpdateAllowedService"};
#ifdef CM_ACTIVATED
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* ARACOM_INSTANCEID_TRIGGERIN_GENERIC{"1"};
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* ARACOM_INSTANCEID_TRIGGEROUT_COMPONENTSTATEREQUEST{"1"};
#endif

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_EH_ARACOMINSTANCEIDENTIFIER_HPP_INCLUDED
