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
#include "ara/log/sync.h"

using std::this_thread::sleep_for;

namespace radar
{

radarImp::~radarImp()
{
    m_finished = true;
    if (m_worker.joinable())
    {
        m_worker.join();
    }
}

radarImp2::~radarImp2()
{
    m_finished = true;
    if (m_worker.joinable())
    {
        m_worker.join();
    }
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
    sleep_for(std::chrono::milliseconds(500));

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
    sleep_for(std::chrono::milliseconds(500));

    // Set the promise value.
    ara::core::Promise<aubist::com_app::OutputAdjust2> promise;
    promise.set_value(std::move(output));
    return promise.get_future();
}

RadarActivity::RadarActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix)
{
    ara::com::InstanceIdentifier l_instance("SOMEIP:19");
    m_skeleton.reset(new radarImp(l_instance));

    ara::com::InstanceIdentifier l_instance2("SOMEIP:17");
    m_skeleton2.reset(new radarImp(l_instance2));

    ara::com::InstanceIdentifier l_instance3("SOMEIP:18");
    m_skeleton3.reset(new radarImp2(l_instance3));

    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

RadarActivity::~RadarActivity()
{
    m_skeleton.reset(nullptr);
    m_skeleton2.reset(nullptr);
    m_skeleton3.reset(nullptr);
}

ara::core::Future<std::uint32_t> RadarActivity::getUpdateRate()
{
    m_update_rate = 0x00112233; // m_ud_0_100(m_rand_eng);
    sleep_for(std::chrono::milliseconds(500));
    ara::core::Promise<std::uint32_t> promise;
    promise.set_value(std::move(m_update_rate));
    return promise.get_future();
}

ara::core::Future<std::uint32_t> RadarActivity::setUpdateRate(std::uint32_t field)
{
    m_update_rate = field;

    ara::core::Promise<std::uint32_t> promise;
    promise.set_value(std::move(field));
    return promise.get_future();
}

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    // Init cached version of the Update Rate field.
    this->m_update_rate = 0;

    // Register Field Getters and Field Setters.
    m_skeleton->UpdateRate.RegisterGetHandler([this]() { return this->getUpdateRate(); });
    m_skeleton->UpdateRate.RegisterSetHandler([this](const std::uint32_t& val) { return this->setUpdateRate(val); });

    m_skeleton2->UpdateRate.RegisterGetHandler([this]() { return this->getUpdateRate(); });
    m_skeleton2->UpdateRate.RegisterSetHandler([this](const std::uint32_t& val) { return this->setUpdateRate(val); });
    
    m_skeleton3->UpdateRate.RegisterGetHandler([this]() { return this->getUpdateRate(); });
    m_skeleton3->UpdateRate.RegisterSetHandler([this](const std::uint32_t& val) { return this->setUpdateRate(val); });

    // Initialize Fields Values before Offering Service.
    m_skeleton->UpdateRate.Update(0);
    m_skeleton2->UpdateRate.Update(0);
    m_skeleton3->UpdateRate.Update(0);

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);
    control_channel->send_message(radar::TestCommand::START); // start the tests
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(radar::TestCommand::EXIT); // stop the tests
}

void RadarActivity::flush()
{
    (m_pLogger->LogError()).Flush();
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    ara::log::Sync();
}

void RadarActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix << "radar waiting for control channel";

    char msg;
    int rv            = control_channel->get_message(&msg, 1);
    if (rv == -1)
    {
        quit = true;
    }
    else if (rv < -1)
    {
        control_channel->send_message(TestCommand::EXIT); // EXIT is also used for errors
        return;
    }

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::SEND_OFFER_19:
    {
        m_skeleton->OfferService();
        control_channel->send_message(TestCommand::SEND_OFFER_19);
        break;
    }
    case TestCommand::SEND_OFFER_18:
    {
        m_skeleton3->OfferService();
        control_channel->send_message(TestCommand::SEND_OFFER_18);
        break;
    }
    case TestCommand::SEND_OFFER_17:
    {
        m_skeleton2->OfferService();
        control_channel->send_message(TestCommand::SEND_OFFER_17);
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
}
} // namespace radar
