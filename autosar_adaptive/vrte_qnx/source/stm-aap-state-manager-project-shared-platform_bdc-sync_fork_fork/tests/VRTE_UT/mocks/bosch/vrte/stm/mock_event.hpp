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
/// @file      tests/VRTE_UT/mocks/utilities/mock_event.hpp
/// @brief     A base class which is used to roll out event with clock
///            monotonic timeout.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_EVENT_HPP_INCLUDED
#define MOCK_EVENT_HPP_INCLUDED
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <iomanip>  // std::setw(), std::setfill()
#include <sstream>

namespace bosch
{
namespace vrte
{
namespace stm
{

bosch::vrte::stm::String strevent(uint64_t event, const bosch::vrte::stm::String& f_data)
{
    bosch::vrte::stm::String result;

    if (EV_INVALID == event)
    {
        result = "<EV_INVALID>";
    }
    else
    {
        std::stringstream ss;

        auto version = (event & EV_MASK_VERSION) >> EV_OFFS_VERSION;
        ss << "<" << version << "|";

        // All other numerical values should be encoded as hex values.
        ss << std::uppercase << std::setfill('0') << std::hex;

        // Print the context name (if known) instead of hex value.
        auto context = GetEventSender(event);
        switch (context)
        {
        case EV_ID_EH:
            ss << "EH";
            break;
        case EV_ID_OSM:
            ss << "OSM";
            break;
        case EV_ID_CM:
            ss << "CM";
            break;
        case EV_ID_FGM:
            ss << "FGM";
            break;
        case EV_ID_PLG:
            ss << "PLG";
            break;
        case EV_ID_SH:
            ss << "SH";
            break;
        default:
            ss << "0x" << static_cast<uint16_t>(context);
            break;
        }

        auto logging = GetEventLoggingFlag(event);
        ss << "|0x" << std::setw(1) << logging;

        auto machine = GetEventStateMachine(event);
        ss << "|0x" << std::setw(4) << machine;

        auto data = GetEventData(event);
        ss << "|0x" << std::setw(9) << data << ">";

        if (f_data != bosch::vrte::stm::String())
        {
            ss << "<" << f_data << ">";
        }

        result = ss.str();
    }

    return result;
}

bosch::vrte::stm::String CreateFGRequestData(const Vector<bosch::vrte::stm::String>& f_fgNames,
                                             const bosch::vrte::stm::String&         f_state)
{
    auto                             fgList = JoinStrings(f_fgNames, FUNCTION_GROUP_LIST_DELIMITER);
    Vector<bosch::vrte::stm::String> tmp{fgList, f_state};
    return JoinStrings(std::move(tmp), FUNCTION_GROUP_STATE_ADD_DELIMITER);
}

bool ParseFGRequestData(const bosch::vrte::stm::String&   f_data,
                        Vector<bosch::vrte::stm::String>& f_fgNames,
                        bosch::vrte::stm::String&         f_state)
{
    bool ret{false};

    auto parts = SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER);
    if (parts.size() == 2)
    {
        f_fgNames = SplitString(parts[0], FUNCTION_GROUP_LIST_DELIMITER);
        f_state   = parts[1];
        ret       = true;
    }

    return ret;
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_EVENT_HPP_INCLUDED
