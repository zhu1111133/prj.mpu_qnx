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
#include <chrono>

// includes for used services
#include "aubist/com_app/radarswcinterface3_proxy.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

namespace fusion
{
FusionActivity::FusionActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

void FusionActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31339);

    control_channel->send_message(fusion::TestCommand::START); // start the tests
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    aubist::com_app::proxy::RadarSwcInterface3Proxy::StopFindService(this->m_handle2);

    std::this_thread::sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(fusion::TestCommand::EXIT);
}

void FusionActivity::asyncMethodCall2()
{
    // Calling "Adjust" method asynchronously (get() should not be used unless results are ready).
    // Set random target position from -500 to 500.
    static const aubist::com_app::types::Position effective_position = {0x10203040, 0x11213141, 0x12223242, {}};

    // Increment the counter.
    m_async_count++;

    // Get future.
    auto adjust_future2 = m_proxy_control2.m_proxy->Adjust2(effective_position);

    m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                         << std::string("Radar2 is adjusting position, you will be notified when done ...");

    adjust_future2.then([=](ara::core::Future<aubist::com_app::OutputAdjust2> l_result2) {
        auto adjust_output2 = l_result2.get();
        if ((adjust_output2.success) && (adjust_output2.effective_position.x == effective_position.x)
            && (adjust_output2.effective_position.y == effective_position.y)
            && (adjust_output2.effective_position.z == effective_position.z))
        {
            control_channel->send_message(TestCommand::ADJUST_RECEIVED_CORRECTLY);
            m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                                 << std::string(
                                        "!poll_mode. Adjusting position was successful, effective position is (")
                                 << std::string("x, y, z (") << adjust_output2.effective_position.x << std::string(",")
                                 << adjust_output2.effective_position.y << std::string(",")
                                 << adjust_output2.effective_position.z << std::string(") )");
        }
        else
        {
            m_pLogger->LogWarn()
                << std::string(m_logPrefix.c_str()) << METHODS_HEADER
                << std::string(
                       "!poll_mode. Adjusting position was not successful, deviation from the target position is (")
                << adjust_output2.effective_position.x - effective_position.x << std::string(",")
                << adjust_output2.effective_position.y - effective_position.y << std::string(",")
                << adjust_output2.effective_position.z - effective_position.z << std::string(")");
        }
        m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                             << std::string("Notification! Adjusting position has finished");
    });
}

template<typename T>
void FusionActivity::fieldGetter(T proxy)
{
    ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};
    // Use Getter to get the Field value.
    auto resultUpdateRate = proxy->UpdateRate.Get();
    try
    {
        auto futureStatus = resultUpdateRate.wait_for(std::chrono::milliseconds(100));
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
}

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("fusion");

    char msg;
    control_channel->get_message(&msg, 1);
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    bool proxyDone2{this->m_proxy_control2.usable.load(std::memory_order_seq_cst)};

    auto cmd = static_cast<fusion::TestCommand>(msg);
    if ((cmd != fusion::TestCommand::SEND_FIND_19 && !proxyDone)
        && (cmd != fusion::TestCommand::SEND_FIND_18 && !proxyDone2))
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
        quit = true;
        break;
    }
    case TestCommand::SEND_FIND_19:
    {
        control_channel->send_message(TestCommand::SEND_FIND_19);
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
    case TestCommand::SEND_FIND_18:
    {
        control_channel->send_message(TestCommand::SEND_FIND_18);
        // Enable only StartFindService
        ara::com::InstanceIdentifier radarInstanceId2("SOMEIP:18");

        auto serviceHandlesResult2 = aubist::com_app::proxy::RadarSwcInterface3Proxy::StartFindService(
            [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterface3Proxy::HandleType> handles,
                   ara::com::FindServiceHandle handle) {
                FusionActivity::serviceAvailabilityCallback2(std::move(handles), handle);
            },
            radarInstanceId2);

        if (!serviceHandlesResult2.HasValue())
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Find proxy error2 ") << serviceHandlesResult2.Error();
        }
        else
        {
            m_handle2 = serviceHandlesResult2.Value();
        }

        break;
    }
    case TestCommand::SEND_UPDATE_RATE_19:
    {
        control_channel->send_message(TestCommand::SEND_UPDATE_RATE_19);
        this->fieldGetter(m_proxy_control.m_proxy);
        break;
    }
    case TestCommand::CALL_ADJUST:
    {
        control_channel->send_message(TestCommand::CALL_ADJUST);
        this->asyncMethodCall2();
        break;
    }
    default:
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << "Bad message from control channel";
        control_channel->send_message(TestCommand::EXIT);
        break;
    }
    }
}
} // namespace fusion
