//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/core/future.h"

#include "radar_activity.h"

#include <stdint.h>
#include <cstdlib>
#include <cstring>
#include "client_sock_utils.h"

static std::unique_ptr<sock_utils::ClientSock> control_channel;

namespace radar {
void radarImp::FireAndForget(const aubist::com_app::types::Position)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str()
                         << std::string("radarImp::FireAndForget");
}

ara::core::Future<aubist::com_app::OutputAdjust> radarImp::Adjust(const aubist::com_app::types::Position target_position){
    m_pLogger->LogDebug() << m_logPrefix.c_str()
                         << std::string("radarImp::methodExecuteAdjust");
    struct aubist::com_app::OutputAdjust output;

    // Increment the counter.
    m_adjust_count++;

    // Show the target position.

    // Introduce a delay.
    if ((m_adjust_count % 7) == 0) {
        // Sleep for 10 secs.
        std::this_thread::sleep_for(std::chrono::seconds(10));

        // Adjusting position took too long, set success to false & deviate the effective position.
        output.effective_position.x = target_position.x + m_ud_0_100(m_rand_eng);
        output.effective_position.y = target_position.y + m_ud_0_100(m_rand_eng);
        output.effective_position.z = target_position.z + m_ud_0_100(m_rand_eng);

        output.success = false;
    } else {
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
    m_pLogger->LogDebug() << m_logPrefix.c_str()
                         << std::string("radarImp::methodExecuteCalibrate");
    aubist::com_app::OutputCalibrate output;

    // Increment the counter.
    m_calibrate_count++;

    // Introduce a delay.
    if ((m_calibrate_count % 8) == 0) {
        // Sleep for 10 secs.
        std::this_thread::sleep_for(std::chrono::seconds(10));

        // Calibration took too long, set result to false.
        output.result = false;
    } else {
        // Calibration was successful, set result to true.
        output.result = true;
    }

    // Set the promise value or raise the exception in case calibration went wrong.
    ara::core::Promise<aubist::com_app::OutputCalibrate> promise;
    promise.set_value(std::move(output));

    return promise.get_future();
}

RadarActivity::RadarActivity(ara::core::String logPrefix) :
     m_logPrefix(logPrefix) {
	ara::com::InstanceIdentifier l_instance("SOMEIP:19");
    m_skeleton.reset(new radarImp(l_instance));

    // ara::com::InstanceIdentifier l_instance2("SOMEIP:18");
    // m_skeleton2.reset(new radarImp2(l_instance2));

    m_pLogger->LogDebug() << m_logPrefix.c_str()
                         << std::string("object address")
                         << this;
}

RadarActivity::~RadarActivity() {
    m_skeleton.reset(nullptr);
    // m_skeleton2.reset(nullptr);
}

ara::core::Future<std::uint32_t> RadarActivity::getUpdateRate() {
    m_update_rate = 0x00112233;//m_ud_0_100(m_rand_eng);

    ara::core::Promise<std::uint32_t> promise;
    promise.set_value(std::move(m_update_rate));
    return promise.get_future();
}

ara::core::Future<std::uint16_t> RadarActivity::getRearObjectDistance() {
    std::uint16_t distance = 0x0011;//m_ud_0_50(m_rand_eng);

    ara::core::Promise<std::uint16_t> promise;
    promise.set_value(std::move(distance));
    return promise.get_future();
}

ara::core::Future<std::uint32_t> RadarActivity::setUpdateRate(std::uint32_t field) {
    m_update_rate = field;

    ara::core::Promise<std::uint32_t> promise;
    promise.set_value(std::move(field));
    return promise.get_future();
}

ara::core::Future<std::uint16_t> RadarActivity::setObjectDetectionLimit(std::uint16_t field) {
    m_object_limit = field;

    ara::core::Promise<std::uint16_t> promise;
    promise.set_value(std::move(field));
    return promise.get_future();
}

void RadarActivity::init() {
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("enter init()");
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);

    control_channel->send_message(radar::TestCommand::START);
}

