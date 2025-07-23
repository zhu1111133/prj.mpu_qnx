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
/// @file      tests/VRTE_UT/mocks/ara/sm/impl_type_functiongroupstateresulttype.h
/// @brief     Mock implementation of FunctionGroupStateResultType
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef IMPL_TYPE_FUNCTIONGROUPSTATERESULTTYPE_H_INCLUDED
#define IMPL_TYPE_FUNCTIONGROUPSTATERESULTTYPE_H_INCLUDED

#include "ara/sm/impl_type_functiongroupstateerrorset.h"
#include "ara/sm/impl_type_functiongroupstatetype.h"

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
 * ToDo: change this data type to ara::core:Result when COM team has support for it
 */
using FunctionGroupStateResultType = struct FunctionGroupStateResultType
{
    ara::sm::FunctionGroupStateType     FGStateinResult;
    ara::sm::FunctionGroupStateErrorSet FGError;
};
}  // namespace sm
}  // namespace ara

#endif  // IMPL_TYPE_FUNCTIONGROUPSTATERESULTTYPE_H_INCLUDED
