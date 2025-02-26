//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/smm/mock_statemachinemanager.h
/// @brief     Mock implementation of smm::CStateMachineManager
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_STATEMACHINEMANAGER_H_INCLUDED
#define MOCK_STATEMACHINEMANAGER_H_INCLUDED

#include "bosch/vrte/stm/smm/statemachinemanager.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{

/// @brief: Mock implementation of smm::CStateMachineManager
class MockCStateMachineManager : public smm::CIStateMachineManager
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const String& f_data));
    MOCK_METHOD0(run, void());
};

MockCStateMachineManager* mockMockCStateMachineManagerPtr = nullptr;

CStateMachineManager::CStateMachineManager(eh::CIEventHandler& f_eh, const String& f_subsystemName)
    : m_eh(f_eh)
    , m_events(std::bind(&CStateMachineManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::SMM,
               "SMM")
    , m_subsystemName(f_subsystemName)
{
}

CStateMachineManager::~CStateMachineManager() = default;

void CStateMachineManager::run()
{
    mockMockCStateMachineManagerPtr->run();
}

void CStateMachineManager::acceptEvent(const uint64_t f_event, const String& f_data)
{
    return mockMockCStateMachineManagerPtr->acceptEvent(f_event, f_data);
}

void CStateMachineManager::handleEvent(uint64_t /*f_event*/, const String& /*f_data*/) {}

CREATE_MOCK_INSTANCE(MockCStateMachineManager, mockMockCStateMachineManagerPtr);

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_STATEMACHINEMANAGER_H_INCLUDED
