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
/// @file      tests/VRTE_UT/eh_eventhandler_UT/utesteventhandlerproject.hpp
/// @brief     Header of unit test project specific implementation for Event Handler
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef UTESTEVENTHANDLERPROJECT_HPP_INCLUDED
#define UTESTEVENTHANDLERPROJECT_HPP_INCLUDED

#include "bosch/vrte/stm/eh/eventhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class CEventHandlerProject : public CEventHandler
{
public:
    /// @ brief     Constructor of EventHandlerProject
    CEventHandlerProject(CIEventNames&             f_eventNames,
                         std::chrono::milliseconds f_eventLoopPushTimeout = std::chrono::seconds(10));
    virtual void handleEventPublic(uint64_t f_event);
};  // class CEventHandlerProject

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // UTESTEVENTHANDLERPROJECT_HPP_INCLUDED
