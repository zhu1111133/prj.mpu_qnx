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

#ifndef MOCK_OPERATIONALSTATEMANAGER_H_INCLUDED
#define MOCK_OPERATIONALSTATEMANAGER_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "bosch/vrte/stm/osm/operationalstatemanager.hpp"

#include "mock_base.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace osm
{

/// @brief: Mock implementation of osm::COperationalStateManager
class MockCOperationalStateManager
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const std::string& f_data));
    MOCK_METHOD0(run, void());
};

MockCOperationalStateManager* mockCOperationalStateManagerPtr = nullptr;

COperationalStateManager::COperationalStateManager(eh::CIEventHandler&             f_eh,
                                                   pluginmanager::CIPluginManager& f_pluginManager,
                                                   const ecucfg::CIConfigManager&  f_ecucfg,
                                                   const std::string&              f_subsystemName,
                                                   std::chrono::milliseconds       f_eventLoopPushTimeout)
    : m_events(std::bind(&COperationalStateManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::OSM,
               "OSM",
               f_eventLoopPushTimeout)
    , m_eh(f_eh)
    , m_subsystemName(f_subsystemName)
{
    (void)f_pluginManager;
    (void)f_ecucfg;
}

COperationalStateManager::~COperationalStateManager() = default;

void COperationalStateManager::run()
{
    mockCOperationalStateManagerPtr->run();
}

void COperationalStateManager::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    return mockCOperationalStateManagerPtr->acceptEvent(f_event, f_data);
}

CREATE_MOCK_INSTANCE(MockCOperationalStateManager, mockCOperationalStateManagerPtr);

}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_OPERATIONALSTATEMANAGER_H_INCLUDED
