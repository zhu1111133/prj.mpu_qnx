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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/sm/impl_type_genericstaterequesttype.h
/// @brief     Mock implementation of GenericStateRequestType
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef IMPL_TYPE_GENERICSTATEREQUESTTYPE_H_INCLUDED
#define IMPL_TYPE_GENERICSTATEREQUESTTYPE_H_INCLUDED

#include "bosch/vrte/sm/impl_type_requestedcomponentstatetype.h"
#include "bosch/vrte/sm/impl_type_requestedosmstatetype.h"
#include "bosch/vrte/sm/impl_type_requestedsubcomponenttype.h"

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
 * Structure defining the data type for Field Trigger
 */
using GenericStateRequestType = struct GenericStateRequestType
{
    bosch::vrte::sm::RequestedSubComponentType   requestType;
    bosch::vrte::sm::RequestedComponentStateType cmState;
    bosch::vrte::sm::RequestedOsmStateType       osmState;
};
}  // namespace sm
}  // namespace vrte
}  // namespace bosch

#endif  // IMPL_TYPE_GENERICSTATEREQUESTTYPE_H_INCLUDED
