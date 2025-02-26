//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "radar_activity.h"

#include "ara/core/future.h"
#include "client_sock_utils.h"

#include <cstdlib>
#include <cstring>
#include <stdint.h>

static std::unique_ptr<sock_utils::ClientSock> control_channel;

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

ara::core::Future<aubist::com_app::OutputAdjust2> radarImp2::Adjust2(
    const aubist::com_app::types::Position target_position)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("radarImp2::methodExecuteAdjust");
    struct aubist::com_app::OutputAdjust2 output;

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
    ara::core::Promise<aubist::com_app::OutputAdjust2> promise;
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

RadarActivity::RadarActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix)
{
    ara::com::InstanceIdentifier l_instance("SOMEIP:19");
    m_skeleton.reset(new radarImp(l_instance));

    ara::com::InstanceIdentifier l_instance2("SOMEIP:18");
    m_skeleton2.reset(new radarImp2(l_instance2));

    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

RadarActivity::~RadarActivity()
{
    m_skeleton.reset(nullptr);
    m_skeleton2.reset(nullptr);
}

ara::core::Future<std::uint32_t> RadarActivity::getUpdateRate()
{
    m_update_rate = 0x00112233; // m_ud_0_100(m_rand_eng);
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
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
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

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
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);
    // Init cached version of the Update Rate field.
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

    m_skeleton2->UpdateRate.RegisterGetHandler([this]() { return this->getUpdateRate(); });

    m_skeleton2->UpdateRate.RegisterSetHandler([this](const std::uint32_t& val) { return this->setUpdateRate(val); });

    m_skeleton2->UpdateRate.Update(0);
    control_channel->send_message(radar::TestCommand::START);
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_skeleton->StopOfferService();
    m_skeleton2->StopOfferService();
    std::this_thread::sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(radar::TestCommand::EXIT);
}

void RadarActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar");

    char msg;
    int rv           = control_channel->get_message_timeout(&msg, 1, 16);
    if (rv == -1)
    {
        std::this_thread::yield();
        return;
    }
    else if (rv < -1)
    {
        control_channel->send_message(TestCommand::EXIT); // EXIT is also used for errors
        return;
    }

    switch (static_cast<radar::TestCommand>(msg))
    {
    case TestCommand::SEND_OFFER:
    {
        control_channel->send_message(radar::TestCommand::SEND_OFFER);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        // Offering Service.
        m_skeleton2->OfferService();
        // Offering Service.
        m_skeleton->OfferService();
    }
    break;
    case TestCommand::SEND_OFFER_AGAIN:
    {
        control_channel->send_message(radar::TestCommand::SEND_OFFER_AGAIN);
        ara::com::InstanceIdentifier l_instance("SOMEIP:19");
        m_skeleton.reset(new radarImp(l_instance));

        ara::com::InstanceIdentifier l_instance2("SOMEIP:18");
        m_skeleton2.reset(new radarImp2(l_instance2));
        // Init cached version of the Update Rate field.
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

        m_skeleton2->UpdateRate.RegisterGetHandler([this]() { return this->getUpdateRate(); });

        m_skeleton2->UpdateRate.RegisterSetHandler(
            [this](const std::uint32_t& val) { return this->setUpdateRate(val); });

        m_skeleton2->UpdateRate.Update(0);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        m_skeleton2->OfferService();
        m_pLogger->LogError() << m_logPrefix.c_str() << "OfferService sent from m_skeleton2 ";
        ara::log::Sync();
        m_skeleton->OfferService();
        m_pLogger->LogError() << m_logPrefix.c_str() << "OfferService sent from m_skeleton1 ";
        ara::log::Sync();
    }
    break;
    case TestCommand::RESET_SKELETONS:
    {
        m_skeleton.reset(nullptr);

        m_skeleton2.reset(nullptr);

        control_channel->send_message(radar::TestCommand::RESET_SKELETONS);
    }
    break;
    case TestCommand::EXIT:
    {
        this->quit = true;
    }
    break;
    default:
    {
        m_pLogger->LogError() << m_logPrefix << "Unknown control channel command";
        control_channel->send_message(radar::TestCommand::EXIT);
    }
    break;
    }

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
}
} // namespace radar
