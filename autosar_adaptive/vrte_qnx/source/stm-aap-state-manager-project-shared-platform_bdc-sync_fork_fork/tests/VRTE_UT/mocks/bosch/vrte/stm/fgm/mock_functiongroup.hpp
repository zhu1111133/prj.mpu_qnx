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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/fgm/mock_functiongroup.hpp
/// @brief     Mock for class "CFunctionGroup"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_FUNCTIONGROUP_HPP_INCLUDED
#define MOCK_FUNCTIONGROUP_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "bosch/vrte/stm/fgm/functiongroup.hpp"
#include "bosch/vrte/stm/logging.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

/// @brief: Mock implementation of fgm::CFunctionGroup
class MockCFunctionGroup
{
public:
    MOCK_METHOD0(getName, const String&());
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const String& f_data));
    MOCK_METHOD2(handleEvent, void(const uint64_t f_event, const String& f_data));
};

MockCFunctionGroup* mockCFunctionGroupPtr = nullptr;

CFunctionGroup::CFunctionGroup(const String& f_name, eh::CIEventHandler& f_eh, CIFunctionGroupManager& f_fgm)
    // Reference members have to be initialized, although we will never use them.
    // This also goes for the event loop. We will never start it, therefore it does not need an actual
    // method to call.
    : m_name(f_name)
    , m_events([](const uint64_t, const String&) {}, CLogger::Context::FGM, "")
    , m_eh(f_eh)
    , m_fgm(f_fgm)
{
}

CFunctionGroup::~CFunctionGroup() {}

const String& CFunctionGroup::getName() const
{
    return mockCFunctionGroupPtr->getName();
}

void CFunctionGroup::acceptEvent(const uint64_t f_event, const String& f_data)
{
    mockCFunctionGroupPtr->acceptEvent(f_event, f_data);
}

void CFunctionGroup::handleEvent(const uint64_t f_event, const String& f_data)
{
    mockCFunctionGroupPtr->handleEvent(f_event, f_data);
}

CREATE_MOCK_INSTANCE(MockCFunctionGroup, mockCFunctionGroupPtr);

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_FUNCTIONGROUP_HPP_INCLUDED
