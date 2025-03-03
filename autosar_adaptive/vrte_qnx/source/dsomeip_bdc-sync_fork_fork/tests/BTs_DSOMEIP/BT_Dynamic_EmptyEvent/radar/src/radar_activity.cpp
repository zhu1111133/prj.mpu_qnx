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

ara::core::Future<aubist::com_app::types::EmptyStruct> RadarActivity::getEmptyField()
{
    ara::core::Promise<aubist::com_app::types::EmptyStruct> promise = {};
    return promise.get_future();
}

ara::core::Future<aubist::com_app::types::EmptyStruct> RadarActivity::setEmptyField(aubist::com_app::types::EmptyStruct field)
{
    ara::core::Promise<aubist::com_app::types::EmptyStruct> promise;
    promise.set_value(std::move(field));
    return promise.get_future();
}

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.11", 31338);

    // Register Field Getters.
    m_skeleton->emptyField.RegisterGetHandler([this]() { return this->getEmptyField(); });

    m_skeleton->emptyField.RegisterSetHandler(
        [this](const aubist::com_app::types::EmptyStruct& val) { return this->setEmptyField(val); });

    m_skeleton->emptyField.Update({});

    control_channel->send_message(radar::TestCommand::START); // start the tests

    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("exit init()");
}

void RadarActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_skeleton->StopOfferService();

    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(radar::TestCommand::EXIT);
}

void RadarActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar waiting for command");

    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16);
    if (rv == -1)
    {
        std::this_thread::yield();
        return;
    }
    else if (rv < -1)
    {
        control_channel->send_message(radar::TestCommand::EXIT); // EXIT is also used for errors
        return;
    }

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
        m_skeleton->OfferService();
        break;
    }
    case radar::TestCommand::SEND_EMPTY_EVENT:
    {
        auto allocation_result = m_skeleton->emptyEvent.Allocate();
        if (!allocation_result)
        {
            m_pLogger->LogError() << "EmptyEvent allocation failed with error: " << allocation_result.Error();
        }
        else
        {
            auto l_sampleEmptyEvent = std::move(allocation_result).Value();
            // send sample
            auto send_result = m_skeleton->emptyEvent.Send(std::move(l_sampleEmptyEvent));
            if (send_result)
            {
                m_pLogger->LogInfo() << "EmptyEvent sent";
            }
            else
            {
                m_pLogger->LogError() << "EmptyEvent.Send failed with error: " << send_result.Error();
            }
        }
        control_channel->send_message(radar::TestCommand::SEND_EMPTY_EVENT); // send confirmation back
        break;
    }
    default:
    {
        m_pLogger->LogError() << "Unknown state received from peer";
        break;
    }
    }

    flushLogger(); // flush the logger
}
} // namespace radar
