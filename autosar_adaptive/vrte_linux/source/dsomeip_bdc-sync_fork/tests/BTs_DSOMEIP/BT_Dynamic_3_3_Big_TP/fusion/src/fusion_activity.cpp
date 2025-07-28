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
#include <ara/log/sync.h>
#include <vector>

using namespace std::chrono_literals;

#define LOG_AND_FLUSH(log_obj, args) \
    {                        \
        log_obj args;        \
        log_obj.Flush();     \
        ara::log::Sync();    \
    }

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

const int loopInterval = 4000; // loop interval

namespace fusion
{
const int TP_MSG_SIZE = 40894464;
std::vector<uint8_t> payload{};

FusionActivity::FusionActivity(ara::core::String logPrefix) : m_logPrefix(logPrefix)
{
    LOG_AND_FLUSH(m_pLogger->LogDebug() , << m_logPrefix.c_str() << std::string("object address") << this);
}

void FusionActivity::init()
{
    LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << std::string("enter init()"));

    // Enable only StartFindService
    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31339);
    ara::com::InstanceIdentifier radarInstanceId("19");

    auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
               ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
        },
        radarInstanceId);

    if (!serviceHandlesResult.HasValue())
    {
        LOG_AND_FLUSH(m_pLogger->LogError() , << ara::core::StringView(m_logPrefix.c_str())
                              << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error());
    }
    else
    {
        m_handle = serviceHandlesResult.Value();
    }

    control_channel->send_message(TestCommand::START_TEST);
    m_pLogger->LogDebug() << m_logPrefix.c_str() << "sent start signal";
// Enable only StartFindService
}


void FusionActivity::deinit()
{
    LOG_AND_FLUSH(m_pLogger->LogInfo() , << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()"));

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    sleep_for(std::chrono::milliseconds(32)); // give the unsubscribes some time to reach fusion
                                                        // if you don't the test will pass but the traffic will have port unreachable
    control_channel->send_message(TestCommand::EXIT);
}

void FusionActivity::asyncMethodCall()
{
    // Calling "Adjust" method asynchronously (get() should not be used unless results are ready).
    // Set random target position from -500 to 500.
    aubist::com_app::types::Position target_position;
    target_position.x = 0x10203040; // m_ud_min_500_500(m_rand_eng);
    target_position.y = 0x11213141; // m_ud_min_500_500(m_rand_eng);
    target_position.z = 0x12223242; // m_ud_min_500_500(m_rand_eng);

    payload.reserve(TP_MSG_SIZE + 1);
    // SOMEIP Test TP Method
    for (auto j = 0; j < TP_MSG_SIZE; j++)
    {
        target_position.objectVectorMethod.push_back((uint8_t)(j % 0x100));
        payload.push_back((uint8_t)(j % 0x100));
    }

    // Increment the counter.
    m_async_count++;

    // Get future.
    auto adjust_future = m_proxy->Adjust(target_position);

    LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                         << std::string("Radar is adjusting position, you will be notified when done ..."));

    adjust_future.then([&](ara::core::Future<aubist::com_app::OutputAdjust> l_result) {
        auto adjust_output = l_result.get();
        if (payload == adjust_output.effective_position.objectVectorMethod){
            if (adjust_output.success != 0x01 || adjust_output.effective_position.x != 0x10203040 || adjust_output.effective_position.y != 0x11213141 || adjust_output.effective_position.z != 0x12223242){
                LOG_AND_FLUSH(m_pLogger->LogWarn() ,
                    << std::string(m_logPrefix.c_str()) << METHODS_HEADER
                    << std::string(
                        "!poll_mode. Adjusting position was not successful, deviation from the target position is (")
                    << adjust_output.effective_position.x - target_position.x << std::string(",")
                    << adjust_output.effective_position.y - target_position.y << std::string(",")
                    << adjust_output.effective_position.z - target_position.z << std::string(")"));
                    control_channel->send_message(TestCommand::EXIT);         
            }
            for(size_t i = 0; i < adjust_output.effective_position.objectVectorMethod.size() ; i++){
                if(payload[i] != adjust_output.effective_position.objectVectorMethod[i]){
                    LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                        << std::string("Bytes which are not equal :") << i << std::string("with values : ") 
                        << payload[i] << std::string(" and ") << adjust_output.effective_position.objectVectorMethod[i]);
                    control_channel->send_message(TestCommand::EXIT);           
            }               
            }
            control_channel->send_message(TestCommand::ADJUST_RESPONSE_OK);
            }
        else
        {
        LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                    << std::string("Payloads are not equal : ") << payload.size() << std::string(" and ") 
                    << adjust_output.effective_position.objectVectorMethod.size());           
            control_channel->send_message(TestCommand::EXIT);

        }
        if (adjust_output.success)
        {
            LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                                 << std::string(
                                        "!poll_mode. Adjusting position was successful, effective position is (")
                                 << std::string("x, y, z (") << adjust_output.effective_position.x << std::string(",")
                                 << adjust_output.effective_position.y << std::string(",")
                                 << adjust_output.effective_position.z << std::string(") )"));
        }
        LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                             << std::string("Notification! Adjusting position has finished"));
    });
}

