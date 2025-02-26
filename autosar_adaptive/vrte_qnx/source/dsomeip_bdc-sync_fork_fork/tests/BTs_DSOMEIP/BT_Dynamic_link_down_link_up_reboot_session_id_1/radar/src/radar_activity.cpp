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

#include <cstdlib>
#include <cstring>
#include <stdint.h>

using std::this_thread::sleep_for;
namespace radar
{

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

    // Register Field Getters.
    m_skeleton->UpdateRate.RegisterGetHandler([this]() { return this->getUpdateRate(); });

    // Register Field Setters.
    m_skeleton->UpdateRate.RegisterSetHandler([this](const std::uint32_t& val) { return this->setUpdateRate(val); });

    // Initialize Fields Values before Offering Service.
    m_skeleton->UpdateRate.Update(0);
    m_skeleton->FrontObjectDistance.Update(0);

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);

    control_channel->send_message(radar::TestCommand::START); // start the tests
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_skeleton->StopOfferService();

    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(radar::TestCommand::EXIT); // stop the tests
}

void RadarActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
    ara::log::Sync();
}

void RadarActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar");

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
        control_channel->send_message(radar::TestCommand::SEND_OFFER);
        // This sleep is used to give python time to link down
        std::this_thread::sleep_for(std::chrono::milliseconds(800));
        // Offering Service.
        m_skeleton->OfferService();
        break;
    }
    case radar::TestCommand::SEND_STOP_OFFER:
    {
        // Stop offering Service.
        m_skeleton->StopOfferService();
        control_channel->send_message(radar::TestCommand::SEND_STOP_OFFER);
        break;
    }
    case radar::TestCommand::SEND_PARKING_BRAKE_EVENT:
    {
        auto pb_allocation_result = m_skeleton->parkingBrakeEvent.Allocate();
        if (!pb_allocation_result)
        {
            m_pLogger->LogError() << "parkingBrakeEvent allocation failed with error: " << pb_allocation_result.Error();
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
                m_pLogger->LogDebug() << "parkingBrakeEvent sent";
            }
            else
            {
                m_pLogger->LogError() << "parkingBrakeEvent.Send failed with error: " << send_result.Error();
            }
            i++;
            control_channel->send_message(radar::TestCommand::SEND_PARKING_BRAKE_EVENT);
        }
        break;
    }
    case radar::TestCommand::SEND_UPDATE_RATE:
    {
        m_update_rate = i * 1000;
        m_skeleton->UpdateRate.Update(m_update_rate);
        control_channel->send_message(radar::TestCommand::SEND_UPDATE_RATE);
        break;
    }
    default:
    {
        m_pLogger->LogError() << "Unknown command received from peer";
        break;
    }
    }

    i++;
    flushLogger(); // flush the logger on used levels
}
} // namespace radar
