//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/eh/utesteventhandlerpublic.hpp
/// @brief     Header of unit test project specific implementation for Event Handler
///            Making handleEvent() public.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef UTESTEVENTHANDLERPUBLIC_HPP_INCLUDED
#define UTESTEVENTHANDLERPUBLIC_HPP_INCLUDED

#include "utesteventhandlerproject.hpp"
#include <cstdint>
#include <string>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class CEventHandlerPublic : public CEventHandlerProject
{
public:
    CEventHandlerPublic(CIEventNames& f_eventNames);
    void handleEventPublic(uint64_t f_event, const std::string& f_data = std::string());
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // UTESTEVENTHANDLERPUBLIC_HPP_INCLUDED
