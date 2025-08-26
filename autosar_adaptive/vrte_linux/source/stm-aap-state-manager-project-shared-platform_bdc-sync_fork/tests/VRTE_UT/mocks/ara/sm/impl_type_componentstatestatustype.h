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
/// @file      tests/VRTE_UT/mocks/ara/sm/impl_type_componentstatestatustype.h
/// @brief     Mock implementation of ComponentStateStatusType
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef IMPL_TYPE_COMPONENTSTATESTATUSTYPE_H_INCLUDED
#define IMPL_TYPE_COMPONENTSTATESTATUSTYPE_H_INCLUDED

#include "ara/core/string.h"
#include "ara/sm/impl_type_componentstateclientreturntype.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara
{
namespace sm
{
using ComponentStateStatusType = struct ComponentStateStatusType
{
    ara::core::String                       Component;
    ara::core::String                       State;
    ara::sm::ComponentStateClientReturnType Status;
};
}  // namespace sm
}  // namespace ara

#endif  // IMPL_TYPE_COMPONENTSTATESTATUSTYPE_H_INCLUDED
