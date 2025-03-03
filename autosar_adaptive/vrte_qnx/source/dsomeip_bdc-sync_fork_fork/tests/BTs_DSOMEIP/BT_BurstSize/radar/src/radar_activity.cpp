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
#include "ara/log/sync.h"

#include <cstdlib>
#include <cstring>
#include <stdint.h>

using namespace std::chrono_literals;

#define LOG_AND_FLUSH(log_obj, args) \
    {                                \
        log_obj args;                \
        log_obj.Flush();             \
        ara::log::Sync();            \
    }

namespace radar
{
const int TP_MSG_SIZE = 8192;

void radarImp::FireAndForget(const aubist::com_app::types::Position)
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("radarImp::FireAndForget"));
}

ara::core::Future<aubist::com_app::OutputAdjust> radarImp::Adjust(const aubist::com_app::types::Position target_position)
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("radarImp::methodExecuteAdjust"));
    struct aubist::com_app::OutputAdjust output;

    AdjustSub(output, target_position, TP_MSG_SIZE);

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

ara::core::Future<aubist::com_app::OutputAdjustBurstSize1> radarImp::AdjustBurstSize1(
    const aubist::com_app::types::Position target_position)
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("radarImp::methodExecuteAdjustBurstSize1"));
    struct aubist::com_app::OutputAdjustBurstSize1 output;

    AdjustSub(output, target_position, TP_MSG_SIZE);

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjustBurstSize1> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

ara::core::Future<aubist::com_app::OutputAdjustBurstSize2> radarImp::AdjustBurstSize2(
    const aubist::com_app::types::Position target_position)
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("radarImp::methodExecuteAdjustBurstSize2"));
    struct aubist::com_app::OutputAdjustBurstSize2 output;

    AdjustSub(output, target_position, TP_MSG_SIZE);

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjustBurstSize2> promise;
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

    AdjustSub(output, target_position, 1000);

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust2> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

ara::core::Future<aubist::com_app::OutputAdjust2BurstSize1> radarImp::Adjust2BurstSize1(
    const aubist::com_app::types::Position target_position)
{
    LOG_AND_FLUSH(
        m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("radarImp::methodExecuteAdjust2BurstSize1"));
    struct aubist::com_app::OutputAdjust2BurstSize1 output;

    AdjustSub(output, target_position, 1000);

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust2BurstSize1> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

ara::core::Future<aubist::com_app::OutputAdjust2BurstSize2> radarImp::Adjust2BurstSize2(
    const aubist::com_app::types::Position target_position)
{
    LOG_AND_FLUSH(
        m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("radarImp::methodExecuteAdjust2BurstSize2"));
    struct aubist::com_app::OutputAdjust2BurstSize2 output;

    AdjustSub(output, target_position, 1000);

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust2BurstSize2> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

RadarActivity::RadarActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix)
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

void RadarActivity::init()
{
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("enter init()"));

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
}

