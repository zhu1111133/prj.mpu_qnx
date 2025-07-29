//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/eh_eventhandler_UT/utesteventhandlerpublic.cpp
/// @brief     Unit test project specific implementation for Event Handler
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#include "utesteventhandlerpublic.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CEventHandlerPublic::CEventHandlerPublic(CIEventNames& f_eventNames)
    : CEventHandlerProject(f_eventNames)
{
}

void CEventHandlerPublic::handleEventPublic(uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    handleEvent(f_event, f_data);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
