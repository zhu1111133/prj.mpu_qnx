//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/eh_eventhandler_UT/utesteventhandlerproject.cpp
/// @brief     Class of project specific implementation for Event Handler
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "utesteventhandlerproject.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CEventHandlerProject::CEventHandlerProject(CIEventNames& f_eventNames, std::chrono::milliseconds f_eventLoopPushTimeout)
    : CEventHandler(f_eventNames, f_eventLoopPushTimeout)
{
}

void CEventHandlerProject::handleEventPublic(uint64_t f_event)
{
    static_cast<void>(f_event);
}
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
