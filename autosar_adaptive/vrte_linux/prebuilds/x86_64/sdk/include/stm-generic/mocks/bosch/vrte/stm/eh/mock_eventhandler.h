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
/// @file      tests/VRTE_UT/mocks/include/bosch/vrte/stm/eh/mock_eventhandler.h
/// @brief     Mock for eh::CIEventHandler
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_EH_MOCK_EVENTHANDLER_H_INCLUDED
#define BOSCH_VRTE_STM_EH_MOCK_EVENTHANDLER_H_INCLUDED

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "gmock/gmock.h"

#include <sstream>
#include <string>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace testing
{

class CMockEventHandler : public eh::CIEventHandler
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t, const std::string&));
    MOCK_METHOD3(intRegisterAtEventHandler,
                 EStdReturnType(eh::CIExternalInterface& ehClient, const std::string& f_name, bool f_isSupervised));
    MOCK_METHOD3(intRemoveClientAtEventHandler,
                 EStdReturnType(eh::CIExternalInterface& ehClient, const std::string& f_name, bool f_isSupervised));
    MOCK_METHOD3(registerClient, void(CIEventAcceptor*, const std::string& f_name, bool f_isSupervised));
    MOCK_METHOD1(registerClient, void(sh::CISupervisionHandler* f_ish));

    std::string getEventInfo(const uint64_t f_event, const std::string& f_data = std::string())
    {
        std::stringstream ss;
        std::string       eventName;

        auto it = bosch::vrte::stm::g_eventNameMap.find(f_event);

        if (it == bosch::vrte::stm::g_eventNameMap.end())
        {
            eventName = bosch::vrte::stm::strevent(f_event);
            ss << eventName;
        }
        else
        {
            eventName = it->second;
            ss << "<" << eventName << ">";
        }

        if (f_data != std::string())
        {
            ss << "<" << f_data << ">";
        }

        return ss.str();
    }
};

}  // namespace testing
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_EH_MOCK_EVENTHANDLER_H_INCLUDED
