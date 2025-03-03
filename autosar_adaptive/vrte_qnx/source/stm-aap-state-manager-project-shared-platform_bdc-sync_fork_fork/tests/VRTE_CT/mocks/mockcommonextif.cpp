//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/mocks/mockcommonextif.cpp
/// @brief     Mock for the external interface plugin (implementation).
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CFG
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "mockcommonextif.hpp"
#include <algorithm>
#include <thread>

namespace bosch
{
namespace vrte
{
namespace stm
{

MockCommonExternalInterface::MockCommonExternalInterface()
    : CPlugin(
          1, "MockCommonExtIf", pluginmanager::EPluginType::externalInterfaceDefault, pluginmanager::EServerPlugin::eh)
{
}

MockCommonExternalInterface::~MockCommonExternalInterface() {
    std::queue<std::pair<uint64_t, bosch::vrte::stm::String>> emptyExpectedEventsInOrder;
    std::swap( m_expectedEventsInOrder, emptyExpectedEventsInOrder );
    m_expectedEvents.clear();
}

void MockCommonExternalInterface::createExternalInterfaces(eh::CIEventHandler& f_eh,
                                                           ecucfg::CIConfigManager& /*f_ecucfg*/,
                                                           persistency::CIPersistencyHandler& /*f_persistency*/)
{
    m_eh = &f_eh;
}

void MockCommonExternalInterface::destroyExternalInterfaces()
{
    m_eh = nullptr;
}

void MockCommonExternalInterface::registerAtEH(std::shared_ptr<eh::CIEventHandler> f_eh,
                                               const String&                       f_name,
                                               bool                                f_isSupervised)
{
    f_eh->intRegisterAtEventHandler(*this, f_name, f_isSupervised);
}

void MockCommonExternalInterface::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    LOG_DEBUG() << m_eh->getEventInfo(f_event);
    if (!m_expectedEventsInOrder.empty())
    {
        auto result = m_expectedEventsInOrder.front();
        if (result.first == f_event && result.second == f_data)
        {
            m_expectedEventsInOrder.pop();
        }
    }
    if (!m_expectedEvents.empty())
    {
        auto it = std::find(m_expectedEvents.begin(), m_expectedEvents.end(), std::make_pair(f_event, f_data));
        if (it != m_expectedEvents.end())
        {
            m_expectedEvents.erase(it);
        }
    }

    if (m_expectedEventsInOrder.empty() && m_expectedEvents.empty())
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_responseReceived = true;
        lock.unlock();
        m_condition.notify_all();
    }
}

void MockCommonExternalInterface::setExpectedEvent(const uint64_t f_event, const String& f_data, bool f_inOrder)
{
    m_responseReceived = false;
    if (f_inOrder)
    {
        m_expectedEventsInOrder.push(std::make_pair(f_event, f_data));
    }
    else
    {
        m_expectedEvents.push_back(std::make_pair(f_event, f_data));
    }
}

bool MockCommonExternalInterface::waitForResponse(std::function<void()> f_trigger, std::chrono::milliseconds f_timeout)
{
    std::unique_lock<std::mutex> lock(m_mutex);

    f_trigger();
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    return m_condition.wait_for(lock, f_timeout, [this]() { return m_responseReceived; });
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
