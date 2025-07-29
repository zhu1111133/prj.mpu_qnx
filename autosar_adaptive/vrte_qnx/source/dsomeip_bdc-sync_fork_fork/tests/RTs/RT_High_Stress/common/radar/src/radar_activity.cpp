//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "radar_activity.h"

#include "ara/core/future.h"

#include <cstdlib>
#include <cstring>
#include <stdint.h>

using std::this_thread::sleep_for;

namespace radar
{
std::string getNow()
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

void logToTextInfo(std::string content, std::ofstream* stream)
{
    (*stream) << getNow() << ": Info: " << content << std::endl;
}

void logToTextError(std::string content, std::ofstream* stream)
{
    (*stream) << getNow() << ": Error: " << content << std::endl;
}

template<typename OutputMethod>
inline ara::core::Future<OutputMethod> radarImp::Method(OutputMethod output_method,
                                                        const aubist::com_app::types::Position target_position,
                                                        std::string name)
{
    logToTextInfo(name + " starting", m_radarLog);
    output_method.success = true;

    uint8_t el_chkdat = 0x55;
    uint8_t el_dat    = 0;
    int el_count      = 0;

    logToTextInfo(name + ":target_position.x:" + std::to_string(target_position.x) + " " + name
                      + ":len:" + std::to_string(m_current_data_size),
                  m_radarLog);

    // Method Data check
    for (uint8_t el : target_position.objectVectorMethod)
    {
        el_chkdat = static_cast<unsigned char>(el);
        el_dat    = static_cast<unsigned char>(el_count);

        if ((el_dat & 0xff) != el_chkdat)
        {
            logToTextError(name + ":ERROR chk:" + std::to_string(el_chkdat) + " dat:" + std::to_string(el_dat),
                           m_radarLog);
            m_pLogger->LogError() << m_logPrefix.c_str() << name << ":ERROR chk:" << el_chkdat << " dat:" << el_dat;
            output_method.success = false;
            break;
        }
        el_count++;
    }

    // Method Data Length check
    if (el_count != m_current_data_size)
    {
        logToTextError(name + ":ERROR len:" + std::to_string(m_current_data_size) + " " + name
                           + ":ERROR count:" + std::to_string(el_count),
                       m_radarLog);
        m_pLogger->LogError() << m_logPrefix.c_str() << name << ":ERROR len:" << m_current_data_size << name
                              << ":ERROR count:" << el_count;
        output_method.success = false;
    }

    // Set the promise value.
    logToTextInfo(name + " done", m_radarLog);
    ara::core::Promise<OutputMethod> promise;
    promise.set_value(std::move(output_method));
    return promise.get_future();
}

ara::core::Future<aubist::com_app::OutputTcpMethod1> radarImp::TcpMethod1(
    const aubist::com_app::types::Position target_position)
{
    struct aubist::com_app::OutputTcpMethod1 output;
    return Method(output, target_position, __FUNCTION__);
}

ara::core::Future<aubist::com_app::OutputTcpMethod2> radarImp::TcpMethod2(
    const aubist::com_app::types::Position target_position)
{
    struct aubist::com_app::OutputTcpMethod2 output;
    return Method(output, target_position, __FUNCTION__);
}

ara::core::Future<aubist::com_app::OutputUdpMethod1> radarImp::UdpMethod1(
    const aubist::com_app::types::Position target_position)
{
    struct aubist::com_app::OutputUdpMethod1 output;
    return Method(output, target_position, __FUNCTION__);
}

ara::core::Future<aubist::com_app::OutputUdpMethod2> radarImp::UdpMethod2(
    const aubist::com_app::types::Position target_position)
{
    struct aubist::com_app::OutputUdpMethod2 output;
    return Method(output, target_position, __FUNCTION__);
}

RadarActivity::RadarActivity(ara::core::String logPrefix, uint32_t instanceId)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "radar's RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    int result = std::system("mkdir -p /tmp/vrte/results");

    if (result != 0)
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << "Failed to create a directory.(code: " << result << ")";
        exit(EXIT_FAILURE);
    }

    m_radarLog = std::ofstream("/tmp/vrte/results/radar" + std::to_string(instanceId) + ".log");

    if (!m_radarLog)
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << std::string("Failed to open a log file.");
        exit(EXIT_FAILURE);
    }

    m_instanceId = instanceId;

    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

RadarActivity::~RadarActivity()
{
    m_skeleton.reset(nullptr);
}

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.12", 40000 + m_instanceId);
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
    logToTextInfo("timesOfShort was set to " + std::to_string(m_timesOfShort), &m_radarLog);
    logToTextInfo("timesOfLong was set to " + std::to_string(m_timesOfLong), &m_radarLog);
    m_timesOfLarge = getConfiguration("timesOfLarge");

    ara::com::InstanceIdentifier l_instance(std::to_string(m_instanceId));
    m_skeleton.reset(new radarImp(l_instance, &m_radarLog));
}

void RadarActivity::deinit()
{
    logToTextInfo("enter deinit()", &m_radarLog);

    // StopOfferService
    m_skeleton->StopOfferService();
    control_channel->send_message(TestCommand::EXIT);

    logToTextInfo("done deinit()", &m_radarLog);
}

