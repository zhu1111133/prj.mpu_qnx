//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/persistency_CT/mockextif.cpp
/// @brief     Mock for the external interface plugin (implementation).
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CFG
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "mockextif.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

MockExternalInterface::MockExternalInterface()
    : CPlugin(
          "MockCommonExtIf", 1, pluginmanager::EPluginType::externalInterfaceDefault, pluginmanager::EServerPlugin::eh)
{
}

MockExternalInterface::~MockExternalInterface() {}

void MockExternalInterface::createExternalInterfaces(eh::CIEventHandler& f_eh,
                                                     ecucfg::CIConfigManager& /*f_ecucfg*/,
                                                     persistency::CIPersistencyHandler& /*f_persistency*/)
{
    m_eh = &f_eh;
}

void MockExternalInterface::destroyExternalInterfaces()
{
    m_eh = nullptr;
}

void MockExternalInterface::registerAtEH(std::shared_ptr<eh::CIEventHandler> f_eh,
                                         const std::string&                  f_name,
                                         bool                                f_isSupervised)
{
    f_eh->intRegisterAtEventHandler(*this, f_name, f_isSupervised);
}

void MockExternalInterface::SetExpectedEvent(const uint64_t f_event, const std::string& f_data)
{
    m_expectedEvents.push(std::make_pair(f_event, f_data));
}

void MockExternalInterface::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    LOG_DEBUG() << m_eh->getEventInfo(f_event);

    auto result = m_expectedEvents.front();
    if (result.first == f_event && result.second == f_data)
    {
        m_expectedEvents.pop();
    }

    if (m_expectedEvents.empty())
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_responseReceived = true;
        lock.unlock();
        m_condition.notify_all();
    }
}

bool MockExternalInterface::waitForResponse(std::chrono::milliseconds f_timeout)
{
    m_responseReceived = false;

    std::unique_lock<std::mutex> lock(m_mutex);
    return m_condition.wait_for(lock, f_timeout, [this]() { return m_responseReceived; });
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