void RadarActivity::deinit()
{
    LOG_AND_FLUSH(
        m_pLogger->LogInfo(), << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()"));

    // StopOfferService
    m_skeleton->StopOfferService();
    std::this_thread::sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(TestCommand::EXIT);
}

void RadarActivity::act()
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("START ACT"));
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
        m_skeleton->OfferService();
        control_channel->send_message(TestCommand::SEND_OFFER);
        LOG_AND_FLUSH(m_pLogger->LogDebug(),
                      << m_logPrefix.c_str() << std::string("SEND_OFFER was sent on Control_channel"));
    }
    break;
    case TestCommand::SEND_BRAKE_EVENT:
    {
        // Update Field Value and send notification.

        auto allocation_result = m_skeleton->brakeEvent.Allocate();
        if (!allocation_result)
        {
            LOG_AND_FLUSH(m_pLogger->LogError(),
                          << m_logPrefix.c_str()
                          << "brakeEvent allocation failed with error: " << allocation_result.Error());
        }
        else
        {
            auto l_sampleRadar    = std::move(allocation_result).Value();
            l_sampleRadar->active = true;

            for (auto j = 0; j < 1000; j++)
            {
                l_sampleRadar->objectVector.push_back(static_cast<uint8_t>(j % 0x100));
            }
            // send sample
            auto send_result = m_skeleton->brakeEvent.Send(std::move(l_sampleRadar));
            if (!send_result.HasValue())
            {
                LOG_AND_FLUSH(m_pLogger->LogError(),
                              << m_logPrefix.c_str() << "brakeEvent.Send failed with error: " << send_result.Error());
            }
        }

        control_channel->send_message(TestCommand::SEND_BRAKE_EVENT);
        LOG_AND_FLUSH(m_pLogger->LogDebug(),
                      << m_logPrefix.c_str() << std::string("SEND_BRAKE_EVENT was sent on Control_channel"));
    }
    break;
    case TestCommand::SEND_BRAKE_EVENT_BURST_SIZE_1:
    {
        // Update Field Value and send notification.

        auto allocation_result = m_skeleton->brakeEventBurstSize1.Allocate();
        if (!allocation_result)
        {
            LOG_AND_FLUSH(m_pLogger->LogError(),
                          << m_logPrefix.c_str()
                          << "brakeEventBurstSize1 allocation failed with error: " << allocation_result.Error());
        }
        else
        {
            auto l_sampleRadar    = std::move(allocation_result).Value();
            l_sampleRadar->active = true;

            for (auto j = 0; j < 1000; j++)
            {
                l_sampleRadar->objectVector.push_back(static_cast<uint8_t>(j % 0x100));
            }
            // send sample
            auto send_result = m_skeleton->brakeEventBurstSize1.Send(std::move(l_sampleRadar));
            if (!send_result.HasValue())
            {
                LOG_AND_FLUSH(m_pLogger->LogError(),
                              << m_logPrefix.c_str()
                              << "brakeEventBurstSize1.Send failed with error: " << send_result.Error());
            }
        }

        control_channel->send_message(TestCommand::SEND_BRAKE_EVENT_BURST_SIZE_1);
        LOG_AND_FLUSH(m_pLogger->LogDebug(),
                      << m_logPrefix.c_str()
                      << std::string("SEND_BRAKE_EVENT_BURST_SIZE_1 was sent on Control_channel"));
    }
    break;
    case TestCommand::SEND_BRAKE_EVENT_BURST_SIZE_2:
    {
        // Update Field Value and send notification.

        auto allocation_result = m_skeleton->brakeEventBurstSize2.Allocate();
        if (!allocation_result)
        {
            LOG_AND_FLUSH(m_pLogger->LogError(),
                          << m_logPrefix.c_str()
                          << "brakeEventBurstSize2 allocation failed with error: " << allocation_result.Error());
        }
        else
        {
            auto l_sampleRadar    = std::move(allocation_result).Value();
            l_sampleRadar->active = true;

            for (auto j = 0; j < 1000; j++)
            {
                l_sampleRadar->objectVector.push_back(static_cast<uint8_t>(j % 0x100));
            }
            // send sample
            auto send_result = m_skeleton->brakeEventBurstSize2.Send(std::move(l_sampleRadar));
            if (!send_result.HasValue())
            {
                LOG_AND_FLUSH(m_pLogger->LogError(),
                              << m_logPrefix.c_str()
                              << "brakeEventBurstSize2.Send failed with error: " << send_result.Error());
            }
        }

        control_channel->send_message(TestCommand::SEND_BRAKE_EVENT_BURST_SIZE_2);
        LOG_AND_FLUSH(m_pLogger->LogDebug(),
                      << m_logPrefix.c_str()
                      << std::string("SEND_BRAKE_EVENT_BURST_SIZE_2 was sent on Control_channel"));
    }
    break;
    default:
    {
        LOG_AND_FLUSH(m_pLogger->LogWarn(), << m_logPrefix.c_str() << "Wrong state received");
    }
    break;
    }
}
} // namespace radar
