//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/fsmmanagerosm_CT/helper/eh_client_receiver.cpp
/// @brief     Helper class needed for the CTs
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#include "eh_client_receiver.hpp"

EHFsmManagerOsmHelper::EHFsmManagerOsmHelper(CIEventHandler& f_eh)
    : m_eh(f_eh)
    , m_events(std::bind(&EHFsmManagerOsmHelper::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "IF_EHFsmManagerOsmHelper")
    , m_requested_event(0)
    , m_ehRegistration(false)
    , m_sendInvalidEvent(false)
    , m_event_data("")
{
}

void EHFsmManagerOsmHelper::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

void EHFsmManagerOsmHelper::notifyCondition()
{
    std::unique_lock<std::mutex> lock(m_mut);
    m_isDone = true;
    lock.unlock();
    m_condVar.notify_all();
}

void EHFsmManagerOsmHelper::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_OSM_ECUERS_ACCEPTED:
    case EV_OSM_ECUERS_REJECTED:
    {
        m_requested_event = f_event;
        m_event_data      = f_data;
        notifyCondition();
        break;
    }
    default:
        break;  // no op
    }
}

bool EHFsmManagerOsmHelper::waitForCondition(std::chrono::milliseconds f_timeout)
{
    m_isDone = false;

    std::unique_lock<std::mutex> lock(m_mut);
    return m_condVar.wait_for(lock, f_timeout, [this]() { return m_isDone; });
}

bool EHFsmManagerOsmHelper::waitForCondition(const osm::CFsmManagerOsmPlugin& f_fsm,
                                             std::chrono::milliseconds        f_timeout,
                                             std::string                      f_expectedState)
{
    std::chrono::steady_clock::time_point begin, end;
    begin = std::chrono::steady_clock::now();
    while (f_expectedState != f_fsm.getCurrentState())
    {
        end = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(end - begin) <= f_timeout)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        else
        {
            break;
        }
    }
    return f_expectedState == f_fsm.getCurrentState();
}

void EHFsmManagerOsmHelper::registerToEh()
{
    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, "PLUGIN_FSM_MANAGER_OSM_CT", false))
    {
        m_ehRegistration = true;
    }
    m_events.start();
}
