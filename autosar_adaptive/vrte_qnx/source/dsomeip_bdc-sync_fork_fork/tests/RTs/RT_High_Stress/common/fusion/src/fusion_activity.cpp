//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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

#include "fusion_activity.h"

// includes for used services
#include "aubist/com_app/types/impl_type_position.h"

namespace fusion
{
FusionActivity::FusionActivity(ara::core::String logPrefix, uint32_t instanceId) : m_logPrefix(logPrefix)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;

    int result = std::system("mkdir -p /tmp/vrte/results");

    if (result != 0)
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << "Failed to create a directory.(code: " << result << ")";
        exit(EXIT_FAILURE);
    }

    m_fusionLog = std::ofstream("/tmp/vrte/results/fusion" + std::to_string(instanceId) + ".log");

    if (!m_fusionLog)
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << std::string("Failed to open a log file.");
        exit(EXIT_FAILURE);
    }

    m_instanceId = instanceId;
}

void FusionActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.12", 50000 + m_instanceId);
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("sending TestCommand::START");
    control_channel->send_message(TestCommand::START);

    char msg;
    control_channel->get_message_timeout(&msg, 1, 5, 0);
    if (static_cast<TestCommand>(msg) != TestCommand::SEND_CONFIGURATION)
    {
        m_pLogger->LogError() << m_logPrefix
                              << "Failed to get configuration(Not received TestCommand::SEND_CONFIGURATION)";
        exit(EXIT_FAILURE);
    }

    m_shortInterval = getConfiguration("shortInterval");
    m_longInterval  = getConfiguration("longInterval");
    m_largeInterval = getConfiguration("largeInterval");
    m_shortDuration = getConfiguration("shortDuration");
    m_longDuration  = getConfiguration("longDuration");
    m_smallSize     = getConfiguration("smallSize");
    m_largeSize     = getConfiguration("largeSize");
    m_timesOfShort  = m_shortDuration * 1000 / m_shortInterval;
    m_timesOfLong   = m_longDuration * 1000 / m_longInterval;
    logToTextInfo("timesOfShort was set to " + std::to_string(m_timesOfShort));
    logToTextInfo("timesOfLong was set to " + std::to_string(m_timesOfLong));
    m_timesOfLarge = getConfiguration("timesOfLarge");

    // Enable only StartFindService
    ara::com::InstanceIdentifier radarInstanceId(std::to_string(m_instanceId));

    auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
               ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
        },
        radarInstanceId);

    if (!serviceHandlesResult.HasValue())
    {
        m_pLogger->LogError() << m_logPrefix << ara::core::StringView("Find proxy error ")
                              << serviceHandlesResult.Error();
    }
    else
    {
        m_handle = serviceHandlesResult.Value();
    }
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << m_logPrefix << ara::core::StringView("enter deinit()");
    logToTextInfo("enter deinit()");

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    control_channel->send_message(TestCommand::EXIT);

    logToTextInfo("done deinit()");
}

