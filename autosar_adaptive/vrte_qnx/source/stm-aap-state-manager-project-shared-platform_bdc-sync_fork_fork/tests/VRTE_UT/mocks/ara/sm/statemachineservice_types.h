//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/sm/statemachineservice_types.h
/// @brief     Mock implementation of StateMachineService types
/// @copyright DENSO Corporation 2018-2023
/// @author    PiNTeam
//
//=============================================================================

#ifndef STATEMACHINESERVICE_TYPES_H_INCLUDED
#define STATEMACHINESERVICE_TYPES_H_INCLUDED

#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara
{
namespace sm
{
using TransitionRequestType = uint32_t;

using stmStateManagementErrorType = uint8_t;

using OutputRequestState = struct OutputRequestState
{
    ara::sm::stmStateManagementErrorType stmerror;
};
}  // namespace sm
}  // namespace ara

#endif  // STATEMACHINESERVICE_TYPES_H_INCLUDED
