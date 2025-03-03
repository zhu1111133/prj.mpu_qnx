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
/// @file      tests/VRTE_CT/cm_CT/mockcmextif.cpp
/// @brief     Mock for the external interface plugin (implementation).
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CFG
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "mockcmextif.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

MockCmExternalInterface::MockCmExternalInterface()
    : CPlugin(
          1, "MockCommonExtIf", pluginmanager::EPluginType::externalInterfaceDefault, pluginmanager::EServerPlugin::eh)
{
}

void MockCmExternalInterface::createExternalInterfaces(eh::CIEventHandler& f_eh,
                                                       ecucfg::CIConfigManager& /*f_ecucfg*/,
                                                       persistency::CIPersistencyHandler& /*f_persistency*/)
{
    m_eh = &f_eh;
}

void MockCmExternalInterface::destroyExternalInterfaces()
{
    m_eh = nullptr;
}

void MockCmExternalInterface::registerAtEH(std::shared_ptr<eh::CIEventHandler> f_eh,
                                           const std::string&                  f_name,
                                           bool                                f_isSupervised)
{
    f_eh->intRegisterAtEventHandler(*this, f_name, f_isSupervised);
}

void MockCmExternalInterface::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    LOG_DEBUG() << m_eh->getEventInfo(f_event) << ":" << f_data;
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
        auto it = m_expectedEvents.find(f_event);
        if (it != m_expectedEvents.end() && it->second == f_data)
        {
            m_expectedEvents.erase(f_event);
        }
    }

    if (m_expectedEventsInOrder.empty() && m_expectedEvents.empty())
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_responseReceived = true;
        lock.unlock();
        m_condition.notify_all();
    }

    if (f_event == EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY)
    {
        std::string responseData = JoinStrings({f_data, "1"}, SEPARATOR);
        m_eh->acceptEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, responseData);
    }
}

void MockCmExternalInterface::setExpectedEvent(const uint64_t f_event, const std::string& f_data, bool f_inOrder)
{
    if (f_inOrder)
    {
        m_expectedEventsInOrder.push(std::make_pair(f_event, f_data));
    }
    else
    {
        m_expectedEvents[f_event] = f_data;
    }
}

bool MockCmExternalInterface::waitForResponse(std::chrono::milliseconds f_timeout)
{
    m_responseReceived = false;

    std::unique_lock<std::mutex> lock(m_mutex);
    return m_condition.wait_for(lock, f_timeout, [this]() { return m_responseReceived; });
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
