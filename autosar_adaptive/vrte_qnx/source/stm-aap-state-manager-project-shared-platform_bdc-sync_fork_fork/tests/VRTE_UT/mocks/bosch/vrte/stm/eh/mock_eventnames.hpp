//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/eh/mock_eventnames.hpp
/// @brief     Mock class for CEventNames
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_EVENTNAMES_HPP_INCLUDED
#define MOCK_EVENTNAMES_HPP_INCLUDED

#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/mock_base.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class MockCEventNames
{
public:
    MOCK_METHOD2(add, bool(uint64_t, const bosch::vrte::stm::String&));
    MOCK_METHOD2(get, bool(uint64_t, bosch::vrte::stm::String&));
};

MockCEventNames* mockMockCEventNamesPtr = nullptr;

bool CEventNames::add(uint64_t f_event, const bosch::vrte::stm::String& f_name)
{
    return mockMockCEventNamesPtr->add(f_event, f_name);
}

bool CEventNames::get(uint64_t f_event, bosch::vrte::stm::String& f_name)
{
    return mockMockCEventNamesPtr->get(f_event, f_name);
}

CEventNames::CEventNames(std::map<uint64_t, const std::string>& f_eventNameMap)
{
    for (auto& it : f_eventNameMap)
    {
        m_eventNameMap.insert(
            std::pair<uint64_t, const bosch::vrte::stm::String>(it.first, bosch::vrte::stm::String(it.second.c_str())));
    }
}

CREATE_MOCK_INSTANCE(MockCEventNames, mockMockCEventNamesPtr);

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_EVENTNAMES_HPP_INCLUDED
