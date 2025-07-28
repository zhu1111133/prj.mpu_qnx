//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "fusion_activity.h"

#include <ara/log/sync.h>
#include <cassert>
#include <chrono>
#include <cstdlib>
#include <exception>
#include <future>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdint.h>
#include <thread>
#include <utility>

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"
using namespace std::chrono_literals;

namespace fusion
{
using std::this_thread::sleep_for;
FusionActivity::FusionActivity(ara::core::String logPrefix)
    : m_logPrefix(std::move(logPrefix)),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

void FusionActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31338);
    m_pLogger->LogInfo() << m_logPrefix << "connected to control channel";

    control_channel->send_message(TestCommand::START);
    m_pLogger->LogInfo() << m_logPrefix << "exit init()";
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(TestCommand::EXIT);
}

void FusionActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
    (m_pLogger->LogWarn()).Flush();
    ara::log::Sync();
}

void FusionActivity::asyncMethodCall()
{
    // Calling "Adjust" method asynchronously (get() should not be used unless results are ready).
    // Set random target position from -500 to 500.
    static const aubist::com_app::types::Position effective_position = {0x10203040, 0x11213141, 0x12223242, {}};

    // Get future.
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    if (proxyDone)
    {
        auto adjust_future = m_proxy_control.m_proxy->Adjust(effective_position);

        m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                             << std::string("Radar is adjusting position, you will be notified when done ...");

        adjust_future.then([=](ara::core::Future<aubist::com_app::OutputAdjust> l_result) {
            auto adjust_output = l_result.get();

            if ((adjust_output.success) && (adjust_output.effective_position.x == effective_position.x)
                && (adjust_output.effective_position.y == effective_position.y)
                && (adjust_output.effective_position.z == effective_position.z))
            {
                control_channel->send_message(TestCommand::ADJUST_RECEIVED_CORRECTLY);
                m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                                     << std::string(
                                            "!poll_mode. Adjusting position was successful, effective position is (")
                                     << std::string("x, y, z (") << adjust_output.effective_position.x
                                     << std::string(",") << adjust_output.effective_position.y << std::string(",")
                                     << adjust_output.effective_position.z << std::string(") )");
            }
            else
            {
                control_channel->send_message(TestCommand::ADJUST_RECEIVED_WRONG);
                m_pLogger->LogWarn()
                    << std::string(m_logPrefix.c_str()) << METHODS_HEADER
                    << std::string(
                           "!poll_mode. Adjusting position was not successful, deviation from the target position is (")
                    << adjust_output.effective_position.x - effective_position.x << std::string(",")
                    << adjust_output.effective_position.y - effective_position.y << std::string(",")
                    << adjust_output.effective_position.z - effective_position.z << std::string(")");
            }
            m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                                 << std::string("Notification! Adjusting position has finished");
        });
    }
}

void FusionActivity::methodFireAndForget()
{
    ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};
    aubist::com_app::types::Position target_position;
    target_position.x = 0x10203040; // m_ud_min_500_500(m_rand_eng);
    target_position.y = 0x11213141; // m_ud_min_500_500(m_rand_eng);
    target_position.z = 0x12223242; // m_ud_min_500_500(m_rand_eng);

    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    if (proxyDone)
    {
        // Increment the counter.
        m_proxy_control.m_proxy->FireAndForget(target_position);
    }
    m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER << std::string("FireAndForget");
}

