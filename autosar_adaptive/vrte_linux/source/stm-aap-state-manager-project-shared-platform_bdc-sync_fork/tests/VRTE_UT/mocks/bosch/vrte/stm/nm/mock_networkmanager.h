//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/local/mock_networkmanager.h
/// @brief     Mock implementation of nm::CNetworkManager
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_NETWORKMANAGER_H_INCLUDED
#define MOCK_NETWORKMANAGER_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/nm/networkmanager.hpp"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace nm
{

/// @brief: Mock implementation of nm::CNetworkManager
class MockCNetworkManager
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
    MOCK_METHOD0(run, void());
};

MockCNetworkManager* mockCNetworkManager = nullptr;

CNetworkManager::CNetworkManager(eh::CIEventHandler&       f_eh,
                                 const std::string&        f_subsystemName,
                                 std::chrono::milliseconds f_eventLoopPushTimeout)
    : m_eh(f_eh)
    , m_events(std::bind(&CNetworkManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::NMS,
               "NMS",
               f_eventLoopPushTimeout)
    , m_subsystemName(f_subsystemName)
{
}

CNetworkManager::~CNetworkManager() = default;

void CNetworkManager::run()
{
    mockCNetworkManager->run();
}

void CNetworkManager::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    return mockCNetworkManager->acceptEvent(f_event, f_data);
}

void CNetworkManager::handleEvent(uint64_t /*f_event*/, const std::string& /*f_data*/) {}

CREATE_MOCK_INSTANCE(MockCNetworkManager, mockCNetworkManager);

}  // namespace nm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_NETWORKMANAGER_H_INCLUDED
