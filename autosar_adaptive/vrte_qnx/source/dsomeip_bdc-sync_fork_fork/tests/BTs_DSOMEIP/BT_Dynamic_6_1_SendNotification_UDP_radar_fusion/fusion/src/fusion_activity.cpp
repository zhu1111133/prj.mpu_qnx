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

#include "ara/log/sync.h"
#include "aubist/com_app/radarswcinterface_proxy.h"

#include <chrono>
#include <cstdlib>
#include <exception>
#include <future>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdint.h>
#include <thread>

// includes for used services

namespace fusion
{
using std::this_thread::sleep_for;

FusionActivity::FusionActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

void FusionActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    ara::com::InstanceIdentifier radarInstanceId("SOMEIP:10");

    auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
                ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
        },
        radarInstanceId);
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // Unsubscribe
    if (m_proxy_control.usable.load())
    {
        m_proxy_control.m_proxy->UpdateRate.Unsubscribe();
        m_proxy_control.m_proxy->FrontObjectDistance.Unsubscribe();
        m_proxy_control.m_proxy->brakeEvent.Unsubscribe();
        m_proxy_control.m_proxy->parkingBrakeEvent.Unsubscribe();
        m_proxy_control.m_proxy->s2sEvent.Unsubscribe();

        // StopFindService
        aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    }
    sleep_for(std::chrono::milliseconds(32));
}

using namespace std::chrono_literals;

void FusionActivity::serviceAvailabilityCallback(
    ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
    ara::com::FindServiceHandle)
{
    static uint64_t input{15};
    std::cout << "Calling availability callback" << std::endl;
    std::for_each(handles.begin(),
                  handles.end(),
                  [this](aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType instance) -> void {
                      m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ")
                                           << instance.GetInstanceId().ToString() << std::string(" is available");
                  });
    if (!handles.empty())
    {
        std::cout << "Handles not empty" << std::endl;
        auto it = std::find_if(handles.begin(),
                                handles.end(),
                                [](const aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType& obj) -> bool {
                                    return 10 == static_cast<std::uint32_t>(obj.GetInstanceId().getInstanceId());
                                });
        if (it != handles.end())
        {
            std::cout << "Found handle" << std::endl;
            if (!m_proxy_control.m_proxy) {
                m_proxy_control.m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(*it);
                std::cout << "Created proxy from handle with instance: " << it->GetInstanceId().ToString() << std::endl;
            }
            auto future = m_proxy_control.m_proxy->MyMethod(input++);
            auto futureStatus = future.wait_for(3s);
            if (futureStatus == ara::core::future_status::kReady) {
                auto result = future.GetResult();
                if (result.HasValue()) {
                    std::cout << m_logPrefix.c_str() << "Proxy got result " << result.Value().output << std::endl;
                } else {
                    std::cout << m_logPrefix.c_str() << "method error" << std::endl;
                }
            } else {
                std::cout << m_logPrefix.c_str() << "method timeout" << std::endl;
            }
        }
    } else {
        std::cout << m_logPrefix.c_str() << "Service unavailable." << std::endl;
        // Customer tried proxy reset / should not normally be needed, enable it below.
        // std::cout << m_logPrefix.c_str() << "resetting proxy" << std::endl;
        // m_proxy_control.m_proxy.reset();
        // std::cout << m_logPrefix.c_str() << "reset proxy" << std::endl;
    }
}

void FusionActivity::brakeEventReceived()
{
    ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

    ara::core::Result<std::size_t> freeSample = m_proxy_control.m_proxy->brakeEvent.GetFreeSampleCount();
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: BrakeEvent: FreeSample: ")
                         << freeSample.Value();

    if (m_proxy_control.usable.load())
    {
        m_proxy_control.m_proxy->brakeEvent.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> f) {
                if (f.Get() != nullptr)
                {
                    if (!f->active)
                    {
                        m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("NOT active");
                    }
                    else
                    {
                        m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("active");
                    }
                    logMsg.Flush();
                }
            },
            3);

        freeSample = m_proxy_control.m_proxy->brakeEvent.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Remaining: ") << freeSample.Value();
    }
}

