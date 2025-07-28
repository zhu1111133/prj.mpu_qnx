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
#ifdef __QNX__
#    include <netinet/tcp_var.h>
#    include <sys/sysctl.h>
#endif

#ifndef __QNX__
int runCommand(const std::string& command)
{
    std::string result;
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe)
    {
        return -1;
    }
    else
    {
        char buffer[128];
        while (fgets(buffer, 128, pipe))
        {
            result += buffer;
        }
    }
    pclose(pipe);
    return std::stoi(result);
}
#endif

namespace radar
{
void radarImp::FireAndForget(const aubist::com_app::types::Position)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("radarImp::FireAndForget");
}

ara::core::Future<aubist::com_app::OutputAdjust> radarImp::Adjust(const aubist::com_app::types::Position target_position)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("radarImp::methodExecuteAdjust");
    struct aubist::com_app::OutputAdjust output;

    // Increment the counter.
    m_adjust_count++;

    // Show the target position.

    // Introduce a delay.
    if ((m_adjust_count % 7) == 0)
    {
        // Sleep for 10 secs.
        std::this_thread::sleep_for(std::chrono::seconds(10));

        // Adjusting position took too long, set success to false & deviate the effective position.
        output.effective_position.x = target_position.x + m_ud_0_100(m_rand_eng);
        output.effective_position.y = target_position.y + m_ud_0_100(m_rand_eng);
        output.effective_position.z = target_position.z + m_ud_0_100(m_rand_eng);

        output.success = false;
    }
    else
    {
        // Adjusting position was successful, set success to true and show the effective position.
        output.effective_position.x = target_position.x;
        output.effective_position.y = target_position.y;
        output.effective_position.z = target_position.z;

        output.success = true;
    }

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

ara::core::Future<aubist::com_app::OutputCalibrate> radarImp::Calibrate(const aubist::com_app::types::calibConfig,
                                                                        const aubist::com_app::types::FusionVariant)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("radarImp::methodExecuteCalibrate");
    aubist::com_app::OutputCalibrate output;

    // Increment the counter.
    m_calibrate_count++;

    // Introduce a delay.
    if ((m_calibrate_count % 8) == 0)
    {
        // Sleep for 10 secs.
        std::this_thread::sleep_for(std::chrono::seconds(10));

        // Calibration took too long, set result to false.
        output.result = false;
    }
    else
    {
        // Calibration was successful, set result to true.
        output.result = true;
    }

    // Set the promise value or raise the exception in case calibration went wrong.
    ara::core::Promise<aubist::com_app::OutputCalibrate> promise;
    promise.set_value(std::move(output));

    return promise.get_future();
}

RadarActivity::RadarActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "radar's RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    ara::com::InstanceIdentifier l_instance("SOMEIP:19");
    m_skeleton.reset(new radarImp(l_instance));

    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

RadarActivity::~RadarActivity()
{
    m_skeleton.reset(nullptr);
}

ara::core::Future<std::uint32_t> RadarActivity::getUpdateRate()
{
    m_update_rate = 0x00112233; // m_ud_0_100(m_rand_eng);

    ara::core::Promise<std::uint32_t> promise;
    promise.set_value(std::move(m_update_rate));
    return promise.get_future();
}

ara::core::Future<std::uint16_t> RadarActivity::getRearObjectDistance()
{
    std::uint16_t distance = 0x0011; // m_ud_0_50(m_rand_eng);

    ara::core::Promise<std::uint16_t> promise;
    promise.set_value(std::move(distance));
    return promise.get_future();
}

ara::core::Future<std::uint32_t> RadarActivity::setUpdateRate(std::uint32_t field)
{
    m_update_rate = field;

    ara::core::Promise<std::uint32_t> promise;
    promise.set_value(std::move(field));
    return promise.get_future();
}

