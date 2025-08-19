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
/// @file      tests/VRTE_UT/mocks/ara/sm/impl_type_functiongroupstateerrorset.h
/// @brief     Mock implementation of FunctionGroupStateErrorSet
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef IMPL_TYPE_FUNCTIONGROUPSTATEERRORSET_H_INCLUDED
#define IMPL_TYPE_FUNCTIONGROUPSTATEERRORSET_H_INCLUDED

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
 * The potential errors values returned by exm when changing a Function Group stateToDo: remove 1911 from name, it was
 * only used to avoid double type definition and collisionwith old interface
 */
using FunctionGroupStateErrorSet = enum class FunctionGroupStateErrorSet : uint8_t {
    kSuccess = 0U,
    /**********************************************
     * FunctionGroup State change request was executed successfully
     */
    kInvalid = 1U,
    /**********************************************
     * FunctionGroup State change request was invalid e,g, unknown state
     */
    kFailed = 2U,
    /**********************************************
     * FunctionGroup State change request failed due to other reason
     */
    kDelay = 3U
};
}  // namespace sm
}  // namespace ara

#endif  // IMPL_TYPE_FUNCTIONGROUPSTATEERRORSET_H_INCLUDED
