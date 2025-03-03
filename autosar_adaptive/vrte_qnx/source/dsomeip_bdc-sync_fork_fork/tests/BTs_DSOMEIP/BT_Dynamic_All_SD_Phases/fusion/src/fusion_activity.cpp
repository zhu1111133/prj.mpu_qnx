//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
//  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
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

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

const int loopInterval = 4000; // loop interval

static std::unique_ptr<sock_utils::ClientSock> control_channel;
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

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31338);

    auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
               ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
        },
        radarInstanceId);

    control_channel->send_message(TestCommand::START);      // start the tests

    control_channel->send_message(TestCommand::START_FIND); // start the find service, send the confirmation
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // Unsubscribe
    if (nullptr != m_proxy)
    {
        m_proxy->UpdateRate.Unsubscribe();
        m_proxy->FrontObjectDistance.Unsubscribe();
        m_proxy->brakeEvent.Unsubscribe();
        m_proxy->parkingBrakeEvent.Unsubscribe();
    }

    sleep_for(std::chrono::milliseconds(32));

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);

    control_channel->send_message(TestCommand::EXIT); // confirm the exit status of the application
}

void FusionActivity::asyncMethodCall()
{
    // Calling "Adjust" method asynchronously (get() should not be used unless results are ready).
    // Set random target position from -500 to 500.
    aubist::com_app::types::Position target_position;
    target_position.x = 0x10203040; // m_ud_min_500_500(m_rand_eng);
    target_position.y = 0x11213141; // m_ud_min_500_500(m_rand_eng);
    target_position.z = 0x12223242; // m_ud_min_500_500(m_rand_eng);

    // Increment the counter.
    m_async_count++;

    // Get future.
    auto adjust_future = m_proxy->Adjust(target_position);

    m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                      << std::string("Radar is adjusting position, you will be notified when done ...");

    adjust_future.then([=](ara::core::Future<aubist::com_app::OutputAdjust> l_result) {
        auto adjust_output = l_result.get();
        if (adjust_output.success && adjust_output.effective_position.x == target_position.x
            && adjust_output.effective_position.y == target_position.y
            && adjust_output.effective_position.z == target_position.z)
        {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                              << std::string("!poll_mode. Adjusting position was successful, effective position is (")
                              << std::string("x, y, z (") << adjust_output.effective_position.x << std::string(",")
                              << adjust_output.effective_position.y << std::string(",")
                              << adjust_output.effective_position.z << std::string(") )");
            control_channel->send_message(TestCommand::ADJUST_OK); // data is ok, send confirmation
        }
        else
        {
            m_pLogger->LogWarn()
                << std::string(m_logPrefix.c_str()) << METHODS_HEADER
                << std::string(
                       "!poll_mode. Adjusting position was not successful, deviation from the target position is (")
                << adjust_output.effective_position.x - target_position.x << std::string(",")
                << adjust_output.effective_position.y - target_position.y << std::string(",")
                << adjust_output.effective_position.z - target_position.z << std::string(")");
            control_channel->send_message(TestCommand::EXIT); // data is NOT OK, send exit
        }
        m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                          << std::string("Notification! Adjusting position has finished");
    });
}

void FusionActivity::updateRateSubscription()
{
    if (m_proxy->UpdateRate.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed)
    {
        // m_proxy got initialized via callback.
        ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};

        // Register event receive callback
        // m_proxy->UpdateRate.SetReceiveHandler([this]() {
        //    FusionActivity::updateRateReceived();
        //});

        m_proxy->UpdateRate.Subscribe(1);
    }
}

void FusionActivity::frontObjectDistanceSubscription()
{
    if (m_proxy->FrontObjectDistance.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed)
    {
        // m_proxy got initialized via callback.
        ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};

        // Register event receive callback
        // m_proxy->FrontObjectDistance.SetReceiveHandler([this]() {
        //    FusionActivity::frontObjectDistanceReceived();
        //});

        // subscribe to event
        m_proxy->FrontObjectDistance.Subscribe(1);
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

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("fusion act ") << m_act_count;
    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16);
    if (rv == -1)
    {
        sleep_for(std::chrono::milliseconds(16));
        return;
    }
    else if (rv < -1)
    {
        return;
    }

    while (!m_proxy)
    {
        // everything will break if you completely remove this sleep, this must exist because m_proxy does not get
        // set in this thread however, this does NOT mean that the test is dependent on timing, this simply gives
        // cpu time to other threads
        sleep_for(std::chrono::milliseconds(10)); // yield cpu time to other threads that can set m_proxy
    }

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::SEND_SUBSCRIBE:
    {
        control_channel->send_message(TestCommand::SEND_SUBSCRIBE);
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "Act command is: SEND SUBSCRIBE";
        m_proxy->brakeEvent.Subscribe(3);
        m_proxy->parkingBrakeEvent.Subscribe(1);
        m_proxy->UpdateRate.Subscribe(1);
        m_proxy->ObjectDetectionLimit.Subscribe(1);        
        break;
    }
    case TestCommand::SEND_ADJUST:
    {
        control_channel->send_message(TestCommand::SEND_ADJUST);
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "Act command is: SEND ADJUST";
        this->asyncMethodCall();
        break;
    }
    case TestCommand::EXIT:
    {
        quit = true;
        return;
    }
    default:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Unknown state received from peer");
        break;
    }
    }
    m_act_count++;

    (m_pLogger->LogError()).Flush();
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
} // namespace fusion