ara::core::Future<std::uint16_t> RadarActivity::setObjectDetectionLimit(std::uint16_t field)
{
    m_object_limit = field;

    ara::core::Promise<std::uint16_t> promise;
    promise.set_value(std::move(field));
    return promise.get_future();
}

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    // Init cached version of the Update Rate field.
    control_channel     = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);
    this->m_update_rate = 0;

    // Register Field Getters.
    m_skeleton->UpdateRate.RegisterGetHandler([this]() { return this->getUpdateRate(); });

    m_skeleton->RearObjectDistance.RegisterGetHandler([this]() { return this->getRearObjectDistance(); });

    // Register Field Setters.
    m_skeleton->UpdateRate.RegisterSetHandler([this](const std::uint32_t& val) { return this->setUpdateRate(val); });

    m_skeleton->ObjectDetectionLimit.RegisterSetHandler(
        [this](const std::uint16_t& val) { return this->setObjectDetectionLimit(val); });

    // Initialize Fields Values before Offering Service.
    m_skeleton->UpdateRate.Update(0);
    m_skeleton->FrontObjectDistance.Update(0);
    m_skeleton->RearObjectDistance.Update(0);
    m_skeleton->ObjectDetectionLimit.Update(0);

    m_pLogger->LogInfo() << m_logPrefix.c_str() << "brakeEvent sent";
    const std::uint32_t SETTING_KEEPALIVE_TIME = 5;
#ifdef __QNX__
    size_t len = sizeof(std::uint32_t);
    int mib[4] = {CTL_NET, AF_INET, IPPROTO_TCP, TCPCTL_KEEPIDLE};

    if (sysctl(mib, 4, &m_old_keepalive_time, &len, NULL, 0) == -1)
    {
        m_pLogger->LogError() << std::string("fail to get keepalive_time");
    }
    if (sysctl(mib, 4, NULL, &len, &SETTING_KEEPALIVE_TIME, sizeof(SETTING_KEEPALIVE_TIME)) == -1)
    {
        m_pLogger->LogError() << std::string("fail to set keepalive_time");
    }
    if (sysctl(mib, 4, &m_new_keepalive_time, &len, NULL, 0) == -1)
    {
        m_pLogger->LogError() << std::string("fail to get keepalive_time");
    }
#else
    int ret;
    std::string result;
    std::string command;

    command              = "sysctl -n net.ipv4.tcp_keepalive_time";
    m_old_keepalive_time = runCommand(command.c_str());
    if (m_old_keepalive_time == -1)
    {
        m_pLogger->LogError() << std::string("fail to get keepalive_time");
    }
    command = "sysctl -w net.ipv4.tcp_keepalive_time=" + std::to_string(SETTING_KEEPALIVE_TIME);
    ret     = system(command.c_str());
    if (ret == -1)
    {
        m_pLogger->LogError() << std::string("fail to set keepalive_time");
    }
    command              = "sysctl -n net.ipv4.tcp_keepalive_time";
    m_new_keepalive_time = runCommand(command.c_str());
    if (m_new_keepalive_time == -1)
    {
        m_pLogger->LogError() << std::string("fail to get keepalive_time");
    }
#endif
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Change keepalive_time from") << m_old_keepalive_time
                         << std::string("seconds to") << m_new_keepalive_time << std::string("seconds");

    control_channel->send_message(TestCommand::START);
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_skeleton->StopOfferService();
    std::this_thread::sleep_for(std::chrono::milliseconds(32));
#ifdef __QNX__
    size_t len = sizeof(std::uint32_t);
    int mib[4] = {CTL_NET, AF_INET, IPPROTO_TCP, TCPCTL_KEEPIDLE};

    if (sysctl(mib, 4, NULL, &len, &m_old_keepalive_time, sizeof(m_old_keepalive_time)) == -1)
    {
        m_pLogger->LogError() << std::string("fail to reset keepalive_time");
    }
#else
    int ret;
    std::string result;
    std::string command;

    command = "sysctl -w net.ipv4.tcp_keepalive_time=" + std::to_string(m_old_keepalive_time);
    ret     = system(command.c_str());
    if (ret == -1)
    {
        m_pLogger->LogError() << std::string("fail to reset keepalive_time");
    }
#endif
    control_channel->send_message(TestCommand::EXIT);
}

void RadarActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar");

    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16);

    if (rv == -1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
        return;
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
    default:
    {
        m_pLogger->LogError() << "Unknown command from control channel";
        break;
    }
    }
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
} // namespace radar
