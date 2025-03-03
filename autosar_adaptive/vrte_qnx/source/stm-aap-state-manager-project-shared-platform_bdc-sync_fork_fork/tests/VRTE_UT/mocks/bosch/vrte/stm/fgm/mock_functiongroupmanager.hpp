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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/fgm/mock_functiongroupmanager.hpp
/// @brief     Mock for class "CFunctionGroupManager"
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_FUNCTIONGROUPMANAGER_HPP_INCLUDED
#define MOCK_FUNCTIONGROUPMANAGER_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "bosch/vrte/stm/fgm/functiongroupmanager.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

/// @brief: Mock implementation of fgm::CFunctionGroupManager
class MockCFunctionGroupManager
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const bosch::vrte::stm::String& f_data));
    MOCK_METHOD0(run, void());
    MOCK_METHOD0(stopSendingAliveTokenResponse, void());
    MOCK_METHOD2(handleEvent, void(uint64_t, const bosch::vrte::stm::String&));
    MOCK_CONST_METHOD1(getFunctionGroup, std::shared_ptr<CIFunctionGroup>(const bosch::vrte::stm::String&));
};

MockCFunctionGroupManager* mockCFunctionGroupManagerPtr = nullptr;

CFunctionGroupManager::CFunctionGroupManager(eh::CIEventHandler&             f_eh,
                                             const bosch::vrte::stm::String& f_subsystemName,
                                             std::chrono::milliseconds       f_eventLoopPushTimeout)
    : m_eh(f_eh)
    , m_events(std::bind(&CFunctionGroupManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::FGM,
               "FGM",
               f_eventLoopPushTimeout)
    , m_subsystemName(f_subsystemName)
    , m_sendAliveTokenResponse(true)
{
}

CFunctionGroupManager::~CFunctionGroupManager() = default;

void CFunctionGroupManager::acceptEvent(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    mockCFunctionGroupManagerPtr->acceptEvent(f_event, f_data);
}

void CFunctionGroupManager::handleEvent(uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    mockCFunctionGroupManagerPtr->handleEvent(f_event, f_data);
}

void CFunctionGroupManager::run()
{
    mockCFunctionGroupManagerPtr->run();
}

std::shared_ptr<CIFunctionGroup> CFunctionGroupManager::getFunctionGroup(const bosch::vrte::stm::String& f_fgName) const
{
    return mockCFunctionGroupManagerPtr->getFunctionGroup(f_fgName);
}

void CFunctionGroupManager::stopSendingAliveTokenResponse()
{
    mockCFunctionGroupManagerPtr->stopSendingAliveTokenResponse();
}

CREATE_MOCK_INSTANCE(MockCFunctionGroupManager, mockCFunctionGroupManagerPtr);

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_FUNCTIONGROUPMANAGER_HPP_INCLUDED
