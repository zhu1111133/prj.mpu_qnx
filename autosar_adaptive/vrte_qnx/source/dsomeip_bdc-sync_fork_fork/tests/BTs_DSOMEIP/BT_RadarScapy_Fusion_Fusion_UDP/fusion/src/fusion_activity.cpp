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
#include <cstddef>
#include <cstdlib>
#include <exception>
#include <future>
#include <iomanip>
#include <iostream>
#include <fstream>
#include <mutex>
#include <sstream>
#include <stdint.h>
#include <thread>
#include "client_sock_utils.h"
#include <sys/file.h>
#include <ara/log/sync.h>
#include <chrono>
// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

using std::this_thread::sleep_for;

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
    m_pLogger->LogDebug() << m_logPrefix << "Connecting to port " << PORT;
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", PORT); // PORT comes from cmake
    (m_pLogger->LogDebug()).Flush();

    control_channel->send_message(TestCommand::START);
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
    sleep_for(std::chrono::milliseconds(128));
    control_channel->send_message(TestCommand::EXIT);
}



void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << "act waiting for control channel";
    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16); // timeout is in milliseconds
    if (rv == -1)                                               // if the socket times out -1 is received
    {
        sleep_for(std::chrono::milliseconds(16)); // yield some cpu time to other threads while nothing can be done
        return;                                   // execute the next act
    }
    else if (rv < -1)
    {
        control_channel->send_message(TestCommand::EXIT); // EXIT is also used for errors
        return;
    }
    while (m_proxy == nullptr && static_cast<TestCommand>(msg) != TestCommand::FIND_SERVICE)
    {
        // everything will break if you completely remove this sleep, this must exist because m_proxy does not get set
        // in this thread however, this does NOT mean that the test is dependent on timing, this simply gives cpu time
        // to other threads
        sleep_for(std::chrono::milliseconds(10)); // yield cpu time to other threads that can set m_proxy
    }

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT:
    {
        quit = true;
    }
    break;
    case TestCommand::SUBSCRIBE_TO_EVENTS:
    {
        std::lock_guard<std::mutex> lock(m_proxy_mutex);
        m_pLogger->LogDebug() << m_logPrefix << "------Subscribe-----";
        if (m_proxy->brakeEvent.GetSubscriptionState() != ara::com::SubscriptionState::kSubscribed
            && m_proxy->parkingBrakeEvent.GetSubscriptionState() != ara::com::SubscriptionState::kSubscribed
            && m_proxy->FrontObjectDistance.GetSubscriptionState() != ara::com::SubscriptionState::kSubscribed)
        {
            control_channel->send_message(TestCommand::SUBSCRIBE_TO_EVENTS);
            m_proxy->brakeEvent.Subscribe(3);
            m_proxy->parkingBrakeEvent.Subscribe(1);
            m_proxy->FrontObjectDistance.Subscribe(1);
            (m_pLogger->LogDebug() << "state after subscribe" << static_cast<int>(m_proxy->brakeEvent.GetSubscriptionState())).Flush();

            static bool setHandler = false;
            if(!setHandler)
            {
                setHandler = true;
                m_proxy->brakeEvent.SetReceiveHandler([this] { this->brakeEventReceived(); });
                m_proxy->parkingBrakeEvent.SetReceiveHandler([this] { this->parkingBrakeEventReceived(); });
                m_proxy->FrontObjectDistance.SetReceiveHandler([this] { this->frontObjectDistanceReceived(); });
            }
        }
    }
    break;
    case TestCommand::UNSUBSCRIBE_FROM_EVENTS :
        {
            std::lock_guard<std::mutex> lock(m_proxy_mutex);
            m_pLogger->LogDebug() << m_logPrefix << "Unsubscribe";
            control_channel->send_message(TestCommand::UNSUBSCRIBE_FROM_EVENTS);
            m_proxy->brakeEvent.Unsubscribe();
            m_proxy->parkingBrakeEvent.Unsubscribe();
            m_proxy->FrontObjectDistance.Unsubscribe();
        }
    break;
    case TestCommand::FIND_SERVICE:
    {
        std::lock_guard<std::mutex> lock(m_proxy_mutex);
        m_pLogger->LogDebug() << m_logPrefix << "----------------find service------";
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
        return;
    }
    case TestCommand::VERIFY_SUBSCRIBED:
    {
        std::lock_guard<std::mutex> lock(m_proxy_mutex);
        if(m_proxy->brakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed
            && m_proxy->parkingBrakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed
            && m_proxy->FrontObjectDistance.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed)
        {
            control_channel->send_message(TestCommand::VERIFY_SUBSCRIBED);
        }
        else
        {
            control_channel->send_message(TestCommand::EXIT); // error
        }
    }
    break;
    case TestCommand::VERIFY_NOT_SUBSCRIBED:
    {
        std::lock_guard<std::mutex> lock(m_proxy_mutex);
        if (m_proxy->brakeEvent.GetSubscriptionState()
                == ara::com::SubscriptionState::kSubscriptionPending
            && m_proxy->parkingBrakeEvent.GetSubscriptionState()
                   == ara::com::SubscriptionState::kSubscriptionPending
            && m_proxy->FrontObjectDistance.GetSubscriptionState()
                   == ara::com::SubscriptionState::kSubscriptionPending)
        {
            control_channel->send_message(TestCommand::VERIFY_NOT_SUBSCRIBED);
        }
        else
        {
            control_channel->send_message(TestCommand::EXIT); // error
        }
    }
    break;
    default:
    {
        m_pLogger->LogError() << m_logPrefix << "Unknown control channel command" << msg;
        control_channel->send_message(TestCommand::EXIT);
    }
    break;
    }

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
    ara::log::Sync();
    

}
} // namespace fusion
