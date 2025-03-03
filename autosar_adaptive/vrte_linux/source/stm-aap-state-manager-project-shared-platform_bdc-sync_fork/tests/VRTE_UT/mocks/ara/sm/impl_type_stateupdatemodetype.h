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
/// @file      tests/VRTE_UT/mocks/ara/sm/impl_type_stateupdatemodetype.h
/// @brief     Mock implementation of StateUpdateModeType
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef IMPL_TYPE_STATEUPDATEMODETYPE_H_INCLUDED
#define IMPL_TYPE_STATEUPDATEMODETYPE_H_INCLUDED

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
/**********************************************
 * *****************************************************************************************************************STM
 * COMPONENT DATA
 * TYPES*****************************************************************************************************************component
 * request type
 */
using StateUpdateModeType = enum class StateUpdateModeType : uint8_t { kInvalid = 0U, kVoluntary = 1U, kForced = 2U };
}  // namespace sm
}  // namespace ara

#endif  // IMPL_TYPE_STATEUPDATEMODETYPE_H_INCLUDED
