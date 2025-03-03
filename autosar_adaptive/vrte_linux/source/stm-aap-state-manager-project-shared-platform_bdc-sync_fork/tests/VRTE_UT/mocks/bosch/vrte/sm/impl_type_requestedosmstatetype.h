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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/sm/impl_type_requestedosmstatetype.h
/// @brief     Mock implementation of RequestedOsmStateType
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef IMPL_TYPE_REQUESTEDOSMSTATETYPE_H_INCLUDED
#define IMPL_TYPE_REQUESTEDOSMSTATETYPE_H_INCLUDED

#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace bosch
{
namespace vrte
{
namespace sm
{
/**********************************************
 * Enum defining the OSM states.Note that not all states can be requested by external application
 */
using RequestedOsmStateType = enum class RequestedOsmStateType : uint32_t {
    kInit            = 1U,
    kRun             = 2U,
    kUpdate          = 3U,
    kCalibrate       = 4U,
    kDiagnostic      = 5U,
    kPrepareShutdown = 6U,
    kShutdown        = 7U
};
}  // namespace sm
}  // namespace vrte
}  // namespace bosch

#endif  // IMPL_TYPE_REQUESTEDOSMSTATETYPE_H_INCLUDED
