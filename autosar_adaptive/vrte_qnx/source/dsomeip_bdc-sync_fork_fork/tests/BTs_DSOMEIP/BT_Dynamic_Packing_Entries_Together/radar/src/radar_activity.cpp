//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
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

namespace radar
{

using std::this_thread::sleep_for;

radarImp::~radarImp()
{
    m_finished = true;
    if (m_worker.joinable())
    {
        m_worker.join();
    }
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

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    // Init cached version of the Update Rate field.
    this->m_update_rate = 0;
    control_channel     = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);
    // Initialize Fields Values before Offering Service.
    m_skeleton->UpdateRate.Update(0);
    control_channel->send_message(TestCommand::START);
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    control_channel->send_message(TestCommand::EXIT);
    sleep_for(std::chrono::milliseconds(32));
    // StopOfferService
    m_skeleton->StopOfferService();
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
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar waiting for command");

    char msg;
    int rv = control_channel->get_message(&msg, 1);
    if (rv == -1)
    {
        control_channel->send_message(TestCommand::EXIT); // EXIT is also used for errors
        return;
    }
    static uint8_t i = 0;

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT:
    {
        quit = true;
        break;
    }
    case TestCommand::SEND_OFFER:
    {
        control_channel->send_message(TestCommand::SEND_OFFER);
        m_skeleton->OfferService();
        break;
    }
    case TestCommand::SEND_BRAKE_EVENT:
    {
        control_channel->send_message(TestCommand::SEND_BRAKE_EVENT);
        auto allocation_result = m_skeleton->brakeEvent.Allocate();
        if (!allocation_result)
        {
            m_pLogger->LogError() << m_logPrefix.c_str()
                                  << "brakeEvent allocation failed with error: " << allocation_result.Error();
        }
        else
        {
            auto l_sampleRadar = std::move(allocation_result).Value();

            // write data
            l_sampleRadar->active = true;
            l_sampleRadar->objectVector.push_back(0x10);
            l_sampleRadar->objectVector.push_back(0x20);
            l_sampleRadar->objectVector.push_back(0x30);
            l_sampleRadar->objectVector.push_back(0x40);
            l_sampleRadar->objectVector.push_back(i);

            // send sample
            auto send_result = m_skeleton->brakeEvent.Send(std::move(l_sampleRadar));
            if (send_result)
            {
                m_pLogger->LogDebug() << m_logPrefix.c_str() << "brakeEvent sent";
            }
            else
            {
                m_pLogger->LogError() << m_logPrefix.c_str()
                                      << "brakeEvent.Send failed with error: " << send_result.Error();
            }
            i++;
        }
        break;
    }
    case TestCommand::SEND_UPDATE_RATE:
    {
        m_update_rate = i * 1000;
        m_skeleton->UpdateRate.Update(m_update_rate);
        control_channel->send_message(TestCommand::SEND_UPDATE_RATE);
        break;
    }
    default:
    {
        m_pLogger->LogError() << m_logPrefix << "Invalid control channel command";
        control_channel->send_message(TestCommand::EXIT);
        break;
    }
    }

    flush();
}
} // namespace radar
