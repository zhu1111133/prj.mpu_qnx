#include "ara/core/future.h"
#include "client_sock_utils.h"
#include "radar_activity.h"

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


void RadarActivity::init()
{
    control_channel = std::make_unique<sock_utils::ClientSock>( "192.168.111.11", 31338 );
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    control_channel->send_message(TestCommand::START);
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_skeleton->StopOfferService();
    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(TestCommand::EXIT);
}

void RadarActivity::act() {
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("radar waiting for command");

    char msg;
    int rv = control_channel->get_message(&msg, 1);
    if(rv == -1)
    {
        sleep_for(std::chrono::milliseconds(16));
        return;
    }
    static uint8_t i = 0;

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT:
    {
        quit = true;
        return;
    }
    case TestCommand::SEND_BRAKE_EVENT:
    {
        control_channel->send_message(TestCommand::SEND_BRAKE_EVENT);
        auto allocation_result = m_skeleton->brakeEvent.Allocate();
        if (!allocation_result) {
            m_pLogger->LogError() << m_logPrefix.c_str() << "brakeEvent allocation failed with error: " << allocation_result.Error();
        } else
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
                m_pLogger->LogInfo() << m_logPrefix.c_str() << "brakeEvent sent";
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
        break;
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
    (m_pLogger->LogError()).Flush();
    ara::log::Sync();
}
}  // namespace radar
