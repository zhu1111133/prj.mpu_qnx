//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
//  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "fusion_activity.h"

#include <cassert>
#include <cstdlib>
#include <exception>
#include <future>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdint.h>
#include <thread>
using std::this_thread::sleep_for;
#include <chrono>
#include <vector>

using namespace std::chrono_literals;

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

const int loopInterval = 4000; // loop interval

namespace fusion
{
const int TP_MSG_SIZE = 8192;
std::vector<uint8_t> payload{};

FusionActivity::FusionActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    LOG_AND_FLUSH(m_pLogger->LogDebug(), << m_logPrefix.c_str() << std::string("object address") << this);
}

void FusionActivity::init()
{
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("enter init()"));

    // Enable only StartFindService
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31339);
    ara::com::InstanceIdentifier radarInstanceId("SOMEIP:19");

    auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
               ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
        },
        radarInstanceId);

    if (!serviceHandlesResult.HasValue())
    {
        LOG_AND_FLUSH(m_pLogger->LogError(),
                      << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("Find proxy error ")
                      << serviceHandlesResult.Error());
    }
    else
    {
        m_handle = serviceHandlesResult.Value();
    }

    control_channel->send_message(TestCommand::START_TEST);
    m_pLogger->LogDebug() << m_logPrefix.c_str() << "sent start signal";
}

void FusionActivity::deinit()
{
    LOG_AND_FLUSH(
        m_pLogger->LogInfo(), << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()"));

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    sleep_for(
        std::chrono::milliseconds(32)); // give the unsubscribes some time to reach fusion
                                        // if you don't the test will pass but the traffic will have port unreachable
    control_channel->send_message(TestCommand::EXIT);
}

void FusionActivity::act()
{
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << m_logPrefix.c_str() << std::string("fusion"));
    LOG_AND_FLUSH(m_pLogger->LogInfo(), << std::string("in act"));
    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16); // timeout is in milliseconds
    if (rv == -1)                                               // if the socket times out -1 is received
    {
        sleep_for(std::chrono::milliseconds(16)); // yield some cpu time to other threads while nothing can be done
        return;                                   // execute the next act
    }
    else if (rv < -1)
    {
        control_channel->send_message(TestCommand::EXIT); // EXIT is also used for errors
        return;
    }
    while (!m_proxy)
    {
        // everything will break if you completely remove this sleep, this must exist because m_proxy does not get set
        // in this thread however, this does NOT mean that the test is dependent on timing, this simply gives cpu time
        // to other threads
        sleep_for(std::chrono::milliseconds(10)); // yield cpu time to other threads that can set m_proxy
    }

    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "exit signal received";
        quit = true;
        return; // force exit act, deinit will still be executed
    }
    case TestCommand::SEND_METHOD_ADJUST_2:
    {
        control_channel->send_message(TestCommand::SEND_METHOD_ADJUST_2);
        // Calling "Adjust2" method asynchronously
        this->asyncAdjust2MethodCallSub(this->m_proxy->Adjust2, 1000);
        LOG_AND_FLUSH(m_pLogger->LogInfo(),
                      << m_logPrefix.c_str() << std::string("SEND_METHOD_ADJUST_2 was sent on Control_channel"));
    }
    break;
    case TestCommand::SEND_METHOD_ADJUST_2_BURST_SIZE_1:
    {
        control_channel->send_message(TestCommand::SEND_METHOD_ADJUST_2_BURST_SIZE_1);
        // Calling "Adjust2BurstSize1" method asynchronously
        this->asyncAdjust2MethodCallSub(this->m_proxy->Adjust2BurstSize1, 1000);
        LOG_AND_FLUSH(m_pLogger->LogInfo(),
                      << m_logPrefix.c_str()
                      << std::string("SEND_METHOD_ADJUST_2_BURST_SIZE_1 was sent on Control_channel"));
    }
    break;
    case TestCommand::SEND_METHOD_ADJUST_2_BURST_SIZE_2:
    {
        control_channel->send_message(TestCommand::SEND_METHOD_ADJUST_2_BURST_SIZE_2);
        // Calling "Adjust2BurstSize2" method asynchronously
        this->asyncAdjust2MethodCallSub(this->m_proxy->Adjust2BurstSize2, 1000);
        LOG_AND_FLUSH(m_pLogger->LogInfo(),
                      << m_logPrefix.c_str()
                      << std::string("SEND_METHOD_ADJUST_2_BURST_SIZE_2 was sent on Control_channel"));
    }
    break;
    default:
    {
        LOG_AND_FLUSH(m_pLogger->LogWarn(), << m_logPrefix.c_str() << "Bad message from control channel");
    }
    break;
    }
}
} // namespace fusion
