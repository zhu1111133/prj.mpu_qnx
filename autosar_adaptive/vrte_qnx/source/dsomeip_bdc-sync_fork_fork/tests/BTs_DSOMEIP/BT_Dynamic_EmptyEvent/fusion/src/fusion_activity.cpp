#include "fusion_activity.h"

#include <cassert>
#include <chrono>
#include <cstdlib>
#include <exception>
#include <future>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdint.h>

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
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

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31339);

    control_channel->send_message(fusion::TestCommand::START); // start the tests
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);

    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(fusion::TestCommand::EXIT);
}

void FusionActivity::serviceAvailabilityCallback(
    ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
    ara::com::FindServiceHandle)
{
    for (auto it : handles)
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ") << it.GetInstanceId().ToString()
                             << std::string(" is available");
    }
    if (handles.size() > 0)
    {
        std::lock_guard<std::mutex> lock(m_proxy_mutex);
        if (nullptr == m_proxy)
        {
            for (auto it : handles)
            {
                // Search for Service instance Id is 19. If found, create proxy Object accordingly.
                if (19 == static_cast<std::uint32_t>(it.GetInstanceId().getInstanceId()))
                {
                    m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(it);
                    m_pLogger->LogInfo() << m_logPrefix.c_str()
                                         << std::string("Created proxy from handle with instance: ")
                                         << it.GetInstanceId().ToString();
                    control_channel->send_message(fusion::TestCommand::RECEIVED_OFFER);
                }
            }
        }
    }
}

void FusionActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
}

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("fusion act waiting for command ");
    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16);
    if (rv == -1)
    {
        std::this_thread::yield();
        return;
    }
    else if (rv < -1)
    {
        return;
    }

    while (m_proxy == nullptr && static_cast<fusion::TestCommand>(msg) != fusion::TestCommand::SEND_FIND)
    {
        // everything will break if you completely remove this yield, this must exist because m_proxy is not set
        // in this thread however, this does NOT mean that the test is dependent on timing, this simply gives cpu time
        // to other threads
        std::this_thread::yield();
    }

    switch (static_cast<fusion::TestCommand>(msg))
    {
    case fusion::TestCommand::EXIT:
    {
        quit = true;
        return;
    }
    case fusion::TestCommand::SEND_FIND:
    {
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
        control_channel->send_message(fusion::TestCommand::SEND_FIND); // confirm the send of find service

        break;
    }
    case fusion::TestCommand::SEND_SUBSCRIBE:
    {
        if (m_proxy->emptyEvent.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed)
        {
            m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                                 << ara::core::StringView("==== Subscribe to EmptyEvent ====");
            m_proxy->emptyEvent.Subscribe(1);
        }
        else
        {
            m_pLogger->LogError() << "Already subscribed!";
        }
        control_channel->send_message(fusion::TestCommand::SEND_SUBSCRIBE);
        break;
    }
    case fusion::TestCommand::GET_SAMPLES:
    {
        if (m_proxy->emptyEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed)
        {
            ara::log::LogStream logMsg{m_pLogger->LogWarn()};

            m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                                 << ara::core::StringView("==== Trying to get samples for EmptyEvent ====");

            ara::core::Result<std::size_t> freeSample = m_proxy->emptyEvent.GetFreeSampleCount();
            if (freeSample.HasValue())
            {
                m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("emptyEvent: FreeSample: OK")
                                     << freeSample.Value();
            }
            else
            {
                m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("emptyEvent: FreeSample: ! HasValue()");
            }

            m_proxy->emptyEvent.GetNewSamples(
                [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::EmptyStruct const> f) {
                    m_pLogger->LogWarn() << "Got new EmptyEvent sample";
                    if (f.Get() != nullptr)
                    {
                        m_pLogger->LogInfo() << m_logPrefix.c_str() << "Received EmptyEvent";
                        m_proxy->emptyEvent.Unsubscribe();
                        m_proxy->StopFindService(m_handle);
                    }
                },
                1);
        }
        else
        {
            m_pLogger->LogError() << "Not subscribed yet!";
        }
        control_channel->send_message(fusion::TestCommand::GET_SAMPLES);

        break;
    }
    case TestCommand::SEND_UNSUBSCRIBE:
    {
        // Unsubscribe
        if (nullptr != m_proxy)
        {
            m_proxy->emptyEvent.Unsubscribe();
        }
        control_channel->send_message(TestCommand::SEND_UNSUBSCRIBE);
        break;
    }
    default:
    {
        m_pLogger->LogError() << "Unknown command received from peer";
        break;
    }
    }

    flushLogger(); // flush the logger
}
} // namespace fusion