void FusionActivity::act()
{
    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 0, 16);

    if (rv == -1) // if the socket times out -1 is received
    {
        sleep_for(std::chrono::milliseconds(16)); // yield some cpu time to other threads while nothing can be done
        return;                                   // execute the next act
    }
    else if (rv < -1)
    {
        control_channel->send_message(TestCommand::EXIT); // EXIT is also used for errors
        return;
    }
    while (!m_proxy)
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
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "exit signal received";
        quit = true;
        return; // force exit act, deinit will still be executed
    }
    case TestCommand::SEND_SUBSCRIBE_TCP:
    {
        control_channel->send_message(TestCommand::SEND_SUBSCRIBE_TCP);
        if (!m_setHandler_tcp)
        {
            m_proxy->TcpEvent1.SetReceiveHandler([this]() { FusionActivity::TcpEvent1Received(); });
            m_proxy->TcpEvent2.SetReceiveHandler([this]() { FusionActivity::TcpEvent2Received(); });
            m_setHandler_tcp = true;
        }

        // subscribe to event
        m_proxy->TcpEvent1.Subscribe(1);
        m_proxy->TcpEvent2.Subscribe(1);
        waitForSubscriptionReady(&(m_proxy->TcpEvent1), &(m_proxy->TcpEvent2), "Tcp");

        break;
    }
    case TestCommand::SEND_TCP_SHORT:
    {
        control_channel->send_message(TestCommand::SEND_TCP_SHORT);
        m_events_received_count = 0;
        m_current_data_size     = m_smallSize;
        logToTextInfo("Starting SEND_TCP_SHORT");
        sendMethodAndCheckEvent(&(m_proxy->TcpMethod1),
                                &(m_proxy->TcpMethod2),
                                "Tcp",
                                m_timesOfShort,
                                m_shortInterval,
                                m_smallSize);
        logToTextInfo("Done SEND_TCP_SHORT");
        break;
    }
    case TestCommand::SEND_TCP_LONG:
    {
        control_channel->send_message(TestCommand::SEND_TCP_LONG);
        m_events_received_count = 0;
        m_current_data_size     = m_smallSize;
        logToTextInfo("Starting SEND_TCP_LONG");
        sendMethodAndCheckEvent(&(m_proxy->TcpMethod1),
                                &(m_proxy->TcpMethod2),
                                "Tcp",
                                m_timesOfLong,
                                m_longInterval,
                                m_smallSize);
        logToTextInfo("Done SEND_TCP_LONG");
        break;
    }
    case TestCommand::SEND_TCP_LARGE:
    {
        control_channel->send_message(TestCommand::SEND_TCP_LARGE);
        m_events_received_count = 0;
        m_current_data_size     = m_largeSize;
        logToTextInfo("Starting SEND_TCP_LARGE");
        sendMethodAndCheckEvent(&(m_proxy->TcpMethod1),
                                &(m_proxy->TcpMethod2),
                                "Tcp",
                                m_timesOfLarge,
                                m_largeInterval,
                                m_largeSize);
        logToTextInfo("Done SEND_TCP_LARGE");
        break;
    }
    case TestCommand::SEND_UNSUBSCRIBE_TCP:
    {
        control_channel->send_message(TestCommand::SEND_UNSUBSCRIBE_TCP);
        // stopsubscribe to event
        m_proxy->TcpEvent1.Unsubscribe();
        m_proxy->TcpEvent2.Unsubscribe();
        break;
    }
    case TestCommand::SEND_SUBSCRIBE_UDP:
    {
        control_channel->send_message(TestCommand::SEND_SUBSCRIBE_UDP);
        if (!m_setHandler_udp)
        {
            m_proxy->UdpEvent1.SetReceiveHandler([this]() { FusionActivity::UdpEvent1Received(); });
            m_proxy->UdpEvent2.SetReceiveHandler([this]() { FusionActivity::UdpEvent2Received(); });
            m_setHandler_udp = true;
        }

        // subscribe to event
        m_proxy->UdpEvent1.Subscribe(1);
        m_proxy->UdpEvent2.Subscribe(1);
        waitForSubscriptionReady(&(m_proxy->UdpEvent1), &(m_proxy->UdpEvent2), "Udp");

        break;
    }
    case TestCommand::SEND_UDP_SHORT:
    {
        control_channel->send_message(TestCommand::SEND_UDP_SHORT);
        m_events_received_count = 0;
        m_current_data_size     = m_smallSize;
        logToTextInfo("Starting SEND_UDP_SHORT");
        sendMethodAndCheckEvent(&(m_proxy->UdpMethod1),
                                &(m_proxy->UdpMethod2),
                                "Udp",
                                m_timesOfShort,
                                m_shortInterval,
                                m_smallSize);
        logToTextInfo("Done SEND_UDP_SHORT");
        break;
    }
    case TestCommand::SEND_UDP_LONG:
    {
        control_channel->send_message(TestCommand::SEND_UDP_LONG);
        m_events_received_count = 0;
        m_current_data_size     = m_smallSize;
        logToTextInfo("Starting SEND_UDP_LONG");
        sendMethodAndCheckEvent(&(m_proxy->UdpMethod1),
                                &(m_proxy->UdpMethod2),
                                "Udp",
                                m_timesOfLong,
                                m_longInterval,
                                m_smallSize);
        logToTextInfo("Done SEND_UDP_LONG");
        break;
    }
    case TestCommand::SEND_UDP_LARGE:
    {
        control_channel->send_message(TestCommand::SEND_UDP_LARGE);
        m_events_received_count = 0;
        m_current_data_size     = m_largeSize;
        logToTextInfo("Starting SEND_UDP_LARGE");
        sendMethodAndCheckEvent(&(m_proxy->UdpMethod1),
                                &(m_proxy->UdpMethod2),
                                "Udp",
                                m_timesOfLarge,
                                m_largeInterval,
                                m_largeSize);
        logToTextInfo("Done SEND_UDP_LARGE");
        break;
    }
    case TestCommand::SEND_UNSUBSCRIBE_UDP:
    {
        control_channel->send_message(TestCommand::SEND_UNSUBSCRIBE_UDP);
        // stopsubscribe to event
        m_proxy->UdpEvent1.Unsubscribe();
        m_proxy->UdpEvent2.Unsubscribe();
        break;
    }
    default:
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << "Bad message from control channel";
        control_channel->send_message(TestCommand::EXIT);
        break;
    }
    }
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
}

