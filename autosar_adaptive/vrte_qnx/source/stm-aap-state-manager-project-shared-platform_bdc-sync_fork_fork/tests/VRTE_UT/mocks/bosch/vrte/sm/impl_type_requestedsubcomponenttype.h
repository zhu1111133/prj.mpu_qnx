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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/sm/impl_type_requestedsubcomponenttype.h
/// @brief     Mock implementation of RequestedSubComponentType
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef IMPL_TYPE_REQUESTEDSUBCOMPONENTTYPE_H_INCLUDED
#define IMPL_TYPE_REQUESTEDSUBCOMPONENTTYPE_H_INCLUDED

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
 * Enum defining the requested sub-component type
 */
using RequestedSubComponentType = enum class RequestedSubComponentType : uint8_t { kOsm = 1U, kCm = 2U };
}  // namespace sm
}  // namespace vrte
}  // namespace bosch

#endif  // IMPL_TYPE_REQUESTEDSUBCOMPONENTTYPE_H_INCLUDED
