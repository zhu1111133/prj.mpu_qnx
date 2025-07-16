//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/core/future.h"
#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "client_sock_utils.h"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <random>
#include <sstream>
#include <string>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif

namespace fusion
{
enum class TestCommand : char
{
    START                 = '1',
    SEND_CONFIGURATION    = '2',
    RECEIVED_OFFER        = '4',
    EXIT                  = '5',
    SEND_SUBSCRIBE_TCP    = '6',
    SEND_UNSUBSCRIBE_TCP  = '7',
    SEND_SUBSCRIBE_UDP    = '8',
    SEND_UNSUBSCRIBE_UDP  = '9',
    SUBSCRIPTION_IS_READY = 'A',
    SEND_TCP_SHORT        = 'B',
    SEND_TCP_LONG         = 'C',
    SEND_TCP_LARGE        = 'D',
    SEND_UDP_SHORT        = 'E',
    SEND_UDP_LONG         = 'F',
    SEND_UDP_LARGE        = 'G',
    SEND_EVENT_OK         = 'H',
    SEND_METHOD_OK        = 'H',
    SEND_EVENT_ERROR      = 'I',
    SEND_METHOD_ERROR     = 'I',
};

/*!
 *  \brief Class implementing fusion activity.
 *
 *  Fusion activity implementing function of data fusion.
 */
class FusionActivity
{
public:
    FusionActivity(ara::core::String logPrefix, uint32_t instanceId);

    /*!
     *  \brief Initializes fusion activity.
     *
     *  Initializes fusion activity. This is called during initialization of the runtime.
     */
    void init();

    /*!
     *  \brief deInitializes fusion activity.
     *
     *  deInitializes fusion activity. This is called during deinitialization of the runtime.
     */
    void deinit();

    /*!
     *  \brief Runs fusion activity.
     *
     *  Executable unit triggered to perform fusion activity.
     */
    void act();
    template<typename Event1, typename Event2>
    void waitForSubscriptionReady(Event1*, Event2*, std::string);
    template<typename Method1, typename Method2>
    void sendMethodAndCheckEvent(Method1*, Method2*, std::string, int, int, int);

    /*!
     *  \brief Callback to change to radar service offer changes.
     *
     *  Callback executed whenever a change for radar service offers happen.
     *
     */
    void serviceAvailabilityCallback(
        ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
        ara::com::FindServiceHandle)
    {
        for (auto it : handles)
        {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ") << it.GetInstanceId().ToString()
                                 << std::string(" is available");
            logToTextInfo("Instance " + std::to_string(it.GetInstanceId().getInstanceId()) + " is available");
        }
        if (handles.size() > 0)
        {
            std::lock_guard<std::mutex> lock(m_proxy_mutex);
            if (nullptr == m_proxy)
            {
                for (auto it : handles)
                {
                    // Search for Service instance Id. If found, create proxy Object accordingly.
                    auto instanceId = static_cast<std::uint32_t>(it.GetInstanceId().getInstanceId());
                    if (m_instanceId == instanceId)
                    {
                        m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(it);
                        m_pLogger->LogInfo()
                            << m_logPrefix.c_str() << std::string("Created proxy from handle with instance: ")
                            << it.GetInstanceId().ToString();
                        logToTextInfo("Created proxy from handle with instance: " + std::to_string(it.GetInstanceId().getInstanceId()));
                        this->control_channel->send_message(TestCommand::RECEIVED_OFFER);
                        break;
                    }
                }
            }
        }
    }

    template<typename Event>
    void EventReceived(Event* event, std::string name)
    {
        (*event).GetNewSamples(
            [this, name](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> f) {
                if (f.Get() != nullptr)
                {
                    aubist::com_app::types::ByteArray l_dataVector = f->objectVector;
                    if (!l_dataVector.empty() && static_cast<int>(l_dataVector.size()) == m_current_data_size)
                    {
                        logToTextInfo("Callback: " + name + ": Received a valid sample");
                        m_events_received_count++;
                    }
                    else
                    {
                        logToTextError("Callback: " + name + ": l_dataVector is empty or does not have enough size");
                    }
                }
            },
            1);
    }

    void TcpEvent1Received()
    {
        EventReceived(&(m_proxy->TcpEvent1), "TcpEvent1");
    }

    void TcpEvent2Received()
    {
        EventReceived(&(m_proxy->TcpEvent2), "TcpEvent2");
    }

    void UdpEvent1Received()
    {
        EventReceived(&(m_proxy->UdpEvent1), "UdpEvent1");
    }

    void UdpEvent2Received()
    {
        EventReceived(&(m_proxy->UdpEvent2), "UdpEvent2");
    }

    bool shouldQuit() const
    {
        return this->quit;
    }

protected:
    std::unique_ptr<sock_utils::ClientSock> control_channel;
    bool quit{false};
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    std::mutex m_proxy_mutex;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(
        ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose));
    ara::com::FindServiceHandle m_handle;
    bool m_setHandler_tcp = false;
    bool m_setHandler_udp = false;
    std::ofstream m_fusionLog;
    uint32_t m_instanceId;
    int m_shortInterval;
    int m_longInterval;
    int m_largeInterval;
    int m_shortDuration;
    int m_longDuration;
    int m_smallSize;
    int m_largeSize;
    int m_timesOfShort;
    int m_timesOfLong;
    int m_timesOfLarge;
    int m_events_received_count;
    int m_methods_received_count;
    int m_current_data_size;

    std::string getNow();
    void logToTextInfo(std::string);
    void logToTextError(std::string);
    int getConfiguration(std::string);
};
} // namespace fusion