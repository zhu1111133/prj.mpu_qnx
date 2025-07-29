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
#include "client_sock_utils.h"

#include <ara/log/sync.h>
#include <chrono>

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

static std::unique_ptr<sock_utils::ClientSock> control_channel; // sync / control channel

namespace fusion
{
FusionActivity::FusionActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix), m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

void FusionActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31339);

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

    // Unsubscribe
    if (nullptr != m_proxy)
    {
        m_proxy->brakeEvent.Unsubscribe();
        m_proxy->parkingBrakeEvent.Unsubscribe();
    }

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
}

void FusionActivity::act()
{
    static bool subscribed_to_events{false};

    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("fusion act ") << m_act_count;

    {
        std::lock_guard<std::mutex> lock(m_proxy_mutex);

        if (nullptr != m_proxy)
        {
            if (m_proxy->brakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed)
            {
                // subscribe to event
                m_proxy->brakeEvent.Subscribe(3);
            }

            if (m_proxy->parkingBrakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed)
            {
                // subscribe to event
                m_proxy->parkingBrakeEvent.Subscribe(1);
            }

            if (m_proxy->brakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed
                && m_proxy->parkingBrakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed)
            {
                subscribed_to_events = true;
                control_channel->send_message("1", 1);
            }
            else
            {
                m_pLogger->LogWarn() << "subscriptions pending...";
            }

            if (subscribed_to_events && m_stopped_offer)
            {
                m_pLogger->LogWarn() << "service stopped offer.";

                if (m_proxy->brakeEvent.GetSubscriptionState() != ara::com::SubscriptionState::kSubscribed
                    && m_proxy->parkingBrakeEvent.GetSubscriptionState() != ara::com::SubscriptionState::kSubscribed)
                {
                    m_pLogger->LogWarn() << "subscriptions deleted, resetting m_proxy ptr";
                    m_proxy.reset();
                    control_channel->send_message("2", 1);
                }
            }
        }
        else
        {
            m_pLogger->LogWarn() << "waiting for service offer...";
        }
    }

    m_act_count++;

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    ara::log::Sync();
}

} // namespace fusion
