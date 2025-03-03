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

#ifndef MOCK_STARTUPMANAGER_H_INCLUDED
#define MOCK_STARTUPMANAGER_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/sm/startupmanager.hpp"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sm
{

/// @brief: Mock implementation of sm::CStartupManager
class MockCStartupManager
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
    MOCK_METHOD0(run, void());
};

MockCStartupManager* mockCStartupManagerPtr = nullptr;

CStartupManager::CStartupManager(eh::CIEventHandler&       f_eh,
                                 const std::string&        f_subsystemName,
                                 std::chrono::milliseconds f_eventLoopPushTimeout)
    : m_events(std::bind(&CStartupManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::SM,
               "SM",
               f_eventLoopPushTimeout)
    , m_startupFinished(false)
    , m_isMachineStateStartupReached(false)
    , m_eh(f_eh)
    , m_subsystemName(f_subsystemName)
{
}

CStartupManager::~CStartupManager() = default;

void CStartupManager::run()
{
    mockCStartupManagerPtr->run();
}

void CStartupManager::onStartupFinishedReached() {}

bool CStartupManager::addToFGDatabase(const FGStartupConfiguration& /*f_fgInfo*/)
{
    return true;
}

void CStartupManager::activateNextFGs() {}

void CStartupManager::activateFG(const FGStartupConfiguration& /*f_fgInfo*/) {}

bool CStartupManager::inDatabase(std::string /*f_fgName*/) const
{
    return true;
}

bool CStartupManager::hasUnresolvedDependencies(const FGStartupConfiguration& /*f_fgInfo*/) const
{
    return true;
}

void CStartupManager::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    return mockCStartupManagerPtr->acceptEvent(f_event, f_data);
}

void CStartupManager::machineStateStartupReached() {}

bool CStartupManager::isMachineStateStartupReached() const
{
    return true;
}

void CStartupManager::processRemainingFGs() {}

void CStartupManager::resolveFGSyncPoint(const FGSyncPoint& /*f_syncPoint*/) {}

void CStartupManager::handleEvent(uint64_t /*f_event*/, const std::string& /*f_data*/) {}

CREATE_MOCK_INSTANCE(MockCStartupManager, mockCStartupManagerPtr);

}  // namespace sm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_STARTUPMANAGER_H_INCLUDED
