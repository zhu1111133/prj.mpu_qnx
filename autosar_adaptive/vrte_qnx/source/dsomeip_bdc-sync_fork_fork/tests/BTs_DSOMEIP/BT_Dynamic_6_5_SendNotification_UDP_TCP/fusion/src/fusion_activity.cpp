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
#include "aubist/com_app/radarswcinterface_proxy.h"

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
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31338);

    control_channel->send_message(TestCommand::START_TEST);
    m_pLogger->LogInfo() << m_logPrefix.c_str() << "sent start signal";
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // Unsubscribe
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    if (proxyDone)
    {
        m_proxy_control.m_proxy->UpdateRate.Unsubscribe();
        m_proxy_control.m_proxy->FrontObjectDistance.Unsubscribe();
        m_proxy_control.m_proxy->brakeEvent.Unsubscribe();
        m_proxy_control.m_proxy->parkingBrakeEvent.Unsubscribe();
    }
    else
    {
        m_pLogger->LogError() << m_logPrefix.c_str()
                              << std::string("Attempt to call Unsubscribe BEFORE creating the proxy!");
    }
    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(TestCommand::EXIT);
}

void FusionActivity::updateRateSubscription()
{
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    if (m_proxy_control.m_proxy->UpdateRate.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed
        && proxyDone == true)
    {
        m_proxy_control.m_proxy->UpdateRate.Subscribe(1);
    }
    else
    {
        m_pLogger->LogError() << m_logPrefix.c_str()
                              << std::string(
                                     "Attempt to call UpdateRate.GetSubscriptionState() BEFORE creating the proxy!");
        quit = true;
    }
}

void FusionActivity::frontObjectDistanceSubscription()
{
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    if (m_proxy_control.m_proxy->FrontObjectDistance.GetSubscriptionState()
            == ara::com::SubscriptionState::kNotSubscribed
        && proxyDone == true)
    {
        // subscribe to event
        m_proxy_control.m_proxy->FrontObjectDistance.Subscribe(1);
    }
    else
    {
        m_pLogger->LogError()
            << m_logPrefix.c_str()
            << std::string("Attempt to call FrontObjectDistance.GetSubscriptionState() BEFORE creating the proxy!");
        quit = true;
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
        if (m_proxy_control.usable.load(std::memory_order_seq_cst) == false)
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
        m_proxy_control.m_proxy_cv.notify_one(); // proxy done, notify the act thread
    }
    else
    {
        // proxy is still made but handles array is empty, reset the flag
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Handles array is empty");
        m_proxy_control.usable.store(false, std::memory_order_seq_cst); // reset the flag
    }
}

void FusionActivity::BrakeEventReceived()
{
    ara::log::LogStream logMsg{m_pLogger->LogVerbose()};
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};

    if (proxyDone)
    {
        ara::core::Result<std::size_t> freeSample = m_proxy_control.m_proxy->brakeEvent.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: BrakeEvent: FreeSample: ")
                             << freeSample.Value();

        m_proxy_control.m_proxy->brakeEvent.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> f) {
                if (f.Get() != nullptr)
                {
                    if (!f->active)
                    {
                        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("NOT active");
                    }
                    else
                    {
                        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("active");
                    }
                    aubist::com_app::types::ByteArray l_dataVector = f->objectVector;
                    if (!l_dataVector.empty())
                    {
                        logMsg << m_logPrefix.c_str() << std::string("data: ");

                        for (auto b : l_dataVector)
                        {
                            logMsg << +b << std::string(" ");
                        }
                        this->control_channel->send_message(reinterpret_cast<const uint8_t*>(&l_dataVector[0]),
                                                            l_dataVector.size());
                        logMsg.Flush();
                    }
                }
            },
            3);
    }
    else
    {
        m_pLogger->LogError() << m_logPrefix.c_str()
                              << std::string("Attempt to call BrakeEventReceived BEFORE creating the proxy!");
        quit = true;
    }
}

void FusionActivity::parkingBrakeEventReceived()
{
    ara::log::LogStream logMsg{m_pLogger->LogVerbose()};
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};

    if (proxyDone)
    {
        ara::core::Result<std::size_t> freeSample = m_proxy_control.m_proxy->parkingBrakeEvent.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: ParkingBrake: FreeSample: ")
                             << freeSample.Value();

        m_proxy_control.m_proxy->parkingBrakeEvent.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> f) {
                if (f.Get() != nullptr)
                {
                    if (!f->active)
                    {
                        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("NOT active");
                    }
                    else
                    {
                        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("active");
                    }

                    auto l_dataVector = f->objectVector;
                    if (!l_dataVector.empty())
                    {
                        logMsg << m_logPrefix.c_str() << std::string("data: ") << +l_dataVector[0] << std::string(", ");
                        this->control_channel->send_message(reinterpret_cast<const uint8_t*>(&l_dataVector[0]),
                                                            l_dataVector.size());
                        logMsg.Flush();
                    }
                }
            },
            1);

        freeSample = m_proxy_control.m_proxy->parkingBrakeEvent.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Remaining: ") << freeSample.Value();
    }
    else
    {
        m_pLogger->LogError() << m_logPrefix.c_str()
                              << std::string("Attempt to call parkingBrakeEventReceived BEFORE creating the proxy!");
        quit = true;
    }
}

