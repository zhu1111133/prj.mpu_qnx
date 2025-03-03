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
/// @file      include/bosch/vrte/stm/eh/aracominstanceidentifier.hpp
/// @brief     Central configuration header for ARA::COM instance identifiers
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_EH_ARACOMINSTANCEIDENTIFIER_HPP_INCLUDED
#define BOSCH_VRTE_STM_EH_ARACOMINSTANCEIDENTIFIER_HPP_INCLUDED

#include "ara/core/string_view.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

const ara::core::StringView ARACOM_INSTANCEID_TRIGGEROUT_OSMSTATE              = "1";
const ara::core::StringView ARACOM_INSTANCEID_TRIGGERINOUT_STATEDEFAULTFG      = "1";
const ara::core::StringView ARACOM_INSTANCEID_TRIGGERINOUT_STATEUPDATETFG      = "1000";
const ara::core::StringView ARACOM_INSTANCEID_TRIGGERINOUT_STATEMACHINESTATE   = "1";
const ara::core::StringView ARACOM_INSTANCEID_TRIGGERIN_GENERIC                = "1";
const ara::core::StringView ARACOM_INSTANCEID_TRIGGEROUT_COMPONENTSTATEREQUEST = "1";
const ara::core::StringView ARACOM_INSTANCEID_UPDATE_REQUEST                   = "1";

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // BOSCH_VRTE_STM_EH_ARACOMINSTANCEIDENTIFIER_HPP_INCLUDED
