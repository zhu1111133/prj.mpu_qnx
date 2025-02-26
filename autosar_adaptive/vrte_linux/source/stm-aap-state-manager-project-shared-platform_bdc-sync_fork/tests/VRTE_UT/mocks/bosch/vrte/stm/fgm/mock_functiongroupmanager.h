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

#ifndef MOCK_FUNCTIONGROUPMANAGER_H_INCLUDED
#define MOCK_FUNCTIONGROUPMANAGER_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/fgm/functiongroupmanager.hpp"

#include "mock_base.h"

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
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
    MOCK_METHOD0(run, void());
};

MockCFunctionGroupManager* mockCFunctionGroupManagerPtr = nullptr;

CFunctionGroupManager::CFunctionGroupManager(eh::CIEventHandler&       f_eh,
                                             const std::string&        f_subsystemName,
                                             std::chrono::milliseconds f_eventLoopPushTimeout)
    : m_eh(f_eh)
    , m_events(std::bind(&CFunctionGroupManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::FGM,
               "FGM",
               f_eventLoopPushTimeout)
    , m_subsystemName(f_subsystemName)
{
}

CFunctionGroupManager::~CFunctionGroupManager() = default;

void CFunctionGroupManager::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    mockCFunctionGroupManagerPtr->acceptEvent(f_event, f_data);
}

void CFunctionGroupManager::handleEvent(uint64_t /*f_event*/, const std::string& /*f_data*/) {}

void CFunctionGroupManager::run()
{
    mockCFunctionGroupManagerPtr->run();
}

std::shared_ptr<CIFunctionGroup> CFunctionGroupManager::getFunctionGroup(const std::string& /*f_fgName*/) const
{
    return nullptr;
}

CREATE_MOCK_INSTANCE(MockCFunctionGroupManager, mockCFunctionGroupManagerPtr);

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_FUNCTIONGROUPMANAGER_H_INCLUDED
