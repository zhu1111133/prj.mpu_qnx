//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef MOCK_EVENTNAMES_H_INCLUDED
#define MOCK_EVENTNAMES_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/eh/eventnames.hpp"

#include "mock_base.h"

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
    MOCK_METHOD2(add, bool(uint64_t, const std::string&));
    MOCK_METHOD2(get, bool(uint64_t, std::string&));
};

MockCEventNames* mockMockCEventNamesPtr = nullptr;

bool CEventNames::add(uint64_t f_event, const std::string& f_name)
{
    return mockMockCEventNamesPtr->add(f_event, f_name);
}

bool CEventNames::get(uint64_t f_event, std::string& f_name)
{
    return mockMockCEventNamesPtr->get(f_event, f_name);
}

CEventNames::CEventNames(std::map<uint64_t, const std::string>& f_eventNameMap)
    : m_eventNameMap(f_eventNameMap)
{
}

CREATE_MOCK_INSTANCE(MockCEventNames, mockMockCEventNamesPtr);

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_EVENTNAMES_H_INCLUDED
