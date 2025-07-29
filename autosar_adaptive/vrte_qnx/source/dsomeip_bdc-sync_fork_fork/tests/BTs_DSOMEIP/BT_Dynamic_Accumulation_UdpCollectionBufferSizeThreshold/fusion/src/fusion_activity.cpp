//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#include "fusion_activity.h"

#include <cassert>
#include <cstdlib>
#include <exception>
#include <future>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdint.h>
#include <thread>
using std::this_thread::sleep_for;
#include <ara/log/sync.h>
#include <atomic>
#include <chrono>

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

enum class SequenceStep : uint8_t
{
    INIT,
    SUBSCRIBE_ACK_WAIT,
    REQUSET_METHOD,
    MSG_RECEIVE_WAIT,
    END
};
std::atomic<SequenceStep> seq_step(SequenceStep::INIT);

namespace fusion
{
FusionActivity::FusionActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix), m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

void FusionActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    // Enable only StartFindService
    ara::com::InstanceIdentifier radarInstanceId("SOMEIP:19");

    auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
               ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
        },
        radarInstanceId);

    if (!serviceHandlesResult.HasValue())
    {
        m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                              << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error();
    }
    else
    {
        m_handle = serviceHandlesResult.Value();
    }
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
}

void FusionActivity::asyncMethodCall()
{
    // Calling "Adjust" method asynchronously (get() should not be used unless results are ready).
    // Set random target position from -500 to 500.
    static aubist::com_app::types::Position last_effective_position = {0x10203040, 0x11213141, 0x12223242, {}};

    // Increment the counter.
    m_async_count++;

    if (m_async_count == 2)
    {
        for (auto j = 0; j < 70; j++)
        {
            last_effective_position.objectVectorMethod.push_back((uint8_t)(0x10));
        }
    }

    // Get future.
    auto adjust_future = m_proxy->Adjust(last_effective_position);

    m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                         << std::string("Radar is adjusting position, you will be notified when done ...");

    adjust_future.then([=](ara::core::Future<aubist::com_app::OutputAdjust> l_result) {
        auto adjust_output = l_result.get();
        if (adjust_output.success)
        {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                                 << std::string(
                                        "!poll_mode. Adjusting position was successful, effective position is (")
                                 << std::string("x, y, z (") << adjust_output.effective_position.x << std::string(",")
                                 << adjust_output.effective_position.y << std::string(",")
                                 << adjust_output.effective_position.z << std::string(") )");
            if (last_effective_position.x == adjust_output.effective_position.x
                && last_effective_position.y == adjust_output.effective_position.y
                && last_effective_position.z == adjust_output.effective_position.z)
            {
                m_msg_receive_count++; // Adjust Response
            }
            else
            {
                m_pLogger->LogWarn() << std::string(m_logPrefix.c_str()) << METHODS_HEADER
                                     << std::string("!poll_mode. Received data was not as expected, data is (")
                                     << std::string("x, y, z (") << adjust_output.effective_position.x
                                     << std::string(",") << adjust_output.effective_position.y << std::string(",")
                                     << adjust_output.effective_position.z << std::string(") )");
            }
        }
        else
        {
            m_pLogger->LogWarn()
                << std::string(m_logPrefix.c_str()) << METHODS_HEADER
                << std::string(
                       "!poll_mode. Adjusting position was not successful, deviation from the target position is (")
                << adjust_output.effective_position.x - last_effective_position.x << std::string(",")
                << adjust_output.effective_position.y - last_effective_position.y << std::string(",")
                << adjust_output.effective_position.z - last_effective_position.z << std::string(")");
        }
        m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                             << std::string("Notification! Adjusting position has finished");
    });
}

void FusionActivity::methodFireAndForget()
{
    // This function notifies the server whether or not the client successfully received the multiple accumulated messages.

    ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};
    aubist::com_app::types::Position target_position;

    m_wait_count++;
    // Expect to receive 6 messages (Adjust, brakeEvent, UpdateRate Notification, RearObjectDistance Get, UpdateRate
    // Get, Adjust)
    if (m_msg_receive_count == 6)
    {
        target_position.x = 0x10203040; // m_ud_min_500_500(m_rand_eng);
        target_position.y = 0x11213141; // m_ud_min_500_500(m_rand_eng);
        target_position.z = 0x12223242; // m_ud_min_500_500(m_rand_eng);

        m_proxy->FireAndForget(target_position);
        seq_step = SequenceStep::END;

        m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER << std::string("FireAndForget");
    }
    else
    {
        if (m_wait_count > 3)
        {
            target_position.x = 0x00000000; // error data
            target_position.y = 0x00000000;
            target_position.z = 0x00000000;

            m_proxy->FireAndForget(target_position);
            seq_step = SequenceStep::END;

            m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER << std::string("FireAndForget");
        }
    }
}