void FusionActivity::parkingBrakeEventReceived()
{
    ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

    ara::core::Result<std::size_t> freeSample = m_proxy_control.m_proxy->parkingBrakeEvent.GetFreeSampleCount();
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: ParkingBrakeEvent: FreeSample: ")
                         << freeSample.Value();

    if (m_proxy_control.usable.load())
    {
        m_proxy_control.m_proxy->parkingBrakeEvent.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> f) {
                if (f.Get() != nullptr)
                {
                    if (!f->active)
                    {
                        m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("NOT active");
                    }
                    else
                    {
                        m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("active");
                    }
                    logMsg.Flush();
                }
            },
            3);

        freeSample = m_proxy_control.m_proxy->parkingBrakeEvent.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Remaining: ") << freeSample.Value();
    }
}

void FusionActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogError()).Flush();
    (m_pLogger->LogWarn()).Flush();
    ara::log::Sync();
}

void FusionActivity::act()
{
    // Enable below if events needed for debugging.
    // static std::once_flag brakeEventReceiveHandlerFlag;
    // static std::once_flag brakeEventFirstDirectSubscribe;

    // static std::once_flag parkingBrakeEventReceiveHandlerFlag;
    // static std::once_flag parkingBrakeEventFirstDirectSubscribe;

    // m_pLogger->LogInfo() << m_logPrefix.c_str() << "act called";

    // bool proxyDone{this->m_proxy_control.usable.load()};

    // if (proxyDone) {
    //     m_pLogger->LogWarn() << "Proxy OK";
    //     m_pLogger->LogWarn() << "brakeEvent Current subscription state: " << static_cast<uint8_t>(m_proxy_control.m_proxy->brakeEvent.GetSubscriptionState());
    //     m_pLogger->LogWarn() << "parkingBrakeEvent Current subscription state: " << static_cast<uint8_t>(m_proxy_control.m_proxy->parkingBrakeEvent.GetSubscriptionState());

    //     std::call_once(brakeEventReceiveHandlerFlag, [this] () {
    //         m_proxy_control.m_proxy->brakeEvent.SetReceiveHandler([this] { this->brakeEventReceived(); });
    //     });
    //     std::call_once(brakeEventFirstDirectSubscribe, [this]() {
    //         if (m_proxy_control.m_proxy->brakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed) {
    //             m_pLogger->LogWarn() << "brakeEvent Subscribe directly";
    //             m_proxy_control.m_proxy->brakeEvent.Subscribe(3);
    //         }
    //     });
    //     if (m_proxy_control.m_proxy->brakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscriptionPending) {
    //             m_pLogger->LogWarn() << "brakeEvent Subscribe directly when pending";
    //             m_proxy_control.m_proxy->brakeEvent.Unsubscribe();
    //             m_proxy_control.m_proxy->brakeEvent.Subscribe(3);
    //     }

    //     std::call_once(parkingBrakeEventReceiveHandlerFlag, [this] () {
    //         m_proxy_control.m_proxy->parkingBrakeEvent.SetReceiveHandler([this] { this->parkingBrakeEventReceived(); });
    //     });
    //     std::call_once(parkingBrakeEventFirstDirectSubscribe, [this]() {
    //         if (m_proxy_control.m_proxy->parkingBrakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed) {
    //             m_pLogger->LogWarn() << "parkingBrakeEvent Subscribe directly";
    //             m_proxy_control.m_proxy->parkingBrakeEvent.Subscribe(3);
    //         }
    //     });
    //     if (m_proxy_control.m_proxy->parkingBrakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscriptionPending) {
    //             m_pLogger->LogWarn() << "parkingBrakeEvent Subscribe directly when pending";
    //             m_proxy_control.m_proxy->parkingBrakeEvent.Unsubscribe();
    //             m_proxy_control.m_proxy->parkingBrakeEvent.Subscribe(3);
    //     }
    // }

    // flushLogger();
}
} // namespace fusion
