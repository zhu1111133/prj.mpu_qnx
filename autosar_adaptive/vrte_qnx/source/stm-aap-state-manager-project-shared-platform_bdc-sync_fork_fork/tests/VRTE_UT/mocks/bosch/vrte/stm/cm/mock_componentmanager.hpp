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
//=============================================================================

#ifndef MOCK_COMPONENTMANAGER_HPP_INCLUDED
#define MOCK_COMPONENTMANAGER_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "bosch/vrte/stm/cm/componentmanager.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

using namespace pluginmanager;

class MockCComponentManager
{
public:
    MOCK_METHOD2(acceptEvent, void(const uint64_t f_event, const bosch::vrte::stm::String& f_data));
    MOCK_METHOD0(run, void());
    MOCK_METHOD0(getComponentDebugInfos, Vector<bosch::vrte::stm::cm::CIComponentManager::ComponentDebugInfo>());
};

MockCComponentManager* mockCComponentManagerPtr = nullptr;

CComponentManager::CComponentManager(eh::CIEventHandler&             f_eh,
                                     CIPluginManager&                f_plugins,
                                     const bosch::vrte::stm::String& f_subsystemName,
                                     std::chrono::milliseconds       f_eventLoopPushTimeout)
    : m_events(std::bind(&CComponentManager::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::CM,
               "CM",
               f_eventLoopPushTimeout)
    , m_eh(f_eh)
    , m_plugins(f_plugins)
    , m_subsystemName(f_subsystemName)
{
}

CComponentManager::~CComponentManager() = default;

void CComponentManager::onComponentRegistered(std::shared_ptr<CIComponent>) {}

void CComponentManager::onComponentChangedState(std::shared_ptr<CIComponent>) {}

void CComponentManager::acceptEvent(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    mockCComponentManagerPtr->acceptEvent(f_event, f_data);
}

void CComponentManager::handleEvent(uint64_t /*f_event*/, const bosch::vrte::stm::String& /*f_data*/) {}

Vector<bosch::vrte::stm::cm::CIComponentManager::ComponentDebugInfo> CComponentManager::getComponentDebugInfos()
{
    return mockCComponentManagerPtr->getComponentDebugInfos();
}

void CComponentManager::run()
{
    mockCComponentManagerPtr->run();
}

void CComponentManager::forwardToPlugins(uint64_t /*f_event*/, const bosch::vrte::stm::String& /*f_data*/) {}

CREATE_MOCK_INSTANCE(MockCComponentManager, mockCComponentManagerPtr);

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_COMPONENTMANAGER_HPP_INCLUDED
