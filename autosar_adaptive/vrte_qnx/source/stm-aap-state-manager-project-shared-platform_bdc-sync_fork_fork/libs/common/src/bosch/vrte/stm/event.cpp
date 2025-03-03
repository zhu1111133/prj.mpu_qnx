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
/// @file      libs/common/src/bosch/vrte/stm/event.cpp
/// @brief     A base class which is used to roll out event with clock
///            monotonic timeout.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/simple_stringstream.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "bosch/vrte/stm/types.hpp"

#include <iomanip>  // std::setw(), std::setfill()
#include <sstream>

namespace bosch
{
namespace vrte
{
namespace stm
{

String strevent(uint64_t event, const String& f_data)
{
    String result{};

    if (EV_INVALID == event)
    {
        result = "<EV_INVALID>";
    }
    else
    {
        char buffer[35U + 1U];  // output between 25 and 35 bytes, 1 byte for zero at end
        // 22U for "<version>", 6U for 0xabcd (context in default case), 35U for buffer, 1U for zero at end
        SimpleStringStream<22U + 6U + 35U + 1U> ss{};

        uint64_t version{(event & EV_MASK_VERSION) >> EV_OFFS_VERSION};
        ss << "<" << version << "|";

        // Print the context name (if known) instead of hex value.
        uint8_t context{GetEventSender(event)};
        switch (context)
        {
        case EV_ID_EH:
            ss << "EH";
            break;
#ifdef CM_ACTIVATED
        case EV_ID_CM:
            ss << "CM";
            break;
#endif  // #ifdef CM_ACTIVATED
        case EV_ID_FGM:
            ss << "FGM";
            break;
        case EV_ID_SMM:
            ss << "SMM";
            break;
        case EV_ID_PLG:
            ss << "PLG";
            break;
        case EV_ID_SH:
            ss << "SH";
            break;
        default:
            static_cast<void>(snprintf(buffer, sizeof(buffer), "0x%" PRIX16, static_cast<int16_t>(context)));
            buffer[sizeof(buffer) - 1U] = 0;
            ss << buffer;
            break;
        }

        uint16_t logging{GetEventLoggingFlag(event)};
        uint16_t machine{GetEventStateMachine(event)};
        uint64_t data{GetEventData(event)};

        static_cast<void>(snprintf(buffer, sizeof(buffer), "|0x%01" PRIX16 "|0x%04" PRIX16 "|0x%09" PRIX64 ">",
                                   static_cast<int16_t>(logging), static_cast<int16_t>(machine),
                                   static_cast<int64_t>(data)));
        buffer[sizeof(buffer) - 1U] = 0;
        ss << buffer;
        result = String(ss.c_str());

        // add "f_data" later because this is the variable part of the final string size
        if (f_data != String())
        {
            result += "<" + f_data + ">";
        }
    }

    return result;
}

String CreateFGRequestData(const Vector<String>& f_fgNames, const String& f_state)
{
    String         fgList{JoinStrings(f_fgNames, FUNCTION_GROUP_LIST_DELIMITER)};
    Vector<String> tmp{fgList, f_state};
    return JoinStrings(std::move(tmp), FUNCTION_GROUP_STATE_ADD_DELIMITER);
}

bool ParseFGRequestData(const String& f_data, Vector<String>& f_fgNames, String& f_state)
{
    bool ret{false};
    auto parts{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (parts.size() == 2U)
    {
        f_fgNames = SplitString(parts[0U], FUNCTION_GROUP_LIST_DELIMITER);
        f_state   = parts[1U];
        ret       = true;
    }

    return ret;
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
