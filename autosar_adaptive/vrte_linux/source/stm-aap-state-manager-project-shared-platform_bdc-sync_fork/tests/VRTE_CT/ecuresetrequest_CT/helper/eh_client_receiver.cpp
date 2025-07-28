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
/// @file      tests/VRTE_CT/ecuresetrequest_CT/helper/eh_client_receiver.cpp
/// @brief     Implementation of EH client for ecuresetrequest CTs
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#include "eh_client_receiver.hpp"

EHEcuResetHelper::EHEcuResetHelper(CIEventHandler& f_eh)
    : m_eh(f_eh)
    , m_events(std::bind(&EHEcuResetHelper::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "IF_EcuResetRequestImplHelper")
    , m_requested_event(0)
    , m_ehRegistration(false)
    , m_sendInvalidEvent(false)
    , m_event_data("")
{
}

void EHEcuResetHelper::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

void EHEcuResetHelper::notifyCondition(bool f_data)
{
    m_isDone = f_data;
}

void EHEcuResetHelper::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_EH_ECURR_ACCEPTED:
    case EV_EH_ECURR_REJECTED:
    case EV_OSM_ECUERS_ACCEPTED:
    case EV_OSM_ECUERS_REJECTED:
    {
        m_requested_event = f_event;
        m_event_data      = f_data;
        if (f_data == "1")
        {
            notifyCondition(true);
        }
        else if (f_data == "0")
        {
            notifyCondition(false);
        }
        break;
    }
    default:
        break;  // no op
    }
}

bool EHEcuResetHelper::waitForCondition(std::chrono::milliseconds f_timeout, bool f_data)
{
    std::chrono::steady_clock::time_point begin, end;
    begin = std::chrono::steady_clock::now();
    while (m_isDone != f_data)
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
    return m_isDone == f_data;
}

bool EHEcuResetHelper::waitForEvent(std::chrono::milliseconds f_timeout, uint64_t f_event, std::string f_data)
{
    std::chrono::steady_clock::time_point begin, end;
    begin = std::chrono::steady_clock::now();
    while (m_requested_event != f_event && m_event_data != f_data)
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
    return (m_requested_event == f_event && m_event_data == f_data);
}

void EHEcuResetHelper::eraseEvent()
{
    m_requested_event = 0;
    m_event_data      = "";
}

void EHEcuResetHelper::registerToEh()
{
    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, "PLUGIN_ECURESET_REQUEST_CT", false))
    {
        m_ehRegistration = true;
    }
    m_events.start();
}
