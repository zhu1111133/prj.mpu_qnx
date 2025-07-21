//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/eh/aracominstanceidentifier.hpp
/// @brief     Central configuration header for ARA::COM instance identifiers
/// @copyright Robert Bosch GmbH 2018-2025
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
static constexpr const char* ARACOM_INSTANCESPECIFIER_UPDATE_ALLOWED{
    "rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_UPAL/PP_UpdateAllowedService"};
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] variable is used, but Coverity does not detect all references
static constexpr const char* ARACOM_INSTANCESPECIFIER_UPDATE_REQUEST{
    "rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_UPRQ/PP_UpdateRequest"};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_EH_ARACOMINSTANCEIDENTIFIER_HPP_INCLUDED