template<typename Event1, typename Event2>
void FusionActivity::waitForSubscriptionReady(Event1* event1, Event2* event2, std::string protocol)
{
    std::string event_name_1 = protocol + "Event1";
    std::string event_name_2 = protocol + "Event2";
    logToTextInfo("Checking SubscriptionState...");
    while (true)
    {
        sleep_for(std::chrono::milliseconds(1000));
        ara::com::SubscriptionState subscriptionState1 = (*event1).GetSubscriptionState();
        logToTextInfo(event_name_1
                      + ".GetSubscriptionState: " + std::to_string(static_cast<uint8_t>(subscriptionState1)));
        ara::com::SubscriptionState subscriptionState2 = (*event2).GetSubscriptionState();
        logToTextInfo(event_name_2
                      + ".GetSubscriptionState: " + std::to_string(static_cast<uint8_t>(subscriptionState2)));
        if (subscriptionState1 == ara::com::SubscriptionState::kSubscribed
            && subscriptionState2 == ara::com::SubscriptionState::kSubscribed)
        {
            logToTextInfo("All subscriptions are ready");
            control_channel->send_message(TestCommand::SUBSCRIPTION_IS_READY);
            break;
        }
    }
}

template<typename Method1, typename Method2>
void FusionActivity::sendMethodAndCheckEvent(Method1* method1,
                                             Method2* method2,
                                             std::string protocol,
                                             int times,
                                             int interval,
                                             int size)
{
    std::string method_name_1 = protocol + "Method1";
    std::string method_name_2 = protocol + "Method2";

    // wait for changing m_current_data_size of servers
    sleep_for(std::chrono::milliseconds(1000));

    // SOMEIP Test TP Method
    aubist::com_app::types::Position target_position;

    // Set Method data (0x00-0xff)
    target_position.x = 0x10203040;
    for (auto j = 0; j < size; j++)
    {
        target_position.objectVectorMethod.push_back(static_cast<unsigned char>(j % 0x100));
    }

    // Get future.
    m_methods_received_count = 0;
    for (int i = 1; i <= times; i++)
    {
        std::string header                         = "Sent Methods #" + std::to_string(i) + " ";
        std::chrono::steady_clock::time_point now1 = std::chrono::steady_clock::now();
        auto method_future1                        = (*method1)(target_position);
        auto method_future2                        = (*method2)(target_position);
        bool isf1                                  = false;
        bool isf2                                  = false;
        bool* pisf1                                = &isf1;
        bool* pisf2                                = &isf2;
        method_future1.then([=](auto result) {
            auto method_output = result.get();
            if (method_output.success)
            {
                logToTextInfo(header + method_name_1 + " successful is " + std::to_string(method_output.success));
                m_methods_received_count++;
            }
            else
            {
                logToTextError(header + method_name_1 + " error is " + std::to_string(method_output.success));
            }
            *pisf1 = true;
        });
        method_future2.then([=](auto result) {
            auto method_output = result.get();
            if (method_output.success)
            {
                logToTextInfo(header + method_name_2 + " successful is " + std::to_string(method_output.success));
                m_methods_received_count++;
            }
            else
            {
                logToTextError(header + method_name_2 + " error is " + std::to_string(method_output.success));
            }
            *pisf2 = true;
        });
        for (int i = 10; i <= interval && (!isf1 || !isf2); i += 10)
        {
            sleep_for(std::chrono::milliseconds(10));
        }

        if (!isf1)
        {
            logToTextError(header + method_name_1 + " did not finish in " + std::to_string(interval));
        }
        if (!isf2)
        {
            logToTextError(header + method_name_2 + " did not finish in " + std::to_string(interval));
        }

        std::chrono::steady_clock::time_point now2 = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now2 - now1).count();
        logToTextInfo(header + "has finished in " + std::to_string(elapsed) + " milliseconds");
        if (elapsed <= interval)
        {
            sleep_for(std::chrono::milliseconds(interval - elapsed));
        }
    }

    int previous_count = m_events_received_count;
    // counts which could not receive an event while sleep
    int no_receive_count = 0;
    // almost all events are received at this time
    for (int i = 0; i < times * 0.1 && m_events_received_count < times * 2; i++)
    {
        // check that it receives an event or not while it sleeps
        sleep_for(std::chrono::milliseconds(interval));

        if (m_events_received_count >= times * 2)
        {
            break;
        }
        // finish this loop if counts of receiving an event is the same to the previous counts and it happens greater
        // than ten times in a row
        else if (previous_count == m_events_received_count && ++no_receive_count > 10)
        {
            logToTextError("It seems that it will not receive an event anymore");
            break;
        }
        // reset the count if counts of receiving an event is not the same to the previous counts
        else if (previous_count != m_events_received_count)
        {
            no_receive_count = 0;
            previous_count   = m_events_received_count;
        }
    }

    std::string successRatio = "(" + std::to_string(m_events_received_count) + "/" + std::to_string(times * 2) + ")";
    if (m_events_received_count == times * 2)
    {
        logToTextInfo("All " + protocol + " events succeeded" + successRatio);
        control_channel->send_message(TestCommand::SEND_EVENT_OK);
    }
    else
    {
        logToTextError("Some " + protocol + " events failed" + successRatio);
        control_channel->send_message(TestCommand::SEND_EVENT_ERROR);
    }

    successRatio = "(" + std::to_string(m_methods_received_count) + "/" + std::to_string(times * 2) + ")";
    if (m_methods_received_count == times * 2)
    {
        logToTextInfo("All " + protocol + " methods succeeded" + successRatio);
        control_channel->send_message(TestCommand::SEND_METHOD_OK);
    }
    else
    {
        logToTextError("Some " + protocol + " methods failed" + successRatio);
        control_channel->send_message(TestCommand::SEND_METHOD_ERROR);
    }
}

