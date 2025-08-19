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
/// @file      tests/VRTE_UT/mocks/ara/sm/impl_type_componentstateclientreturntype.h
/// @brief     Mock implementation of ComponentStateClientReturnType
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef IMPL_TYPE_COMPONENTSTATECLIENTRETURNTYPE_H_INCLUDED
#define IMPL_TYPE_COMPONENTSTATECLIENTRETURNTYPE_H_INCLUDED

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
 * Component status interface types
 */
using ComponentStateClientReturnType = enum class ComponentStateClientReturnType : uint8_t {
    kSuccess = 0U,
    /**********************************************
     * /< component state change successfully completed
     */
    kGeneralError = 1U,
    /**********************************************
     * /< error on interface
     */
    kPending = 2U,
    /**********************************************
     * /< state change accepted for processing, but not accepted for finally being carried out
     */
    kInvalid = 3U,
    /**********************************************
     * /< unknown state
     */
    kAborted = 4U,
    /**********************************************
     * /< confirm of aborted state change due to other state change incoming
     */
    kRejected = 5U,
    /**********************************************
     * /< immediate (in handler function) or delayed (after kPending reporting) information that state was not accepted
     * to be taken. State Management will have to ask again for this state (e.g. with kForced set)
     */
    kUnchanged = 6U
};
}  // namespace sm
}  // namespace ara

#endif  // IMPL_TYPE_COMPONENTSTATECLIENTRETURNTYPE_H_INCLUDED
