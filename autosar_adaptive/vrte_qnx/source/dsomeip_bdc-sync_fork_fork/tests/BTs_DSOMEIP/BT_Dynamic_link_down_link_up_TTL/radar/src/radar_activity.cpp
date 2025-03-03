//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
//  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "radar_activity.h"

#include "ara/core/future.h"

#include <cstdlib>
#include <cstring>
#include <stdint.h>

using std::this_thread::sleep_for;

namespace radar
{
const int ADJUST_MSG_SIZE  = 256;
const int ADJUST2_MSG_SIZE = 256;

void radarImp::FireAndForget(const aubist::com_app::types::Position)
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("radarImp::FireAndForget"));
}

ara::core::Future<aubist::com_app::OutputAdjust> radarImp::Adjust(const aubist::com_app::types::Position target_position)
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("radarImp::methodExecuteAdjust"));
    struct aubist::com_app::OutputAdjust output;

    AdjustSub(output, target_position, ADJUST_MSG_SIZE);

    if (0 != m_sleepAdjustMethod.count())
    {
        LOG_AND_FLUSH(m_pLogger->LogDebug(),
                      << m_logPrefix.c_str() << std::string("sleep") << std::to_string(m_sleepAdjustMethod.count())
                      << std::string("seconds."));
        std::this_thread::sleep_for(m_sleepAdjustMethod);
        setSleepAdjustMethod(std::chrono::seconds(0));
    }
    else
    {
        LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("m_sleepAdjustMethod is zero."));
    }

    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("Set the promise value."));
    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

ara::core::Future<aubist::com_app::OutputCalibrate> radarImp::Calibrate(const aubist::com_app::types::calibConfig,
                                                                        const aubist::com_app::types::FusionVariant)
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("radarImp::methodExecuteCalibrate"));
    aubist::com_app::OutputCalibrate output;

    // Increment the counter.
    m_calibrate_count++;

    if ((m_calibrate_count % 8) == 0)
    {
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

ara::core::Future<aubist::com_app::OutputSegment> radarImp::Segment(
    const aubist::com_app::types::RadarObjects target_object)
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("radarImp::methodExecuteSegment"));
    aubist::com_app::OutputSegment output;
    int threshold = 1367;

    // Whether to use TP.
    if (target_object.active == true)
    {
        threshold += 8;
    }

    // SOMEIP Test TP Method
    for (auto j = 0; j < threshold; j++)
    {
        output.effective_object.objectVector.push_back(static_cast<uint8_t>(j % 0x100));
    }
    output.effective_object.active = true;

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputSegment> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

ara::core::Future<aubist::com_app::OutputAdjust2> radarImp::Adjust2(
    const aubist::com_app::types::Position target_position)
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("radarImp::methodExecuteAdjust2"));
    struct aubist::com_app::OutputAdjust2 output;

    AdjustSub(output, target_position, ADJUST2_MSG_SIZE);

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust2> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

RadarActivity::RadarActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "radar's RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    ara::com::InstanceIdentifier l_instance("SOMEIP:19");
    m_skeleton.reset(new radarImp(l_instance));

    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("object address") << this);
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

void RadarActivity::send_event()
{
    static uint8_t i = 0;

    auto pb_allocation_result = m_skeleton->parkingBrakeEvent.Allocate();
    if (!pb_allocation_result)
    {
        LOG_AND_FLUSH(m_pLogger->LogError(),
                      << "parkingBrakeEvent allocation failed with error: " << pb_allocation_result.Error());
        control_channel->send_message(radar::TestCommand::EXIT); // exit the tests
    }
    else
    {
        auto l_sampleParkingBrake    = std::move(pb_allocation_result).Value();
        l_sampleParkingBrake->active = true;
        l_sampleParkingBrake->objectVector.push_back(
            static_cast<unsigned char>(static_cast<unsigned char>(255) - static_cast<unsigned char>(i)));

        // send sample
        auto send_result = m_skeleton->parkingBrakeEvent.Send(std::move(l_sampleParkingBrake));
        if (send_result)
        {
            LOG_AND_FLUSH(m_pLogger->LogDebug(), << "parkingBrakeEvent sent");
        }
        else
        {
            LOG_AND_FLUSH(m_pLogger->LogError(), << "parkingBrakeEvent.Send failed with error: " << send_result.Error());
        }
        i++;
        control_channel->send_message(radar::TestCommand::SEND_PARKING_BRAKE_EVENT);
    }
}

void RadarActivity::init()
{
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("enter init()"));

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

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);

    control_channel->send_message(radar::TestCommand::START); // start the tests
}

void RadarActivity::deinit()
{
    LOG_AND_FLUSH(
        m_pLogger->LogInfo(), << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()"));

    // StopOfferService
    m_skeleton->StopOfferService();

    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(radar::TestCommand::EXIT); // stop the tests
}

void RadarActivity::act()
{
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("radar"));

    static uint8_t i = 0;
    char msg;
    control_channel->get_message(&msg, sizeof msg);

    switch (static_cast<radar::TestCommand>(msg))
    {
    case radar::TestCommand::EXIT:
    {
        quit = true;
        return;
    }
    case radar::TestCommand::SEND_OFFER:
    {
        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "SEND_OFFER");
        // std::this_thread::sleep_for(std::chrono::milliseconds(200));
        control_channel->send_message(radar::TestCommand::SEND_OFFER);
        // Offering Service.
        m_skeleton->OfferService();
        break;
    }
    case radar::TestCommand::SEND_PARKING_BRAKE_EVENT:
    {
        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "SEND_EVENT");
        send_event();
        break;
    }
    case radar::TestCommand::WAIT_SEND_PARKING_BRAKE_EVENT:
    {
        // wait for linkdown(2s).
        std::this_thread::sleep_for(std::chrono::seconds(2));
        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "SEND_EVENT");
        send_event();
        break;
    }
    case radar::TestCommand::SEND_UPDATE_RATE:
    {
        m_update_rate = i * 1000;
        m_skeleton->UpdateRate.Update(m_update_rate);
        control_channel->send_message(radar::TestCommand::SEND_UPDATE_RATE);
        break;
    }
    case radar::TestCommand::WAIT_ADJUST_RESPONSE:
    {
        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "WAIT_ADJUST_RESPONSE");
        // set to delay the Adjust Method response.
        (dynamic_cast<radarImp*>(m_skeleton.get()))->setSleepAdjustMethod(std::chrono::seconds(2));
        break;
    }
    case radar::TestCommand::WAIT_ADJUST_RESPONSE_TTL:
    {
        LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << "WAIT_ADJUST_RESPONSE_TTL");
        // set to delay the Adjust Method response.
        (dynamic_cast<radarImp*>(m_skeleton.get()))->setSleepAdjustMethod(std::chrono::seconds(2));
        break;
    }
    default:
    {
        LOG_AND_FLUSH(m_pLogger->LogError(), << "Unknown command received from peer");
        break;
    }
    }

    i++;
}
} // namespace radar