std::string FusionActivity::getNow()
{
    tm localTime;
    std::chrono::system_clock::time_point t = std::chrono::system_clock::now();
    time_t now                              = std::chrono::system_clock::to_time_t(t);
    localtime_r(&now, &localTime);

    const std::chrono::duration<double> tse = t.time_since_epoch();
    std::chrono::seconds::rep milliseconds  = std::chrono::duration_cast<std::chrono::milliseconds>(tse).count() % 1000;
    std::chrono::seconds::rep microseconds  = std::chrono::duration_cast<std::chrono::microseconds>(tse).count() % 1000;
    std::chrono::seconds::rep nanoseconds   = std::chrono::duration_cast<std::chrono::nanoseconds>(tse).count() % 1000;

    std::ostringstream str;
    str << (1900 + localTime.tm_year) << '-' << std::setfill('0') << std::setw(2) << (localTime.tm_mon + 1) << '-'
        << std::setfill('0') << std::setw(2) << localTime.tm_mday << ' ' << std::setfill('0') << std::setw(2)
        << localTime.tm_hour << ':' << std::setfill('0') << std::setw(2) << localTime.tm_min << ':' << std::setfill('0')
        << std::setw(2) << localTime.tm_sec << '.' << std::setfill('0') << std::setw(3) << milliseconds
        << std::setfill('0') << std::setw(3) << microseconds << std::setfill('0') << std::setw(3) << nanoseconds;
    return str.str();
}

void FusionActivity::logToTextInfo(std::string content)
{
    m_fusionLog << getNow() << ": Info: " << content << std::endl;
}

void FusionActivity::logToTextError(std::string content)
{
    m_fusionLog << getNow() << ": Error: " << content << std::endl;
}

int FusionActivity::getConfiguration(std::string name)
{
    control_channel->send_message(TestCommand::SEND_CONFIGURATION);
    char lengthChar;
    int success = control_channel->get_message_timeout(&lengthChar, 1, 5, 0);

    if (success == -1)
    {
        m_pLogger->LogError() << m_logPrefix << "Failed to get configuration:" << name << "(Not received length)";
        exit(EXIT_FAILURE);
    }

    int length = static_cast<int>(lengthChar) - 48;
    if (length < 1 || length > 9)
    {
        m_pLogger->LogError() << m_logPrefix << "Failed to get configuration:" << name << "(length=" << length
                              << " is invalid)";
        exit(EXIT_FAILURE);
    }

    control_channel->send_message(TestCommand::SEND_CONFIGURATION);
    char configurationValue[10] = {0};
    success                     = control_channel->get_message_timeout(configurationValue, length, 5, 0);

    if (success == -1)
    {
        m_pLogger->LogError() << m_logPrefix << "Failed to get configuration:" << name
                              << "(Not received configurationValue)";
        exit(EXIT_FAILURE);
    }

    int configurationValueInt = atoi(configurationValue);

    if (configurationValueInt == 0)
    {
        m_pLogger->LogError() << m_logPrefix << "the value of " << name << " is invalid.";
        exit(EXIT_FAILURE);
    }

    logToTextInfo(name + " will be set to " + std::to_string(configurationValueInt));

    return configurationValueInt;
}
} // namespace fusion