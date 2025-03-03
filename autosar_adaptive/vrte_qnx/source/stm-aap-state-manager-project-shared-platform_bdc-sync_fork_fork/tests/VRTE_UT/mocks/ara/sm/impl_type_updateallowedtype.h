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
/// @file      tests/VRTE_UT/mocks/ara/sm/impl_type_updateallowedtype.h
/// @brief     Mock implementation of UpdateAllowedType
/// @copyright Denso Corporation 2018-2023
/// @author    PiNTeam
//
//=============================================================================

#ifndef IMPL_TYPE_UPDATEALLOWEDTYPE_H_INCLUDED
#define IMPL_TYPE_UPDATEALLOWEDTYPE_H_INCLUDED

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
* UPDATE ALLOWED DATA TYPES
 */
using UpdateAllowedType = enum class UpdateAllowedType : uint8_t {
    kUpdateAllowed   = 0,
    /**********************************************
     * Update is allowed
     */
    kUpdateNotAllowed = 1
    /**********************************************
     * Update is not allowed
     */
};
}  // namespace sm
}  // namespace ara

#endif  // IMPL_TYPE_UPDATEALLOWEDTYPE_H_INCLUDED
