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
    ara::com::InstanceIdentifier IServiceControllerPrimaryInstance("SOMEIP:1");
    ara::com::InstanceIdentifier IServiceControllerSecondaryInstance("SOMEIP:401");
    ara::com::InstanceIdentifier ITestMultiServiceInstancePrimaryInstance("SOMEIP:2");
    ara::com::InstanceIdentifier ITestMultiServiceInstanceSecondaryInstance("SOMEIP:402");

    m_ServiceControllerPrimarySkeleton.reset(
        new IServiceControllerSkeletonImpl(IServiceControllerPrimaryInstance, ITestMultiServiceInstancePrimaryInstance));
    m_ServiceControllerSecondarySkeleton.reset(
        new IServiceControllerSkeletonImpl(IServiceControllerSecondaryInstance,
                                           ITestMultiServiceInstanceSecondaryInstance));

    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

RadarActivity::~RadarActivity()
{
    m_ServiceControllerPrimarySkeleton.reset(nullptr);
    m_ServiceControllerSecondarySkeleton.reset(nullptr);
}

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.12", 31337);

    // Offering Service.
    m_ServiceControllerPrimarySkeleton->OfferService();
    m_ServiceControllerSecondarySkeleton->OfferService();

    control_channel->send_message(TestCommand::START_SERVER);
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_ServiceControllerPrimarySkeleton->StopOfferService();
    m_ServiceControllerSecondarySkeleton->StopOfferService();

    control_channel->send_message(TestCommand::EXIT_SERVER);
}

void RadarActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("radar waiting for command");

    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16);
    if(rv == -1)
    {
        sleep_for(std::chrono::milliseconds(16));
        return;
    }
    else if (rv < -1)
    {
        control_channel->send_message(TestCommand::EXIT_SERVER); // EXIT is also used for errors
        return;
    }

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT_SERVER:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "Server exit signal received";
        m_pLogger->LogInfo().Flush();
        quit = true;
        return;
    }
    default:
    {
        m_pLogger->LogError() << "Unknown command from control channel";
        break;
    }
    }

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
}
} // namespace radar
