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
/// @file      tests/VRTE_CT/sota_CT/mockupdaterequestinterface.cpp
/// @brief     Mock for the update request interface plugin (implementation).
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CFG
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "mockupdaterequestinterface.hpp"

#include <algorithm>
#include <iostream>

namespace bosch
{
namespace vrte
{
namespace stm
{

MockUpdateRequestInterface::MockUpdateRequestInterface()
    : CPlugin(
          1, "MockUCMPlugin", pluginmanager::EPluginType::externalInterfaceDefault, pluginmanager::EServerPlugin::eh)
{
}

MockUpdateRequestInterface::~MockUpdateRequestInterface() {}

void MockUpdateRequestInterface::createExternalInterfaces(eh::CIEventHandler& f_eh,
                                                          ecucfg::CIConfigManager& /*f_ecucfg*/,
                                                          persistency::CIPersistencyHandler& /*f_persistency*/)
{
    m_eh = &f_eh;
}

void MockUpdateRequestInterface::destroyExternalInterfaces()
{
    m_eh = nullptr;
}

bool MockUpdateRequestInterface::StartUpdate(bool success, std::chrono::milliseconds f_timeout)
{
    m_expectedResponse = success ? EV_OSM_START_UPDATE_OK : EV_OSM_START_UPDATE_REQ_NOK;
    m_responseReceived = false;

    // Send trigger event
    m_eh->acceptEvent(EV_EH_START_UPDATE);

    // Wait for response
    std::unique_lock<std::mutex> lock(m_mutex);
    return m_condition.wait_for(lock, f_timeout, [this]() { return m_responseReceived; });
}

bool MockUpdateRequestInterface::PrepareUpdate(const std::vector<std::string>& f_functionGroups,
                                               std::chrono::milliseconds       f_timeout)
{
    for (auto rejectUpdateFG : m_rejectUpdateFGList)
    {
        if (std::find(f_functionGroups.begin(), f_functionGroups.end(), rejectUpdateFG) != f_functionGroups.end())
        {
            return false;
        }
    }
    m_expectedResponse = EV_EH_PREPARE_UPDATE_SUCCESS;
    m_responseReceived = false;

    // Send trigger event
    m_eh->acceptEvent(EV_EH_PREPARE_UPDATE, JoinStrings(f_functionGroups, FUNCTION_GROUP_LIST_DELIMITER));

    // Wait for response
    std::unique_lock<std::mutex> lock(m_mutex);
    return m_condition.wait_for(lock, f_timeout, [this]() { return m_responseReceived; });
}

bool MockUpdateRequestInterface::VerifyUpdate(const std::vector<std::string>& f_functionGroups,
                                              std::chrono::milliseconds       f_timeout)
{
    for (auto rejectUpdateFG : m_rejectUpdateFGList)
    {
        if (std::find(f_functionGroups.begin(), f_functionGroups.end(), rejectUpdateFG) != f_functionGroups.end())
        {
            return false;
        }
    }
    m_expectedResponse = EV_EH_VERIFY_UPDATE_SUCCESS;
    m_responseReceived = false;

    // Send trigger event
    m_eh->acceptEvent(EV_EH_VERIFY_UPDATE, JoinStrings(f_functionGroups, FUNCTION_GROUP_LIST_DELIMITER));

    // Wait for response
    std::unique_lock<std::mutex> lock(m_mutex);
    return m_condition.wait_for(lock, f_timeout, [this]() { return m_responseReceived; });
}

bool MockUpdateRequestInterface::PrepareRollback(const std::vector<std::string>& f_functionGroups,
                                                 std::chrono::milliseconds       f_timeout)
{
    for (auto rejectUpdateFG : m_rejectUpdateFGList)
    {
        if (std::find(f_functionGroups.begin(), f_functionGroups.end(), rejectUpdateFG) != f_functionGroups.end())
        {
            return false;
        }
    }
    m_expectedResponse = EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS;
    m_responseReceived = false;

    // Send trigger event
    m_eh->acceptEvent(EV_EH_PREPARE_ROLLBACK, JoinStrings(f_functionGroups, FUNCTION_GROUP_LIST_DELIMITER));

    // Wait for response
    std::unique_lock<std::mutex> lock(m_mutex);
    return m_condition.wait_for(lock, f_timeout, [this]() { return m_responseReceived; });
}

bool MockUpdateRequestInterface::StopUpdate(const std::vector<std::string>& f_functionGroups,
                                            std::chrono::milliseconds       f_timeout)
{
    m_expectedResponse = EV_EH_STOP_UPDATE_SUCCESS;
    m_responseReceived = false;

    // Send trigger event
    m_eh->acceptEvent(EV_EH_STOP_UPDATE, JoinStrings(f_functionGroups, FUNCTION_GROUP_LIST_DELIMITER));

    // Wait for response
    std::unique_lock<std::mutex> lock(m_mutex);
    return m_condition.wait_for(lock, f_timeout, [this]() { return m_responseReceived; });
}

void MockUpdateRequestInterface::registerAtEH(std::shared_ptr<eh::CIEventHandler> f_eh,
                                              const std::string&                  f_name,
                                              bool                                f_isSupervised)
{
    f_eh->intRegisterAtEventHandler(*this, f_name, f_isSupervised);
}

bool MockUpdateRequestInterface::waitForEvent(uint64_t f_event, std::chrono::milliseconds f_timeout)
{
    bool ret{false};

    {
        std::unique_lock<std::mutex> lock(m_receivedEventsMutex);
        if (std::find(m_receivedEvents.begin(), m_receivedEvents.end(), f_event) != m_receivedEvents.end())
        {
            ret = true;
        }
        m_receivedEvents.clear();
    }

    if (!ret)
    {
        m_expectedResponse = f_event;
        m_responseReceived = false;

        std::unique_lock<std::mutex> lock(m_mutex);
        ret = m_condition.wait_for(lock, f_timeout, [this]() { return m_responseReceived; });
    }

    return ret;
}

bool MockUpdateRequestInterface::updateStep(uint64_t                        f_event,
                                            const std::vector<std::string>& f_fgs,
                                            uint64_t                        f_response,
                                            const std::string&              f_responseData,
                                            std::chrono::milliseconds       f_timeout)
{
    m_expectedResponse     = f_response;
    m_expectedResponseData = f_responseData;
    m_responseReceived     = false;

    // Send trigger event
    m_eh->acceptEvent(f_event, JoinStrings(f_fgs, FUNCTION_GROUP_LIST_DELIMITER));

    // Wait for response
    std::unique_lock<std::mutex> lock(m_mutex);
    return m_condition.wait_for(lock, f_timeout, [this]() { return m_responseReceived; });
}

void MockUpdateRequestInterface::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    LOG_DEBUG() << m_eh->getEventInfo(f_event);

    std::unique_lock<std::mutex> lock(m_receivedEventsMutex);
    m_receivedEvents.push_back(f_event);

    if (f_event == m_expectedResponse && f_data == m_expectedResponseData)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_responseReceived = true;
        m_condition.notify_all();
    }
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
