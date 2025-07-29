//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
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

namespace fusion
{

static const aubist::com_app::types::Position effective_position = {0x10203040, 0x11213141, 0x12223242, {}};

FusionActivity::FusionActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

void FusionActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31339);
    control_channel->send_message(fusion::TestCommand::START); // start the tests
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    aubist::com_app::proxy::RadarSwcInterface3Proxy::StopFindService(this->m_handle2);

    std::this_thread::sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(fusion::TestCommand::EXIT);
}

void FusionActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogError()).Flush();
    ara::log::Sync();
}


void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("fusion");

    char msg;
    int rv = control_channel->get_message(&msg, 1);
    if (rv == -1)
    {
        control_channel->send_message(TestCommand::EXIT); // EXIT is also used for errors
        return;
    }
    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT:
    {
        quit = true;
        break;
    }
    case TestCommand::SEND_FIND_19:
    {
        control_channel->send_message(TestCommand::SEND_FIND_19);
        // Enable only StartFindService
        ara::com::InstanceIdentifier radarInstanceId("SOMEIP:19");
        TestCommand receive_offer_19 = TestCommand::RECEIVED_OFFER_19;
        auto serviceHandlesResult    = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
            [this, receive_offer_19](
                ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
                ara::com::FindServiceHandle handle) {
                serviceAvailabilityCallback(this, std::move(handles), handle, m_proxy_control, receive_offer_19, 19);
            },
            radarInstanceId);

        if (!serviceHandlesResult.HasValue())
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error();
        }
        else
        {
            m_handle = serviceHandlesResult.Value();
        }

        break;
    }
    case TestCommand::SEND_FIND_18:
    {
        control_channel->send_message(TestCommand::SEND_FIND_18);
        // Enable only StartFindService
        ara::com::InstanceIdentifier radarInstanceId2("SOMEIP:18");
        TestCommand receive_offer_18 = TestCommand::RECEIVED_OFFER_18;
        auto serviceHandlesResult2   = aubist::com_app::proxy::RadarSwcInterface3Proxy::StartFindService(
            [this, receive_offer_18](
                ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterface3Proxy::HandleType> handles,
                ara::com::FindServiceHandle handle) {
                serviceAvailabilityCallback(this, std::move(handles), handle, m_proxy_control2, receive_offer_18, 18);
            },
            radarInstanceId2);

        if (!serviceHandlesResult2.HasValue())
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Find proxy error2 ") << serviceHandlesResult2.Error();
        }
        else
        {
            m_handle2 = serviceHandlesResult2.Value();
        }

        break;
    }
    case TestCommand::CALL_ADJUST_19:
    {
        control_channel->send_message(TestCommand::CALL_ADJUST_19);
        std::this_thread::sleep_for(std::chrono::seconds(1));
        asyncMethodCall(this, m_proxy_control.m_proxy->Adjust, TestCommand::ADJUST_RECEIVED_19, effective_position);
        break;
    }
    case TestCommand::CALL_GETTER:
    {
        control_channel->send_message(TestCommand::CALL_GETTER);
        std::this_thread::sleep_for(std::chrono::seconds(1));
        fieldGetter(this, m_proxy_control.m_proxy);
        break;
    }
    default:
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << "Bad message from control channel";
        control_channel->send_message(TestCommand::EXIT);
        break;
    }
    }
}
} // namespace fusion
