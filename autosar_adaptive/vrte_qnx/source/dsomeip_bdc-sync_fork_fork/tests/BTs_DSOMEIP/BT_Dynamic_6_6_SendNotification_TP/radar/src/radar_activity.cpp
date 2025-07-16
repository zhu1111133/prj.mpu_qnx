#include "radar_activity.h"

#include "ara/core/future.h"

#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <thread>

namespace radar
{

constexpr int TP_MSG_SIZE = 10240;
using std::this_thread::sleep_for;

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
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);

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

void RadarActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogError()).Flush();
    ara::log::Sync();
}

void RadarActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar waiting for command");

    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16);
    if (rv == -1)
    {
        sleep_for(std::chrono::milliseconds(16));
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
        // Offering Service.
        control_channel->send_message(TestCommand::SEND_OFFER);
        m_skeleton->OfferService();
    }
    break;
    case TestCommand::SEND_TP:
    {
        control_channel->send_message(TestCommand::SEND_TP);
        static uint8_t i = 0;
        // allocate sample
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
            if (i % 5 == 0)
            {
                l_sampleRadar->active = true;
            }
            l_sampleRadar->objectVector.push_back(0x10);
            l_sampleRadar->objectVector.push_back(0x20);
            l_sampleRadar->objectVector.push_back(0x30);
            l_sampleRadar->objectVector.push_back(0x40);
            l_sampleRadar->objectVector.push_back(i);

            // SOMEIP Test TP Event
            // std::this_thread::sleep_for(std::chrono::seconds(5));

            for (auto j = 0; j < TP_MSG_SIZE; j++)
            {
                l_sampleRadar->objectVector.push_back((uint8_t)(j % 0x100));
            }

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
        }
        i++;
    }
    break;
    case TestCommand::EXIT:
        quit = true;
        break;
    default:
        m_pLogger->LogError() << m_logPrefix << "Unknown control channel command";
        break;
    }

    flushLogger();
}
} // namespace radar
