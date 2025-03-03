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
#include <ara/log/sync.h>
#include <chrono>

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

const int loopInterval = 4000; // loop interval

namespace fusion
{
FusionActivity::FusionActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

void FusionActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    // Enable only StartFindService
    ara::com::InstanceIdentifier radarInstanceId("SOMEIP:19");

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31338);

    control_channel->send_message(TestCommand::START); // start the tests

    auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
               ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
            control_channel->send_message(TestCommand::SEND_FIND); // find was sent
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
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);

    sleep_for(std::chrono::milliseconds(128));
    control_channel->send_message(TestCommand::EXIT); // stop the tests
}

void FusionActivity::asyncMethodCall(uint32_t stringSize)
{
    // Calling "CalculateStringSize" method asynchronously (get() should not be used unless results are ready).

    // Increment the counter.
    m_async_count++;

    string l_proxyArg(stringSize, 'A');
    m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                         << std::string("Calling CalculateStringSize with a string of size: ") << stringSize;

    auto calc_future = m_proxy->CalculateStringSize(l_proxyArg);

    calc_future.then([=](ara::core::Future<aubist::com_app::OutputCalculateStringSize> l_result) {
        auto calc_output = l_result.get();
        if (calc_output.StringSize == stringSize)
        {
            control_channel->send_message(TestCommand::ADJUST_OK);
        }
        else
        {
            control_channel->send_message(TestCommand::ADJUST_FAIL);
        }
        m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER << std::string("Received response with value: ")
                             << calc_output.StringSize;
    });
}

void FusionActivity::eventReceive()
{
    ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

    m_proxy->DataApp_Array.GetNewSamples(
        [this, &logMsg](ara::com::SamplePtr<ArrayData const> f) {
            // Receive Event(Array)
            ArrayData expected_data_array;
            expected_data_array[0] = 0x01;
            expected_data_array[1] = 0x02;
            expected_data_array[2] = 0x03;
            expected_data_array[3] = 0x04;
            expected_data_array[4] = 0x05;
            expected_data_array[5] = 0x06;
            expected_data_array[6] = 0x07;
            expected_data_array[7] = 0x08;
            expected_data_array[8] = 0x09;
            expected_data_array[9] = 0x0a;

            if (f.Get() != nullptr)
            {
                if (expected_data_array.size() == (*f).size())
                {
                    if (expected_data_array == (*f))
                    {
                        m_pLogger->LogInfo()
                            << m_logPrefix.c_str() << std::string("DataApp_Array received data matches");
                        control_channel->send_message(TestCommand::EVENT_OK);
                    }
                    else
                    {
                        m_pLogger->LogError()
                            << m_logPrefix.c_str() << std::string("DataApp_Array received data does not match");
                        control_channel->send_message(TestCommand::EVENT_FAIL);
                    }
                }
                else
                {
                    m_pLogger->LogError()
                        << m_logPrefix.c_str() << std::string("DataApp_Array received data size does not match");
                    control_channel->send_message(TestCommand::EVENT_FAIL);
                }
            }
        },
        1);
}

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << "act waiting for control channel";
    TestCommand command;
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
    while (m_proxy == nullptr)
    {
        // everything will break if you completely remove this sleep, this must exist because m_proxy does not get set
        // in this thread however, this does NOT mean that the test is dependent on timing, this simply gives cpu time
        // to other threads
        sleep_for(std::chrono::milliseconds(10)); // yield cpu time to other threads that can set m_proxy
    }
    command = static_cast<TestCommand>(msg);
    switch (command)
    {
    case TestCommand::SEND_ADJUST:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "Send FIRST ADJUST";
        control_channel->send_message(TestCommand::SEND_ADJUST);
        this->asyncMethodCall(1);
        break;
    }
    case TestCommand::SEND_SUBSCRIBE:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "Send SUBSCRIBE";

        static bool setHandler = false;
        if (!setHandler)
        {
            setHandler = true;
            m_proxy->DataApp_Array.SetReceiveHandler([this] { this->eventReceive(); });
        }

        m_proxy->DataApp_Array.Subscribe(1);
        control_channel->send_message(TestCommand::SEND_SUBSCRIBE);

        WaitForEventSubscription(m_proxy->DataApp_Array);
        break;
    }
    case TestCommand::EXIT:
    {
        quit = true;
        return;
    }
    default:
    {
        m_pLogger->LogError() << m_logPrefix.c_str() << "unknown command received from peer";
        break;
    }
    }
    (m_pLogger->LogError()).Flush();
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    ara::log::Sync();
}
} // namespace fusion
