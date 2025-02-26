#include "fusion_activity.h"

#include <atomic>
#include <cassert>
#include <chrono>
#include <cstdlib>
#include <exception>
#include <future>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdint.h>
#include <thread>

using std::this_thread::sleep_for;

static uint8_t primaryValue   = 1;
static uint8_t secondaryValue = 2;
std::atomic<std::uint32_t> m_judge_val{0};

enum class SequenceStep : uint8_t
{
    CALL_OFFERSERVICECONTROL_PRIMARY,   // Call OfferServiceControl
    CALL_FINDSERVICE_PRIMARY,           // Call FindService
    CALL_SUBSCRIBE_PRIMARY,             // Call Subscribe
    CALL_SENDEVENTCONTROL_PRIMARY,      // Call SendEventControl
    CHECK_RECEIVEDATA_PRIMARY,          // Check ReceivedData
    CALL_OFFERSERVICECONTROL_SECONDARY, // Call OfferServiceControl
    CALL_FINDSERVICE_SECONDARY,         // Call FindService
    CALL_SUBSCRIBE_SECONDARY,           // Call Subscribe
    CALL_SENDEVENTCONTROL_SECONDARY,    // Call SendEventControl
    CHECK_RECEIVEDATA_SECONDARY,        // Check ReceivedData
    END
};
std::atomic<SequenceStep> seq_step(SequenceStep::CALL_OFFERSERVICECONTROL_PRIMARY);

namespace fusion
{
FusionActivity::FusionActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix), m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

void FusionActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");
    control_channel = std::make_unique<sock_utils::ClientSock>( "192.168.111.12", 31338);

    // Enable StartFindService
    ara::com::InstanceIdentifier IServiceControllerPrimaryInstance("SOMEIP:1");
    ara::com::InstanceIdentifier IServiceControllerSecondaryInstance("SOMEIP:401");

    // ServiceControllerPrimaryProxy
    auto serviceHandlesResult = aubist::com_app::proxy::ServiceControlProxy::StartFindService(
        [=](ara::com::ServiceHandleContainer<aubist::com_app::proxy::ServiceControlProxy::HandleType> handles,
            ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles),
                                                        handle,
                                                        IServiceControllerPrimaryInstance,
                                                        m_ServiceControllerPrimaryProxy);
        },
        IServiceControllerPrimaryInstance);

    if (!serviceHandlesResult.HasValue())
    {
        m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                              << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error();
    }
    else
    {
        m_ServiceControllerPrimaryHandle = serviceHandlesResult.Value();
    }
    // ServiceControllerSecondaryProxy
    auto serviceHandlesResult2 = aubist::com_app::proxy::ServiceControlProxy::StartFindService(
        [=](ara::com::ServiceHandleContainer<aubist::com_app::proxy::ServiceControlProxy::HandleType> handles,
            ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles),
                                                        handle,
                                                        IServiceControllerSecondaryInstance,
                                                        m_ServiceControllerSecondaryProxy);
        },
        IServiceControllerSecondaryInstance);

    if (!serviceHandlesResult2.HasValue())
    {
        m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                              << ara::core::StringView("Find proxy error ") << serviceHandlesResult2.Error();
    }
    else
    {
        m_ServiceControllerSecondaryHandle = serviceHandlesResult2.Value();
    }

    control_channel->send_message(TestCommand::START_CLIENT);
    m_pLogger->LogInfo() << m_logPrefix.c_str() << "sent start signal";
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // Unsubscribe
    if (nullptr != m_TestMultiServiceInstancePrimaryProxy)
    {
        m_TestMultiServiceInstancePrimaryProxy->Event1.Unsubscribe();
    }
    if (nullptr != m_TestMultiServiceInstanceSecondaryProxy)
    {
        m_TestMultiServiceInstanceSecondaryProxy->Event1.Unsubscribe();
    }

    // StopFindService
    aubist::com_app::proxy::ServiceControlProxy::StopFindService(this->m_ServiceControllerPrimaryHandle);
    aubist::com_app::proxy::ServiceControlProxy::StopFindService(this->m_ServiceControllerSecondaryHandle);
    aubist::com_app::proxy::TestMultiServiceInstanceProxy::StopFindService(
        this->m_TestMultiServiceInstancePrimaryHandle);
    aubist::com_app::proxy::TestMultiServiceInstanceProxy::StopFindService(
        this->m_TestMultiServiceInstanceSecondaryHandle);

    control_channel->send_message(TestCommand::EXIT_CLIENT);
    sleep_for(std::chrono::milliseconds(1000));
}

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << "act waiting for control channel";
    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16); //timeout is in milliseconds
    if(rv == -1) // if the socket times out -1 is received
    {
        sleep_for(std::chrono::milliseconds(16)); // yield some cpu time to other threads while nothing can be done
        return; // execute the next act
    }
    else if (rv < -1)
    {
        control_channel->send_message(TestCommand::EXIT_CLIENT); // EXIT is also used for errors
        return;
    }
    while(!m_ServiceControllerPrimaryProxy || !m_ServiceControllerSecondaryProxy)
    {
        // everything will break if you completely remove this sleep, this must exist because m_proxy does not get set in this thread
        // however, this does NOT mean that the test is dependent on timing, this simply gives cpu time to other threads
        sleep_for(std::chrono::milliseconds(10)); // yield cpu time to other threads that can set m_proxy
    }

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT_CLIENT:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "Client exit signal received";
        m_pLogger->LogInfo().Flush();
        quit = true;
        return; // force exit act, deinit will still be executed
    }
    case TestCommand::SEND_OFFER_CONTROL:
    {
        // Call OfferServiceControl by ServiceControllerPrimaryProxy
        CallOfferServiceControl(m_ServiceControllerPrimaryProxy, "ServiceControllerPrimaryProxy");
        control_channel->send_message(TestCommand::SEND_OFFER_CONTROL);
        break;
    }
    case TestCommand::SEND_FIND:
    {
        // Call FindService by TestMultiServiceInstancePrimaryInstance
        ara::com::InstanceIdentifier ITestMultiServiceInstancePrimaryInstance("SOMEIP:2");
        auto serviceHandlesResult = aubist::com_app::proxy::TestMultiServiceInstanceProxy::StartFindService(
            [=](ara::com::ServiceHandleContainer<aubist::com_app::proxy::TestMultiServiceInstanceProxy::HandleType>
                    handles,
                ara::com::FindServiceHandle handle) {
                FusionActivity::serviceAvailabilityCallback2(std::move(handles),
                                                             handle,
                                                             ITestMultiServiceInstancePrimaryInstance,
                                                             m_TestMultiServiceInstancePrimaryProxy);
            },
            ITestMultiServiceInstancePrimaryInstance);

        if (!serviceHandlesResult.HasValue())
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error();
            control_channel->send_message(TestCommand::EXIT_CLIENT);
        }
        else
        {
            m_TestMultiServiceInstancePrimaryHandle = serviceHandlesResult.Value();
        }
        break;
    }
    case TestCommand::SEND_SUBSCRIBE:
    {
        // Call Subscribe by TestMultiServiceInstancePrimaryProxy
        Event1Subscription(m_TestMultiServiceInstancePrimaryProxy, "TestMultiServiceInstancePrimaryProxy");
        control_channel->send_message(TestCommand::SEND_SUBSCRIBE);
        break;
    }
    case TestCommand::SEND_EVENT:
    {
        // Call SendEventControl by ServiceControllerPrimaryProxy
        CallSendEventControl(m_ServiceControllerPrimaryProxy, "ServiceControllerPrimaryProxy", primaryValue);
        control_channel->send_message(TestCommand::SEND_EVENT);
        // Check ReceivedData by TestMultiServiceInstancePrimaryProxy
        CheckReceivedData(m_TestMultiServiceInstancePrimaryProxy->Event1, "PrimaryProxy Event1", primaryValue);
        break;
    }
    case TestCommand::SEND_OFFER_CONTROL2:
    {
        // Call OfferServiceControl by ServiceControllerSecondaryProxy
        CallOfferServiceControl(m_ServiceControllerSecondaryProxy, "ServiceControllerSecondaryProxy");
        control_channel->send_message(TestCommand::SEND_OFFER_CONTROL2);
        break;
    }
    case TestCommand::SEND_FIND2:
    {
        // Call FindService by TestMultiServiceInstanceSecondaryInstance
        ara::com::InstanceIdentifier ITestMultiServiceInstanceSecondaryInstance("SOMEIP:402");
        auto serviceHandlesResult = aubist::com_app::proxy::TestMultiServiceInstanceProxy::StartFindService(
            [=](ara::com::ServiceHandleContainer<aubist::com_app::proxy::TestMultiServiceInstanceProxy::HandleType>
                    handles,
                ara::com::FindServiceHandle handle) {
                FusionActivity::serviceAvailabilityCallback2(std::move(handles),
                                                             handle,
                                                             ITestMultiServiceInstanceSecondaryInstance,
                                                             m_TestMultiServiceInstanceSecondaryProxy);
            },
            ITestMultiServiceInstanceSecondaryInstance);

        if (!serviceHandlesResult.HasValue())
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error();
            control_channel->send_message(TestCommand::EXIT_CLIENT);
        }
        else
        {
            m_TestMultiServiceInstanceSecondaryHandle = serviceHandlesResult.Value();
        }
        break;
    }
    case TestCommand::SEND_SUBSCRIBE2:
    {
        // Call Subscribe by TestMultiServiceInstanceSecondaryProxy
        Event1Subscription(m_TestMultiServiceInstanceSecondaryProxy, "TestMultiServiceInstanceSecondaryProxy");
        control_channel->send_message(TestCommand::SEND_SUBSCRIBE2);
        break;
    }
    case TestCommand::SEND_EVENT2:
    {
        // Call SendEventControl by ServiceControllerSecondaryProxy
        CallSendEventControl(m_ServiceControllerSecondaryProxy, "ServiceControllerSecondaryProxy", secondaryValue);
        control_channel->send_message(TestCommand::SEND_EVENT2);
        // Check ReceivedData by TestMultiServiceInstanceSecondaryProxy
        CheckReceivedData(m_TestMultiServiceInstanceSecondaryProxy->Event1, "SecondaryProxy Event1", secondaryValue);
        break;
    }
    default:
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << "Bad message from control channel";
        control_channel->send_message(TestCommand::EXIT_CLIENT);
        break;
    }
    }
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
}
} // namespace fusion