void FusionActivity::fieldGetter()
{
    ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    if (proxyDone)
    {
        // Use Getter to get the Field value.
        auto resultUpdateRate = m_proxy_control.m_proxy->UpdateRate.Get();
        try
        {
            auto futureStatus = resultUpdateRate.wait_for(std::chrono::milliseconds(10000));
            if (futureStatus == ara::core::future_status::kReady)
            {
                control_channel->send_message(TestCommand::UPDATE_RATE_RECEIVED_CORRECTLY);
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
        auto resultRearObjectDistance = m_proxy_control.m_proxy->RearObjectDistance.Get();
        try
        {
            auto futureStatus = resultRearObjectDistance.wait_for(std::chrono::milliseconds(10000));
            if (futureStatus == ara::core::future_status::kReady)
            {
                control_channel->send_message(TestCommand::REAR_OBJECT_RECEIVED_CORRECTLY);
                logMsgDistance << m_logPrefix.c_str() << FIELDS_HEADER
                               << std::string(" getter Current Rear Object Distance is ")
                               << resultRearObjectDistance.get();
            }
            else
            {
                m_pLogger->LogWarn() << m_logPrefix.c_str()
                                     << std::string("getter resultRearObjectDistance is not ready");
            }
        }
        catch (...)
        {
            m_pLogger->LogWarn() << m_logPrefix.c_str()
                                 << std::string("getter resultRearObjectDistance output is error");
        }
    }
}

void FusionActivity::serviceAvailabilityCallback(
    ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
    ara::com::FindServiceHandle)
{
    std::for_each(handles.begin(),
                  handles.end(),
                  [this](aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType instance) -> void {
                      m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ")
                                           << instance.GetInstanceId().ToString() << std::string(" is available");
                  });
    if (!handles.empty())
    {
        std::unique_lock<std::mutex> lock(m_proxy_control.m_proxy_mutex);
        if (nullptr == m_proxy_control.m_proxy)
        {
            auto it = std::find_if(handles.begin(),
                                   handles.end(),
                                   [](const aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType& obj) -> bool {
                                       return 19 == static_cast<std::uint32_t>(obj.GetInstanceId().getInstanceId());
                                   });
            if (it != handles.end())
            {
                m_proxy_control.m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(*it);
                m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Created proxy from handle with instance: ")
                                     << it->GetInstanceId().ToString();
                m_proxy_control.usable.store(true, std::memory_order_seq_cst);
                this->control_channel->send_message(TestCommand::RECEIVED_OFFER);
            }
        }
        lock.unlock();
        m_proxy_control.m_proxy_cv.notify_one();
    }
    else if (m_proxy_control.m_proxy != nullptr)
    {
        // proxy is still made but handles array is empty, reset the flag
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Handles array is empty");
        m_proxy_control.usable.store(false, std::memory_order_seq_cst); // reset the flag
    }
}

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("fusion");

    char msg;
    control_channel->get_message(&msg, 1);
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};

    auto cmd = static_cast<fusion::TestCommand>(msg);
    if (cmd != fusion::TestCommand::FIND_SERVICE && cmd != fusion::TestCommand::SEND_TWO_METHODS && !proxyDone)
    {
        // find service was not called before, then exit the test
        m_pLogger->LogError() << m_logPrefix.c_str()
                              << std::string("Attempt to call a method BEFORE creating the proxy! Exiting...");
        quit = true;
        control_channel->send_message(TestCommand::EXIT);
        return;
    }
    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "exit signal received";
        quit = true;
        break;
    }
    case TestCommand::FIND_SERVICE:
    {
        control_channel->send_message(TestCommand::FIND_SERVICE);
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

        break;
    }
    case TestCommand::CALL_GETTER:
    {
        control_channel->send_message(TestCommand::CALL_GETTER);
        this->fieldGetter();
        break;
    }
    case TestCommand::CALL_ADJUST:
    {
        control_channel->send_message(TestCommand::CALL_ADJUST);
        this->asyncMethodCall();
        break;
    }
    case TestCommand::CALL_FIRE_AND_FORGET:
    {
        control_channel->send_message(TestCommand::CALL_FIRE_AND_FORGET);
        this->methodFireAndForget();
        break;
    }
    case TestCommand::SEND_TWO_METHODS:
    {
        auto foundInstance{false};
        ara::com::InstanceIdentifier secondInstance{"SOMEIP:20"};
        for (auto i = 0; i < 50; ++i)
        {
            auto res = aubist::com_app::proxy::RadarSwcInterfaceProxy::FindService(secondInstance);
            if (res.HasValue())
            {
                auto handles = res.Value();
                m_pLogger->LogInfo() << "Handles size: " << handles.size();
                if (handles.size() > 0)
                {
                    for (auto& handle : handles)
                    {
                        auto instanceId = handle.GetInstanceId().getInstanceId();
                        m_pLogger->LogInfo() << "Found service: " << instanceId;
                        if (20 == instanceId)
                        {
                            m_pLogger->LogInfo() << "Found instance";
                            auto proxy1 = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(handle);
                            if (proxy1 && m_proxy_control.m_proxy)
                            {
                                foundInstance = true;
                                m_pLogger->LogInfo() << "Calling UpdateRate Get";
                                // method_response_timeout = 5s
                                static constexpr auto METHOD_RESPONSE_TIMEOUT = 3s;
                                auto proxy1_future                            = proxy1->UpdateRate.Get();
                                static constexpr auto DELAY_BETWEEN_REQUESTS  = 1s;
                                std::this_thread::sleep_for(DELAY_BETWEEN_REQUESTS);
                                auto proxy_future                   = m_proxy_control.m_proxy->UpdateRate.Get();
                                static constexpr auto SAFETY_MARGIN = 1s;
                                std::this_thread::sleep_for(METHOD_RESPONSE_TIMEOUT - DELAY_BETWEEN_REQUESTS
                                                            + SAFETY_MARGIN);
                                m_pLogger->LogInfo() << "future1 " << proxy1_future.valid() << proxy1_future.is_ready()
                                                     << "future " << proxy_future.valid() << proxy_future.is_ready();
                                if (proxy1_future.valid() && !proxy1_future.is_ready() && proxy_future.valid()
                                    && proxy_future.is_ready())
                                {
                                    // proxy1_future should be valid but not ready because we did not send a RESPONSE;
                                    // proxy_future should be valid and ready because we've sent a response from Scapy.
                                    control_channel->send_message(TestCommand::SEND_TWO_METHODS);
                                }
                                else
                                {
                                    // Wrong state for futures, fail test.
                                    control_channel->send_message(TestCommand::EXIT);
                                }
                                break;
                            }
                        }
                    }
                }
            }
            if (foundInstance)
            {
                break;
            }
            std::this_thread::sleep_for(50ms);
        }
        break;
    }
    default:
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << "Bad message from control channel";
        control_channel->send_message(TestCommand::EXIT);
        break;
    }
    }

    flushLogger();
}
} // namespace fusion