void FusionActivity::updateRateReceived()
{
    ara::log::LogStream logMsg{m_pLogger->LogVerbose()};
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    if (proxyDone)
    {
        ara::core::Result<std::size_t> freeSample = m_proxy_control.m_proxy->UpdateRate.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: UpdateRate: FreeSample: ")
                             << freeSample.Value();

        m_proxy_control.m_proxy->UpdateRate.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<uint32_t const> f) {
                if (f.Get() != nullptr)
                {
                    logMsg << m_logPrefix.c_str() << std::string(FIELDS_HEADER) << std::string("Callback: Sample: ")
                           << static_cast<std::uint32_t>(*f);
                    control_channel->send_message(static_cast<uint32_t>(*f));
                }
                else
                {
                    logMsg << m_logPrefix.c_str() << std::string("Callback: No Sample");
                }
                logMsg.Flush();
            },
            1);

        freeSample = m_proxy_control.m_proxy->UpdateRate.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Remaining: ") << freeSample.Value();
    }
    else
    {
        m_pLogger->LogError() << m_logPrefix.c_str()
                              << std::string("Attempt to call updateRateReceived BEFORE creating the proxy!");
        quit = true;
    }
}

void FusionActivity::frontObjectDistanceReceived()
{
    ara::log::LogStream logMsg{m_pLogger->LogVerbose()};
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    if (proxyDone)
    {
        ara::core::Result<std::size_t> freeSample = m_proxy_control.m_proxy->FrontObjectDistance.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: FrontObjectDistance: FreeSample: ")
                             << freeSample.Value();

        m_proxy_control.m_proxy->FrontObjectDistance.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<uint16_t const> f) {
                if (f.Get() != nullptr)
                {
                    logMsg << m_logPrefix.c_str() << std::string(FIELDS_HEADER) << std::string("Callback: Sample: ")
                           << static_cast<std::uint16_t>(*f);
                    control_channel->send_message(static_cast<uint16_t>(*f));
                }
                else
                {
                    logMsg << m_logPrefix.c_str() << std::string("Callback: No Sample");
                }
                logMsg.Flush();
            },
            1);

        freeSample = m_proxy_control.m_proxy->FrontObjectDistance.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Remaining: ") << freeSample.Value();
    }
    else
    {
        m_pLogger->LogError() << m_logPrefix.c_str()
                              << std::string("Attempt to call frontObjectDistanceReceived BEFORE creating the proxy!");
        quit = true;
    }
}

void FusionActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogError()).Flush();
    ara::log::Sync();
}

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << "act waiting for control channel";
    char msg;
    control_channel->get_message(&msg, 1);

    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};

    if (static_cast<TestCommand>(msg) != TestCommand::SEND_FIND && !proxyDone)
    {
        // find service was not called before, then exit the test
        m_pLogger->LogError() << m_logPrefix.c_str()
                              << std::string("Attempt to call a method BEFORE creating the proxy! Exiting...");
        quit = true;
        return;
    }
    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "exit signal received";
        quit = true;
        return; // force exit act, deinit will still be executed
    }

    case TestCommand::SEND_FIND:
    {
        control_channel->send_message(TestCommand::SEND_FIND);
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
            m_proxy_control.m_proxy_cv.wait(lock, [this] {
                return this->m_proxy_control.usable.load(std::memory_order_seq_cst);
            });
        }
        else
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Proxy error : proxy already done ");
            control_channel->send_message(TestCommand::PROXY_ALREADY_DONE);
        }
        if (!serviceHandlesResult.HasValue())
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error();
        }
        else
        {
            m_handle = serviceHandlesResult.Value();
        }
        m_proxy_control.m_proxy->brakeEvent.SetReceiveHandler([this]() { FusionActivity::BrakeEventReceived(); });
        m_proxy_control.m_proxy->parkingBrakeEvent.SetReceiveHandler(
            [this]() { FusionActivity::parkingBrakeEventReceived(); });
        m_proxy_control.m_proxy->UpdateRate.SetReceiveHandler([this]() { FusionActivity::updateRateReceived(); });
        m_proxy_control.m_proxy->FrontObjectDistance.SetReceiveHandler(
            [this]() { FusionActivity::frontObjectDistanceReceived(); });
        break;
    }
    case TestCommand::SEND_SUBSCRIBE:
    {
        control_channel->send_message(TestCommand::SEND_SUBSCRIBE);

        // subscribe to event
        m_proxy_control.m_proxy->brakeEvent.Subscribe(3);
        m_proxy_control.m_proxy->parkingBrakeEvent.Subscribe(1);
        m_proxy_control.m_proxy->UpdateRate.Subscribe(1);
        m_proxy_control.m_proxy->FrontObjectDistance.Subscribe(1);

        break;
    }
    case TestCommand::SEND_UNSUBSCRIBE:
    {
        control_channel->send_message(TestCommand::SEND_UNSUBSCRIBE);
        // stopsubscribe to event
        m_proxy_control.m_proxy->brakeEvent.Unsubscribe();

        // stopsubscribe to event
        m_proxy_control.m_proxy->parkingBrakeEvent.Unsubscribe();

        m_proxy_control.m_proxy->UpdateRate.Unsubscribe();

        m_proxy_control.m_proxy->FrontObjectDistance.Unsubscribe();
        break;
    }

    default:
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << "Bad message from control channel";
        quit = true;
        break;
    }
    }

    flushLogger(); // flush the logger on used levels
}
} // namespace fusion