void FusionActivity::asyncMethodCall2()
{
    // Calling "Adjust2" method asynchronously
    // Request method messages are segmented into three and send every four seconds.
    aubist::com_app::types::Position target_position;
    target_position.x = 0x10203040; // m_ud_min_500_500(m_rand_eng);
    target_position.y = 0x11213141; // m_ud_min_500_500(m_rand_eng);
    target_position.z = 0x12223242; // m_ud_min_500_500(m_rand_eng);

    // SOMEIP Test TP Method
    for (auto j = 0; j < 1000; j++)
    {
        target_position.objectVectorMethod.push_back((uint8_t)(j % 0x100));
    }

    // Increment the counter.
    m_async_count++;

    // Get future.
    auto adjust_future = m_proxy->Adjust2(target_position);

    LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                         << std::string("Radar is adjusting position, you will be notified when done ..."));

    adjust_future.then([&](ara::core::Future<aubist::com_app::OutputAdjust2> l_result) {
        auto adjust_output = l_result.get();
        if (adjust_output.success)
        {
            LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                                 << std::string(
                                        "!poll_mode. Adjusting position was successful, effective position is (")
                                 << std::string("x, y, z (") << adjust_output.effective_position.x << std::string(",")
                                 << adjust_output.effective_position.y << std::string(",")
                                 << adjust_output.effective_position.z << std::string(") )"));
        }
        else
        {
            LOG_AND_FLUSH(m_pLogger->LogWarn() ,
                << std::string(m_logPrefix.c_str()) << METHODS_HEADER
                << std::string(
                       "!poll_mode. Adjusting position was not successful, deviation from the target position is (")
                << adjust_output.effective_position.x - target_position.x << std::string(",")
                << adjust_output.effective_position.y - target_position.y << std::string(",")
                << adjust_output.effective_position.z - target_position.z << std::string(")"));
        }
        LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                             << std::string("Notification! Adjusting position has finished"));
    });
}

void FusionActivity::asyncSegmentCall()
{
    // Calling "Segment" method asynchronously (get() should not be used unless results are ready).
    aubist::com_app::types::RadarObjects target_object;
    aubist::com_app::types::RadarObjects target_object2;
    int threshold = 1367;

    target_object.active = false;

    // SOMEIP Test TP Method
    for (auto j = 0; j < threshold; j++)
    {
        target_object.objectVector.push_back((uint8_t)(j % 0x100));
    }

    // Increment the counter.
    m_async_count++;

    // Get future.
    auto segment_future = m_proxy->Segment(target_object);
    segment_future.wait_for(std::chrono::seconds(1));

    LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                         << std::string("Radar is segment, you will be notified when done ..."));

    segment_future.then([&](ara::core::Future<aubist::com_app::OutputSegment> l_result) {
        auto segment_output = l_result.get();
        if (segment_output.effective_object.active)
        {
            LOG_AND_FLUSH(m_pLogger->LogInfo() ,<< m_logPrefix.c_str() << METHODS_HEADER
                                        << std::string("!poll_mode. Segment was successful, data size is (")
                                        << sizeof(segment_output.effective_object.objectVector) << std::string(") byte"));
        }
        else
        {
            LOG_AND_FLUSH(m_pLogger->LogWarn() ,<< m_logPrefix.c_str() << METHODS_HEADER
                                        << std::string("!poll_mode. Segment was not successful, data size is (")
                                        << sizeof(segment_output.effective_object.objectVector) << std::string(") byte"));
        }
        LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                             << std::string("Notification! Segment has finished"));
    });

    target_object2.active = true;
    threshold += 8;

    // SOMEIP Test TP Method
    for (auto j = 0; j < threshold; j++)
    {
        target_object2.objectVector.push_back((uint8_t)(j % 0x100));
    }

    // Increment the counter.
    m_async_count++;

    // Get future.
    auto segment_future2 = m_proxy->Segment(target_object2);
    segment_future2.wait_for(std::chrono::seconds(1));

    LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                         << std::string("Radar is segment, you will be notified when done ..."));

    segment_future2.then([&](ara::core::Future<aubist::com_app::OutputSegment> l_result) {
        auto segment_output = l_result.get();
        if (segment_output.effective_object.active)
        {
            LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                                 << std::string("!poll_mode. Segment was successful, data size is (")
                                 << sizeof(segment_output.effective_object.objectVector) << std::string(") byte"));
        }
        else
        {
            LOG_AND_FLUSH(m_pLogger->LogWarn() , << m_logPrefix.c_str() << METHODS_HEADER
                                 << std::string("!poll_mode. Segment was not successful, data size is (")
                                 << sizeof(segment_output.effective_object.objectVector) << std::string(") byte"));
        }
        LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << METHODS_HEADER
                             << std::string("Notification! Segment has finished"));
    });
}