void RadarActivity::act()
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

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "exit signal received";
        quit = true;
        return;
    }
    case TestCommand::SEND_OFFER:
    {
        // Offering Service.
        control_channel->send_message(TestCommand::SEND_OFFER);
        m_skeleton->OfferService();
        break;
    }
    case TestCommand::SEND_TCP_SHORT:
    {
        control_channel->send_message(TestCommand::SEND_TCP_SHORT);
        m_current_data_size = m_smallSize;
        logToTextInfo("Starting SEND_TCP_SHORT", &m_radarLog);
        sendEvent(&(m_skeleton->TcpEvent1),
                  &(m_skeleton->TcpEvent2),
                  "Tcp",
                  m_timesOfShort,
                  m_shortInterval,
                  m_smallSize);
        logToTextInfo("Done SEND_TCP_SHORT", &m_radarLog);
        break;
    }
    case TestCommand::SEND_TCP_LONG:
    {
        control_channel->send_message(TestCommand::SEND_TCP_LONG);
        m_current_data_size = m_smallSize;
        logToTextInfo("Starting SEND_TCP_LONG", &m_radarLog);
        sendEvent(&(m_skeleton->TcpEvent1), &(m_skeleton->TcpEvent2), "Tcp", m_timesOfLong, m_longInterval, m_smallSize);
        logToTextInfo("Done SEND_TCP_LONG", &m_radarLog);
        break;
    }
    case TestCommand::SEND_TCP_LARGE:
    {
        control_channel->send_message(TestCommand::SEND_TCP_LARGE);
        m_current_data_size = m_largeSize;
        logToTextInfo("Starting SEND_TCP_LARGE", &m_radarLog);
        sendEvent(&(m_skeleton->TcpEvent1),
                  &(m_skeleton->TcpEvent2),
                  "Tcp",
                  m_timesOfLarge,
                  m_largeInterval,
                  m_largeSize);
        logToTextInfo("Done SEND_TCP_LARGE", &m_radarLog);
        break;
    }
    case TestCommand::SEND_UDP_SHORT:
    {
        control_channel->send_message(TestCommand::SEND_UDP_SHORT);
        m_current_data_size = m_smallSize;
        logToTextInfo("Starting SEND_UDP_SHORT", &m_radarLog);
        sendEvent(&(m_skeleton->UdpEvent1),
                  &(m_skeleton->UdpEvent2),
                  "Udp",
                  m_timesOfShort,
                  m_shortInterval,
                  m_smallSize);
        logToTextInfo("Done SEND_UDP_SHORT", &m_radarLog);
        break;
    }
    case TestCommand::SEND_UDP_LONG:
    {
        control_channel->send_message(TestCommand::SEND_UDP_LONG);
        m_current_data_size = m_smallSize;
        logToTextInfo("Starting SEND_UDP_LONG", &m_radarLog);
        sendEvent(&(m_skeleton->UdpEvent1), &(m_skeleton->UdpEvent2), "Udp", m_timesOfLong, m_longInterval, m_smallSize);
        logToTextInfo("Done SEND_UDP_LONG", &m_radarLog);
        break;
    }
    case TestCommand::SEND_UDP_LARGE:
    {
        control_channel->send_message(TestCommand::SEND_UDP_LARGE);
        m_current_data_size = m_largeSize;
        logToTextInfo("Starting SEND_UDP_LARGE", &m_radarLog);
        sendEvent(&(m_skeleton->UdpEvent1),
                  &(m_skeleton->UdpEvent2),
                  "Udp",
                  m_timesOfLarge,
                  m_largeInterval,
                  m_largeSize);
        logToTextInfo("Done SEND_UDP_LARGE", &m_radarLog);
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
}

template<typename Event1, typename Event2>
void RadarActivity::sendEvent(Event1* event1, Event2* event2, std::string protocol, int times, int interval, int size)
{
    std::string event_name_1 = protocol + "Event1";
    std::string event_name_2 = protocol + "Event2";

    // wait for changing m_current_data_size of clients
    sleep_for(std::chrono::milliseconds(1000));

    for (int i = 1; i <= times; i++)
    {
        std::chrono::steady_clock::time_point now1 = std::chrono::steady_clock::now();
        auto allocation_result1                    = (*event1).Allocate();
        auto allocation_result2                    = (*event2).Allocate();
        if (!allocation_result1)
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << event_name_1
                                  << " allocation failed with error: " << allocation_result1.Error();
        }
        else if (!allocation_result2)
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << event_name_2
                                  << " allocation failed with error: " << allocation_result2.Error();
        }

        auto l_sampleRadar1 = std::move(allocation_result1).Value();
        auto l_sampleRadar2 = std::move(allocation_result2).Value();

        // write data
        l_sampleRadar1->active = true;
        l_sampleRadar2->active = true;
        for (auto j = 0; j < size; j++)
        {
            l_sampleRadar1->objectVector.push_back(static_cast<unsigned char>(j % 0x100));
            l_sampleRadar2->objectVector.push_back(static_cast<unsigned char>(j % 0x100));
        }

        std::string header = "Sent Events #" + std::to_string(i) + " ";
        auto send_result1  = (*event1).Send(std::move(l_sampleRadar1));
        auto send_result2  = (*event2).Send(std::move(l_sampleRadar2));
        if (send_result1)
        {
            logToTextInfo(header + event_name_1 + " succeeded", &m_radarLog);
        }
        else
        {
            logToTextError(header + event_name_1 + " failed", &m_radarLog);
        }

        if (send_result2)
        {
            logToTextInfo(header + event_name_2 + " succeeded", &m_radarLog);
        }
        else
        {
            logToTextError(header + event_name_2 + " failed", &m_radarLog);
        }

        std::chrono::steady_clock::time_point now2 = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now2 - now1).count();

        logToTextInfo(header + "has finished in " + std::to_string(elapsed), &m_radarLog);
        if (elapsed <= interval)
        {
            sleep_for(std::chrono::milliseconds(interval - elapsed));
        }
        else
        {
            logToTextInfo(header + "exceeded interval=" + std::to_string(interval) + " milliseconds", &m_radarLog);
        }
    }
}

int RadarActivity::getConfiguration(std::string name)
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

    logToTextInfo(name + " will be set to " + configurationValue, &m_radarLog);

    return configurationValueInt;
}
} // namespace radar