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

#include <ara/log/sync.h>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <stdint.h>
#include <utility>

namespace radar
{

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

radarImp::~radarImp()
{
    if (m_worker.joinable())
    {
        m_worker.join();
    }
    m_finished = true;
}

radarImp2::~radarImp2()
{
    if (m_worker.joinable())
    {
        m_worker.join();
    }
    m_finished2 = true;
}

RadarActivity::RadarActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix)
{
    ara::com::InstanceIdentifier l_instance("SOMEIP:19");
    m_skeleton = std::make_unique<radarImp>(l_instance);

    ara::com::InstanceIdentifier l_instance2("SOMEIP:18");
    m_skeleton2 = std::make_unique<radarImp2>(l_instance2);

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

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);

    // Init cached version of the Update Rate field.
    this->m_update_rate = 0;

    // Register Field Getters.
    m_skeleton->UpdateRate.RegisterGetHandler([this]() { return this->getUpdateRate(); });

    m_skeleton2->UpdateRate.RegisterGetHandler([this]() { return this->getUpdateRate(); });

    m_skeleton->RearObjectDistance.RegisterGetHandler([this]() { return this->getRearObjectDistance(); });

    // Initialize Fields Values before Offering Service.
    m_skeleton->UpdateRate.Update(0);
    m_skeleton->RearObjectDistance.Update(0);
    m_skeleton2->UpdateRate.Update(0);

    control_channel->send_message(TestCommand::START);
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_skeleton->StopOfferService();
    m_skeleton2->StopOfferService();
    std::this_thread::sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(TestCommand::EXIT);
}

void RadarActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogError()).Flush();
    ara::log::Sync();
}

void RadarActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar");

    char msg;
    static uint16_t i = 0U;
    static uint16_t j = 0U;
    int rv            = control_channel->get_message(&msg, 1);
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

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::UPDATE_RATE_19:
    {
        control_channel->send_message(TestCommand::UPDATE_RATE_19);
        // Update Field Value and send notification.
        ++i;
        m_update_rate = i * 1000U;
        m_skeleton->UpdateRate.Update(m_update_rate);
        break;
    }
    case TestCommand::UPDATE_RATE_18:
    {
        control_channel->send_message(TestCommand::UPDATE_RATE_18);
        // Update Field Value and send notification.
        ++j;
        m_update_rate = j * 1000U;
        m_skeleton->UpdateRate.Update(m_update_rate);
        break;
    }
    case TestCommand::SEND_REAR_OBJECT_DISTANCE:
    {
        control_channel->send_message(TestCommand::SEND_REAR_OBJECT_DISTANCE);
        std::uint16_t distance = m_ud_0_50(m_rand_eng);
        if (distance < m_object_limit)
        {
            m_skeleton->RearObjectDistance.Update(distance);
        }
        else
        {
            m_skeleton->RearObjectDistance.Update(-1);
        }
        break;
    }
    case TestCommand::OFFER_SERVICE_19:
    {
        control_channel->send_message(TestCommand::OFFER_SERVICE_19);
        m_skeleton->OfferService();
        break;
    }
    case TestCommand::OFFER_SERVICE_18:
    {
        control_channel->send_message(TestCommand::OFFER_SERVICE_18);
        m_skeleton2->OfferService();
        break;
    }
    case TestCommand::EXIT:
    {
        quit = true;
        break;
    }
    default:
    {
        m_pLogger->LogError() << "unsupported control channel command";
        control_channel->send_message(TestCommand::EXIT);
        break;
    }
    }
    flushLogger();
}
} // namespace radar