void FusionActivity::fieldGetter()
{
    ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};
    // Use Getter to get the Field value.
    auto resultUpdateRate = m_proxy->UpdateRate.Get();
    try
    {
        auto futureStatus = resultUpdateRate.wait_for(std::chrono::milliseconds(100));
        if (futureStatus == ara::core::future_status::kReady)
        {
            logMsgUpdate << m_logPrefix.c_str() << FIELDS_HEADER << std::string(" getter Current Update Rate is ")
                         << resultUpdateRate.get();
        }
        else
        {
            LOG_AND_FLUSH(m_pLogger->LogWarn() , << m_logPrefix.c_str() << std::string("getter resultUpdateRate is not ready"));
        }
    }
    catch (...)
    {
        LOG_AND_FLUSH(m_pLogger->LogWarn() , << m_logPrefix.c_str() << std::string("getter resultUpdateRate output is error"));
    }

    ara::log::LogStream logMsgDistance{m_pLogger->LogVerbose()};
    // Use Getter to get the Field value.
    auto resultRearObjectDistance = m_proxy->RearObjectDistance.Get();
    try
    {
        auto futureStatus = resultRearObjectDistance.wait_for(std::chrono::milliseconds(100));
        if (futureStatus == ara::core::future_status::kReady)
        {
            logMsgDistance << m_logPrefix.c_str() << FIELDS_HEADER
                           << std::string(" getter Current Rear Object Distance is ") << resultRearObjectDistance.get();
        }
        else
        {
            LOG_AND_FLUSH(m_pLogger->LogWarn() , << m_logPrefix.c_str() << std::string("getter resultRearObjectDistance is not ready"));
        }
    }
    catch (...)
    {
        LOG_AND_FLUSH(m_pLogger->LogWarn() , << m_logPrefix.c_str() << std::string("getter resultRearObjectDistance output is error"));
    }
}

void FusionActivity::act()
{
    LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << std::string("fusion"));
    LOG_AND_FLUSH(m_pLogger->LogError() , << std::string("in act"));
    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16); //timeout is in milliseconds
    if(rv == -1) // if the socket times out -1 is received
    {
        sleep_for(std::chrono::milliseconds(16)); // yield some cpu time to other threads while nothing can be done
        return; // execute the next act
    }
    else if (rv < -1)
    {
        control_channel->send_message(TestCommand::EXIT); // EXIT is also used for errors
        return;
    }
    while(!m_proxy)
    {
        // everything will break if you completely remove this sleep, this must exist because m_proxy does not get set in this thread
        // however, this does NOT mean that the test is dependent on timing, this simply gives cpu time to other threads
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
    case TestCommand::SEND_METHODS_GETTER:
    {
        this->fieldGetter();
        control_channel->send_message(TestCommand::SEND_METHODS_GETTER);
        LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << std::string("SEND_METHODS_GETTER was sent on Control_channel"));
    }
    break;

    case TestCommand::SEND_METHOD_ADJUST:
    {
        control_channel->send_message(TestCommand::SEND_METHOD_ADJUST);
        LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << std::string("SEND_METHOD_ADJUST was sent on Control_channel"));
        this->asyncMethodCall();


    }
    break;
    case TestCommand::SEND_METHOD_SEGMENT:
    {
        this->asyncSegmentCall();
        control_channel->send_message(TestCommand::SEND_METHOD_SEGMENT);
        LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << std::string("SEND_METHOD_SEGMENT was sent on Control_channel"));

    }
    break;
    case TestCommand::SEND_METHOD_ADJUST_2:
    {
        control_channel->send_message(TestCommand::SEND_METHOD_ADJUST_2);
        this->asyncMethodCall2();
        LOG_AND_FLUSH(m_pLogger->LogInfo() , << m_logPrefix.c_str() << std::string("SEND_METHOD_ADJUST_2 was sent on Control_channel"));
    }
    break;
    default:
    {
    LOG_AND_FLUSH(m_pLogger->LogWarn()  , << m_logPrefix.c_str()
                            << "Bad message from control channel");
    }
    break;
    }

}
} // namespace fusion
