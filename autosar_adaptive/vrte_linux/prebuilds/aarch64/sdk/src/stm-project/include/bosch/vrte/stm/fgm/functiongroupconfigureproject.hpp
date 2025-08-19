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
/// @file      include/bosch/vrte/stm/fgm/functiongroupconfigureproject.hpp
/// @brief     Function Group Configure for StM
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_FGM_FUNCTIONGROUPCONFIGUREPROJECT_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_FUNCTIONGROUPCONFIGUREPROJECT_HPP_INCLUDED

#include "ara/exec/exec_error_domain.h"

#include <cstdint>
#include <map>
#include <string>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

enum class EFunctionGroupStateId : uint64_t
{
    kOff = 0,
    kOn,
    kStartup,
    kShutdown,
    kShutdownOS,
    kRestart,
    kRestartOS,
    kInvalidState,
    kRunning,
    kVerify,
    kUpdate,
    kCalibrate,
    kTotal
};

enum class EFunctionGroupStateErrorSet : uint64_t
{
    kSuccess = 0,
    kInvalid = 1,
    kFailed  = 2,
    kDelay   = 3,
    kTotal
};

/// The total number of state change tries.
static constexpr int8_t g_stateChangeRetryCount = 3;

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_FGM_FUNCTIONGROUPCONFIGUREPROJECT_HPP_INCLUDED
