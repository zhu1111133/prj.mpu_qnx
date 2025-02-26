
//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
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
#include <thread>
using std::this_thread::sleep_for;
#include <ara/log/sync.h>
#include <chrono>
#include <mutex>
// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"

bool proxyDone;

namespace fusion
{
const int ADJUST2_MSG_SIZE = 256;

FusionActivity::FusionActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("object address") << this);
}

void FusionActivity::init()
{
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("enter init()"));
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31339);
    control_channel->send_message(TestCommand::START_TEST);
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "sent start signal");
}

void FusionActivity::serviceAvailabilityCallback(
    ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
    ara::com::FindServiceHandle)
{
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("enter serviceAvailabilityCallback()"));
    std::for_each(handles.begin(),
                  handles.end(),
                  [this](aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType instance) -> void {
                      LOG_AND_FLUSH(m_pLogger->LogInfo(),
                                    << m_logPrefix.c_str() << std::string("Instance ")
                                    << instance.GetInstanceId().ToString() << std::string(" is available"));
                  });
    if (!handles.empty())
    {
        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("Handles array is NOT empty"));
        std::unique_lock<std::mutex> lock(m_proxy_control.m_proxy_mutex);
        if (m_proxy_control.usable.load(std::memory_order_seq_cst) == false)
        {
            auto it = std::find_if(handles.begin(),
                                   handles.end(),
                                   [](const aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType& obj) -> bool {
                                       return 19 == static_cast<std::uint32_t>(obj.GetInstanceId().getInstanceId());
                                   });
            if (it != handles.end())
            {
                if (nullptr != m_proxy_control.m_proxy)
                {
                    LOG_AND_FLUSH(m_pLogger->LogInfo(),
                                  << m_logPrefix.c_str()
                                  << std::string("Already created proxy from handle with instance: ")
                                  << it->GetInstanceId().ToString());
                }
                else
                {
                    m_proxy_control.m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(*it);
                    LOG_AND_FLUSH(m_pLogger->LogInfo(),
                                  << m_logPrefix.c_str() << std::string("Created proxy from handle with instance: ")
                                  << it->GetInstanceId().ToString());
                }
                m_proxy_control.usable.store(true, std::memory_order_seq_cst);
                LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("send RECEIVED_OFFER"));
                this->control_channel->send_message(TestCommand::RECEIVED_OFFER);
            }
        }
        lock.unlock();
        m_proxy_control.m_proxy_cv.notify_one(); // proxy done, notify the act thread
    }
    else
    {
        // proxy is still made but handles array is empty, reset the flag
        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("Handles array is empty"));
        m_proxy_control.usable.store(false, std::memory_order_seq_cst); // reset the flag
    }
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("end serviceAvailabilityCallback()"));
}

void FusionActivity::deinit()
{
    LOG_AND_FLUSH(
        m_pLogger->LogInfo(), << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()"));

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    sleep_for(
        std::chrono::milliseconds(32)); // give the unsubscribes some time to reach fusion
                                        // if you don't the test will pass but the traffic will have port unreachable
    control_channel->send_message(TestCommand::EXIT);
}

void FusionActivity::act()
{
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("fusion act waiting for command "));
    char msg;
    control_channel->get_message(&msg, sizeof msg);

    proxyDone = this->m_proxy_control.usable.load(std::memory_order_seq_cst);

    if (!proxyDone)
    {
        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("The proxy is not enabled."));
    }
    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::SEND_FIND_SERVICE:
    {
        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "SEND_FIND_SERVICE");
        control_channel->send_message(TestCommand::SEND_FIND_SERVICE);
        // Enable only StartFindService
        ara::com::InstanceIdentifier radarInstanceId("SOMEIP:19");

        auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
            [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
                   ara::com::FindServiceHandle handle) {
                FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
            },
            radarInstanceId);
        std::unique_lock<std::mutex> lock(m_proxy_control.m_proxy_mutex);
        if (m_proxy_control.usable.load(std::memory_order_seq_cst) == false)
        {
            LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "Calling m_proxy_control.m_proxy_cv.wait()");
            m_proxy_control.m_proxy_cv.wait(lock, [this] {
                return this->m_proxy_control.usable.load(std::memory_order_seq_cst);
            });
            LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "Called m_proxy_control.m_proxy_cv.wait()");
        }
        else
        {
            LOG_AND_FLUSH(m_pLogger->LogError(),
                          << ara::core::StringView(m_logPrefix.c_str())
                          << ara::core::StringView("Proxy error : proxy already done "));
            control_channel->send_message(TestCommand::PROXY_ALREADY_DONE);
        }
        if (!serviceHandlesResult.HasValue())
        {
            LOG_AND_FLUSH(m_pLogger->LogError(),
                          << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("Find proxy error ")
                          << serviceHandlesResult.Error());
        }
        else
        {
            LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "serviceHandlesResult.HasValue() is True");
            m_handle = serviceHandlesResult.Value();
        }
        break;
    }
    case TestCommand::SEND_METHOD_ADJUST_2:
    {
        control_channel->send_message(TestCommand::SEND_METHOD_ADJUST_2);
        LOG_AND_FLUSH(m_pLogger->LogInfo(),
                      << m_logPrefix.c_str() << std::string("SEND_METHOD_ADJUST_2 was sent on Control_channel"));
        asyncAdjust2MethodCallSub(m_proxy_control.m_proxy->Adjust2, ADJUST2_MSG_SIZE);
        break;
    }
    case TestCommand::SEND_METHOD_ADJUST_2_WITH_DELAY:
    {
        control_channel->send_message(TestCommand::SEND_METHOD_ADJUST_2_WITH_DELAY);
        LOG_AND_FLUSH(m_pLogger->LogInfo(),
                      << m_logPrefix.c_str()
                      << std::string("SEND_METHOD_ADJUST_2_WITH_DELAY was sent on Control_channel"));

        // wait for 5 seconds
        std::this_thread::sleep_for(std::chrono::seconds(5));

        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("Calling Adjust2 method"));

        // Calling "Adjust2" method asynchronously
        asyncAdjust2MethodCallSub(m_proxy_control.m_proxy->Adjust2, ADJUST2_MSG_SIZE);
        break;
    }
    case TestCommand::SEND_METHOD_ADJUST_2_WITH_DELAY_TTL:
    {
        control_channel->send_message(TestCommand::SEND_METHOD_ADJUST_2_WITH_DELAY_TTL);
        LOG_AND_FLUSH(m_pLogger->LogInfo(),
                      << m_logPrefix.c_str()
                      << std::string("SEND_METHOD_ADJUST_2_WITH_DELAY_TTL was sent on Control_channel"));

        // wait for 10 seconds
        std::this_thread::sleep_for(std::chrono::seconds(10));

        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("Calling Adjust2 method"));

        // Calling "Adjust2" method asynchronously
        asyncAdjust2MethodCallSub(m_proxy_control.m_proxy->Adjust2, ADJUST2_MSG_SIZE);
        break;
    }
    case TestCommand::EXIT:
    {
        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "EXIT");
        quit = true;
        return;
    }
    default:
    {
        LOG_AND_FLUSH(m_pLogger->LogError(), << "Invalid test command");
        break;
    }
    }
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("end act()"));
}
} // namespace fusion
