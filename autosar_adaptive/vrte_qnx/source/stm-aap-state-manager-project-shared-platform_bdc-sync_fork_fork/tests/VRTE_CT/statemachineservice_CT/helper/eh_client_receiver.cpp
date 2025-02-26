//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/statemachineservice_CT/helper/eh_client_receiver.cpp
/// @brief     Helper class needed for the CTs
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================
#include "eh_client_receiver.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

StateMachineServiceProjectHelper::StateMachineServiceProjectHelper(CIEventHandler& f_eh)
    : m_eh(f_eh)
    , m_events(
          std::bind(&StateMachineServiceProjectHelper::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
          CLogger::Context::EH,
          "IF_StateMachineServiceImplHelperClassCT")
    , m_requested_event(0)
    , m_ehRegistration(false)
    , m_sendInvalidEvent(false)
    , m_event_data("")
{
}

void StateMachineServiceProjectHelper::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

void StateMachineServiceProjectHelper::notifyCondition()
{
    m_isDone = true;
}

void StateMachineServiceProjectHelper::notifyStarted()
{
    m_isStarted = true;
}

void StateMachineServiceProjectHelper::notifyStopped()
{
    m_isStopped = true;
}

void StateMachineServiceProjectHelper::handleEvent(uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_EH_SET_SM_STATE:
    {
        m_requested_event = f_event;
        m_event_data      = f_data;
        notifyCondition();
        if (m_requestStateExpectedResponse == 0)
        {
            m_eh.acceptEvent(EV_EH_SET_SM_STATE_SUCCESS, m_event_data);
        }
        else if (m_requestStateExpectedResponse == 1)
        {
            m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE, "Agent_01;stop");
        }
        else
        {
            auto errorCodeIter = m_responseErrorCodes.find(m_requestStateExpectedResponse);
            if (errorCodeIter != m_responseErrorCodes.end())
            {
                m_eh.acceptEvent(errorCodeIter->second, m_event_data);
            }
        }

        break;
    }
    case EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS:
    {
        auto dataParts = SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER);
        if (dataParts.size() == 2)
        {
            if (dataParts[1] == STOP)
            {
                notifyStopped();
            }
            else if ((dataParts[1] == START))
            {
                notifyStarted();
            }
        }

        break;
    }
    default:
        break;  // no op
    }
}

bool StateMachineServiceProjectHelper::waitForCondition(std::chrono::milliseconds f_timeout)
{
    std::chrono::steady_clock::time_point begin, end;
    begin = std::chrono::steady_clock::now();
    while (m_isDone != true)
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
    return m_isDone == true;
}

bool StateMachineServiceProjectHelper::waitForStartStateMachine(std::chrono::milliseconds f_timeout)
{
    std::chrono::steady_clock::time_point begin, end;
    begin = std::chrono::steady_clock::now();
    while (m_isStarted != true)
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
    return m_isStarted == true;
}

bool StateMachineServiceProjectHelper::waitForStopStateMachine(std::chrono::milliseconds f_timeout)
{
    std::chrono::steady_clock::time_point begin, end;
    begin = std::chrono::steady_clock::now();
    while (m_isStopped != true)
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
    return m_isStopped == true;
}

void StateMachineServiceProjectHelper::registerToEh()
{
    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, "PLUGIN_STATE_MACHINE_SERVICE_CT", false))
    {
        m_ehRegistration = true;
    }
    m_events.start();
}

void StateMachineServiceProjectHelper::sendStartEvent(const String& f_data)
{
    m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE, f_data);
}