void RadarActivity::deinit() {
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                         << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_skeleton->StopOfferService();
    // m_skeleton2->StopOfferService();
    std::this_thread::sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(radar::TestCommand::EXIT);
    
}

  void RadarActivity::act() {
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("radar");

    char msg;
    static uint8_t i = 0;
    int rv = control_channel->get_message_timeout(&msg, 1, 16);
    if(rv == -1)
    {
        std::this_thread::yield();
        return;
    }
    else if (rv < -1)
    {
        control_channel->send_message(TestCommand::EXIT); // EXIT is also used for errors
        return;
    }

    switch(static_cast<radar::TestCommand>(msg))
    {
    case TestCommand::SEND_OFFER:
    {
        control_channel->send_message(radar::TestCommand::SEND_OFFER);
        // Init cached version of the Update Rate field.
        this->m_update_rate = 0;

        // Register Field Getters.
        m_skeleton->UpdateRate.RegisterGetHandler([this]()
                                                  { return this->getUpdateRate(); });

        // m_skeleton2->UpdateRate.RegisterGetHandler([this]()
        //                                { return this->getUpdateRate(); });

        m_skeleton->RearObjectDistance.RegisterGetHandler([this]()
                                                          { return this->getRearObjectDistance(); });

        // Register Field Setters.
        m_skeleton->UpdateRate.RegisterSetHandler([this](const std::uint32_t& val)
                                                  { return this->setUpdateRate(val); });

        // m_skeleton2->UpdateRate.RegisterSetHandler([this](const std::uint32_t& val)
        //                                { return this->setUpdateRate(val); });

        m_skeleton->ObjectDetectionLimit.RegisterSetHandler([this](const std::uint16_t& val)
                                                            { return this->setObjectDetectionLimit(val); });

        // Initialize Fields Values before Offering Service.
        m_skeleton->UpdateRate.Update(0);
        m_skeleton->FrontObjectDistance.Update(0);
        m_skeleton->RearObjectDistance.Update(0);
        m_skeleton->ObjectDetectionLimit.Update(0);

        // Offering Service.
        m_skeleton->OfferService();
        // m_skeleton2->OfferService();
    }
    break;
    case TestCommand::SEND_STOP_OFFER:
    {
        control_channel->send_message(TestCommand::SEND_STOP_OFFER);
        m_skeleton->StopOfferService();
    }
    break;
    case TestCommand::SEND_BRAKE_EVENT:
    {
        control_channel->send_message(TestCommand::SEND_BRAKE_EVENT);
        auto allocation_result = m_skeleton->brakeEvent.Allocate();
        if (!allocation_result) {
            m_pLogger->LogError() << m_logPrefix.c_str() << "brakeEvent allocation failed with error: " << allocation_result.Error();
        } else
        {
            auto l_sampleRadar = std::move(allocation_result).Value();
            m_pLogger->LogError() << m_logPrefix.c_str()
                                      << "LOG 1 @@@@@@@@@@@@@@@@ ";
            // write data
            l_sampleRadar->active = true;
            l_sampleRadar->objectVector.push_back(0x10);
            l_sampleRadar->objectVector.push_back(0x20);
            l_sampleRadar->objectVector.push_back(0x30);
            l_sampleRadar->objectVector.push_back(0x40);
            l_sampleRadar->objectVector.push_back(i);
            m_pLogger->LogError() << m_logPrefix.c_str()
                                      << "LOG 2 @@@@@@@@@@@@@@@@ ";
            // send sample
            auto send_result = m_skeleton->brakeEvent.Send(std::move(l_sampleRadar));
            m_pLogger->LogError() << m_logPrefix.c_str()
                                      << "LOG 3 @@@@@@@@@@@@@@@@ ";
            if (send_result)
            {
                m_pLogger->LogInfo() << m_logPrefix.c_str() << "brakeEvent sent";
            }
            else
            {
                m_pLogger->LogError() << m_logPrefix.c_str()
                                      << "brakeEvent.Send failed with error: " << send_result.Error();
            }
            i++;
        }
    }
    break;
    case TestCommand::SEND_PARKING_BRAKE_EVENT:
    {
        control_channel->send_message(TestCommand::SEND_PARKING_BRAKE_EVENT);
        auto pb_allocation_result = m_skeleton->parkingBrakeEvent.Allocate();
        if (!pb_allocation_result) {
            m_pLogger->LogError() << "parkingBrakeEvent allocation failed with error: " << pb_allocation_result.Error();
        } else {
            auto l_sampleParkingBrake = std::move(pb_allocation_result).Value();
            l_sampleParkingBrake->active = true;
            l_sampleParkingBrake->objectVector.push_back(
                static_cast<unsigned char>(static_cast<unsigned char>(255) - static_cast<unsigned char>(i)));

            // send sample
            auto send_result = m_skeleton->parkingBrakeEvent.Send(std::move(l_sampleParkingBrake));
            if (send_result) {
                m_pLogger->LogInfo() << "parkingBrakeEvent sent";
            } else {
                m_pLogger->LogError() << "parkingBrakeEvent.Send failed with error: " << send_result.Error();
            }
            i++;
        }
    }
    break;
    case TestCommand::SEND_UPDATE_RATE:
    {
        control_channel->send_message(TestCommand::SEND_UPDATE_RATE);
        // Update Field Value and send notification.
        m_update_rate = i*1000;
        m_skeleton->UpdateRate.Update(m_update_rate);
        i++;
    }
    break;
    case TestCommand::SEND_FRONT_OBJECT_DISTANCE:
    {
        control_channel->send_message(TestCommand::SEND_FRONT_OBJECT_DISTANCE);
        std::uint16_t distance = m_ud_0_50(m_rand_eng);
        if (distance < m_object_limit) {
            m_skeleton->FrontObjectDistance.Update(distance);
        } else {
            m_skeleton->FrontObjectDistance.Update(-1);
        }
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
}  // namespace radar