void FusionActivity::updateRateSubscription()
{
    if (m_proxy->UpdateRate.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed)
    {
        // m_proxy got initialized via callback.
        ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};

        // Register event receive callback
        m_proxy->UpdateRate.SetReceiveHandler([this]() { FusionActivity::updateRateReceived(); });

        m_proxy->UpdateRate.Subscribe(1);
    }
}

void FusionActivity::fieldGetter()
{
    ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};
    // Use Getter to get the Field value.
    auto resultUpdateRate = m_proxy->UpdateRate.Get();
    try
    {
        auto futureStatus = resultUpdateRate.wait_for(std::chrono::milliseconds(10000));
        if (futureStatus == ara::core::future_status::kReady)
        {
            logMsgUpdate << m_logPrefix.c_str() << FIELDS_HEADER << std::string(" getter Current Update Rate is ")
                         << resultUpdateRate.get();
        }
        else
        {
            m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("getter resultUpdateRate is not ready");
        }
    }
    catch (...)
    {
        m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("getter resultUpdateRate output is error");
    }

    ara::log::LogStream logMsgDistance{m_pLogger->LogVerbose()};
    // Use Getter to get the Field value.
    auto resultRearObjectDistance = m_proxy->RearObjectDistance.Get();
    try
    {
        auto futureStatus = resultRearObjectDistance.wait_for(std::chrono::milliseconds(10000));
        if (futureStatus == ara::core::future_status::kReady)
        {
            logMsgDistance << m_logPrefix.c_str() << FIELDS_HEADER
                           << std::string(" getter Current Rear Object Distance is ") << resultRearObjectDistance.get();
        }
        else
        {
            m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("getter resultRearObjectDistance is not ready");
        }
    }
    catch (...)
    {
        m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("getter resultRearObjectDistance output is error");
    }
}

void FusionActivity::asyncFieldGetterCall()
{
    // Calling field getter asynchronously.
    ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};

    // Get future.
    auto rearobject_distance_future = m_proxy->RearObjectDistance.Get();

    m_pLogger->LogInfo() << m_logPrefix.c_str() << FIELDS_HEADER
                         << std::string("get Rear Object Distance, you will be notified when done ...");

    rearobject_distance_future.then([=](ara::core::Future<uint16_t> l_result) {
        auto rearobject_distance_output = l_result.get();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << FIELDS_HEADER
                             << std::string("getter Current Rear Object Distance is ") << rearobject_distance_output;

        if (rearobject_distance_output == 0x1100)
        {
            m_msg_receive_count++; // RearObjectDistance Get Response
        }
        else
        {
            m_pLogger->LogWarn() << m_logPrefix.c_str() << FIELDS_HEADER
                                 << std::string("Received data was not as expected. data :")
                                 << rearobject_distance_output;
        }
    });

    // Get future.
    auto update_rate_future = m_proxy->UpdateRate.Get();

    m_pLogger->LogInfo() << m_logPrefix.c_str() << FIELDS_HEADER
                         << std::string("get updateRate, you will be notified when done ...");

    update_rate_future.then([=](ara::core::Future<uint32_t> l_result) {
        auto update_rate_output = l_result.get();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << FIELDS_HEADER << std::string("getter Current Update Rate is ")
                             << update_rate_output;

        if (update_rate_output == 0x33221100)
        {
            m_msg_receive_count++; // UpdateRate Get Response
        }
        else
        {
            m_pLogger->LogWarn() << m_logPrefix.c_str() << FIELDS_HEADER
                                 << std::string("Received data was not as expected. data :") << update_rate_output;
        }
    });
}

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("fusion");
    m_pLogger->LogError() << std::string("in act");
    if (nullptr != m_proxy)
    {
        m_pLogger->LogError() << std::string("m_proxy not null in act");

        switch (seq_step)
        {
        case SequenceStep::INIT:
            // Register event receive callback
            m_proxy->brakeEvent.SetReceiveHandler([this]() { FusionActivity::brakeEventReceived(); });

            // subscribe to event
            m_proxy->brakeEvent.Subscribe(3);

            this->updateRateSubscription();
            seq_step = SequenceStep::SUBSCRIBE_ACK_WAIT;
            break;

        case SequenceStep::SUBSCRIBE_ACK_WAIT:
            if ((m_proxy->brakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed)
                && (m_proxy->UpdateRate.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed))
            {
                seq_step = SequenceStep::REQUSET_METHOD;
            }
            break;

        case SequenceStep::REQUSET_METHOD:
            /************************************/
            // Asynchronous Methods Call.
            /************************************/
            this->asyncMethodCall();
            sleep(1);

            /************************************/
            // Field Getter.
            /************************************/
            this->asyncFieldGetterCall();
            sleep(1);

            /************************************/
            // Asynchronous Methods Call.
            /************************************/
            this->asyncMethodCall();
            seq_step = SequenceStep::MSG_RECEIVE_WAIT;
            break;

        case SequenceStep::MSG_RECEIVE_WAIT:
            this->methodFireAndForget();
            break;

        default:
            break;
        }
    }
    m_pLogger->LogError() << std::string("out of act");

    m_act_count++;

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogWarn()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
} // namespace fusion
