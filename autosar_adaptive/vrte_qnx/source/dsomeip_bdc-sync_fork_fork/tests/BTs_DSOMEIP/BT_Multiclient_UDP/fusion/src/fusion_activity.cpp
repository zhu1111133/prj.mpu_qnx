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

#define INSTANCE_NUMBER_FUSION "20"

#include "fusion_activity.h"


// includes for used services
#include "aubist/com_app/types/impl_type_position.h"


namespace fusion
{
FusionActivity::FusionActivity(ara::core::String logPrefix) :
    m_logPrefix(logPrefix),
    m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    m_pLogger->LogDebug() << m_logPrefix.c_str()
                          << std::string("object address")
                          << this;
    	
}

void FusionActivity::init() {
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                          << std::string("enter init()");
    control_channel = std::make_unique<sock_utils::ClientSock>( "192.168.111.12", 31338);

// Enable only StartFindService
    ara::com::InstanceIdentifier radarInstanceId("SOMEIP:19");

    auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
               ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
        }, radarInstanceId);

    if (!serviceHandlesResult.HasValue())
    {
        m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                        << ara::core::StringView("Find proxy error ")
                        << serviceHandlesResult.Error();
    }
    else
    {
        m_handle = serviceHandlesResult.Value();
    }


    control_channel->send_message(TestCommand::START_CLIENT);
    m_pLogger->LogInfo() << m_logPrefix.c_str() << "sent start signal";
}

void FusionActivity::deinit() {
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                         << ara::core::StringView("enter deinit()");

    // Unsubscribe
    if (nullptr != m_proxy) {
        m_proxy->UpdateRate.Unsubscribe();
        m_proxy->FrontObjectDistance.Unsubscribe();
        m_proxy->brakeEvent.Unsubscribe();
        m_proxy->parkingBrakeEvent.Unsubscribe();
    }

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);

    
    control_channel->send_message(TestCommand::EXIT_CLIENT);
}

void FusionActivity::asyncMethodCall() {
    // Calling "Adjust" method asynchronously (get() should not be used unless results are ready).
    // Set random target position from -500 to 500.
    aubist::com_app::types::Position target_position;
    target_position.x = 0x10203040;//m_ud_min_500_500(m_rand_eng);
    target_position.y = 0x11213141;//m_ud_min_500_500(m_rand_eng);
    target_position.z = 0x12223242;//m_ud_min_500_500(m_rand_eng);

    // Increment the counter.
    m_async_count++;

    // Get future.
    auto adjust_future = m_proxy->Adjust(target_position);

    m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                         << std::string("Radar is adjusting position, you will be notified when done ...");

    adjust_future.then([=](ara::core::Future<aubist::com_app::OutputAdjust> l_result) {
        auto adjust_output = l_result.get();
        if (adjust_output.success)
        {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                                 << std::string(
                                        "!poll_mode. Adjusting position was successful, effective position is (")
                                 << std::string("x, y, z (") << adjust_output.effective_position.x << std::string(",")
                                 << adjust_output.effective_position.y << std::string(",")
                                 << adjust_output.effective_position.z << std::string(") )");
        }
        else
        {
            m_pLogger->LogWarn()
                << std::string(m_logPrefix.c_str()) << METHODS_HEADER
                << std::string(
                       "!poll_mode. Adjusting position was not successful, deviation from the target position is (")
                << adjust_output.effective_position.x - target_position.x << std::string(",")
                << adjust_output.effective_position.y - target_position.y << std::string(",")
                << adjust_output.effective_position.z - target_position.z << std::string(")");
        }
        m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                             << std::string("Notification! Adjusting position has finished");
    });
}

void FusionActivity::updateRateSubscription() {
    if (m_proxy->UpdateRate.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed) {
        // m_proxy got initialized via callback.
        ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};

        m_proxy->UpdateRate.Subscribe(1);
    }
}

void FusionActivity::frontObjectDistanceSubscription() {
    if (m_proxy->FrontObjectDistance.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed) {
        // m_proxy got initialized via callback.
        ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};


        // subscribe to event
        m_proxy->FrontObjectDistance.Subscribe(1);
    }
}

void FusionActivity::fieldGetter() {
    ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};
    // Use Getter to get the Field value.
    auto resultUpdateRate = m_proxy->UpdateRate.Get();
    try {
        auto futureStatus = resultUpdateRate.wait_for(std::chrono::milliseconds(10000));
        if (futureStatus == ara::core::future_status::kReady) {
            logMsgUpdate << m_logPrefix.c_str()
                         << FIELDS_HEADER
                         << std::string(" getter Current Update Rate is ")
                         << resultUpdateRate.get();
        } else {
            m_pLogger->LogWarn() << m_logPrefix.c_str()
                                 << std::string("getter resultUpdateRate is not ready");
        }
    } catch (...) {
        m_pLogger->LogWarn() << m_logPrefix.c_str()
                             << std::string("getter resultUpdateRate output is error");
    }

    ara::log::LogStream logMsgDistance{m_pLogger->LogVerbose()};
    // Use Getter to get the Field value.
    auto resultRearObjectDistance = m_proxy->RearObjectDistance.Get();
    try {
        auto futureStatus = resultRearObjectDistance.wait_for(std::chrono::milliseconds(10000));
        if (futureStatus == ara::core::future_status::kReady) {
            logMsgDistance << m_logPrefix.c_str()
                           << FIELDS_HEADER
                           << std::string(" getter Current Rear Object Distance is ")
                           << resultRearObjectDistance.get();
        } else {
            m_pLogger->LogWarn() << m_logPrefix.c_str()
                                 << std::string("getter resultRearObjectDistance is not ready");
        }
    } catch (...) {
        m_pLogger->LogWarn() << m_logPrefix.c_str()
                             << std::string("getter resultRearObjectDistance output is error");
    }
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
    while(!m_proxy)
    {
        // everything will break if you completely remove this sleep, this must exist because m_proxy does not get set in this thread
        // however, this does NOT mean that the test is dependent on timing, this simply gives cpu time to other threads
        sleep_for(std::chrono::milliseconds(10)); // yield cpu time to other threads that can set m_proxy
    }
    switch (static_cast<TestCommand>(msg))
    {
    case TestCommand::EXIT_CLIENT:
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << "exit signal received";
        quit = true;
        return; // force exit act, deinit will still be executed
    }
    case TestCommand::SEND_SUBSCRIBE:
    {
        control_channel->send_message(TestCommand::SEND_SUBSCRIBE);
        static bool setHandler = false;
        if(!setHandler)
        {
            m_proxy->brakeEvent.SetReceiveHandler([this](){ FusionActivity::BrakeEventReceived(); });
            m_proxy->parkingBrakeEvent.SetReceiveHandler([this](){ FusionActivity::parkingBrakeEventReceived(); });
            m_proxy->UpdateRate.SetReceiveHandler([this](){ FusionActivity::updateRateReceived(); });
            m_proxy->FrontObjectDistance.SetReceiveHandler([this](){ FusionActivity::frontObjectDistanceReceived(); });
            setHandler = true;
        }

        // subscribe to event
        m_proxy->brakeEvent.Subscribe(3);
        m_proxy->parkingBrakeEvent.Subscribe(1);
        m_proxy->UpdateRate.Subscribe(1);
        m_proxy->FrontObjectDistance.Subscribe(1);
        break;
    }

    case TestCommand::GET_SUBSCRIPTION_STATE:
    {
      if (m_proxy->brakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed
                && m_proxy->parkingBrakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed
                && m_proxy->UpdateRate.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed
                && m_proxy->FrontObjectDistance.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed)
        {
            m_pLogger->LogInfo() << "Subscribed";
            control_channel->send_message(TestCommand::IS_SUBSCRIBED); // subscribed
        }else if(m_proxy->brakeEvent.GetSubscriptionState() != ara::com::SubscriptionState::kSubscribed
                && m_proxy->parkingBrakeEvent.GetSubscriptionState() != ara::com::SubscriptionState::kSubscribed
                && m_proxy->UpdateRate.GetSubscriptionState() != ara::com::SubscriptionState::kSubscribed
                && m_proxy->FrontObjectDistance.GetSubscriptionState() != ara::com::SubscriptionState::kSubscribed){
            m_pLogger->LogInfo() << "Unsubscribed...";
            control_channel->send_message(TestCommand::NOT_SUBSCRIBED); // unsubscribed
        }else{
            m_pLogger->LogInfo() << "Still not fully Unsubscribed or Subscribed";
            control_channel->send_message(TestCommand::TRY_STATE_SUBSCRIPTION);
        }
        break;
    }
    case TestCommand::SEND_UNSUBSCRIBE:
    {
        control_channel->send_message(TestCommand::SEND_UNSUBSCRIBE);
        // stopsubscribe to event  
        m_proxy->brakeEvent.Unsubscribe();  
        m_proxy->parkingBrakeEvent.Unsubscribe();
        m_proxy->UpdateRate.Unsubscribe();
        m_proxy->FrontObjectDistance.Unsubscribe();
        break;
    }    
    case TestCommand::SEND_TP:
    {
        control_channel->send_message(TestCommand::SEND_TP);
        // SOMEIP Test TP Method
        aubist::com_app::types::Position target_position;

        // Set Method data (0x00-0xff)
        target_position.x = 0x10203040;
        for (auto j = 0; j < 65536; j++)
        {
            target_position.objectVectorMethod.push_back(static_cast<unsigned char>(j % 0x100));
        }

        // Get future.
        auto adjust_future1 = m_proxy->Adjust1(target_position);

        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("MethodSend:0xfa1");

        adjust_future1.then([=](ara::core::Future<aubist::com_app::OutputAdjust1> l_result) 
        {
            auto adjust_output1 = l_result.get();
            if (adjust_output1.success)
            {
                m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("MethodSend:successful is  ")
                                        << adjust_output1.success;
            }
            else
            {
                m_pLogger->LogError()
                    << m_logPrefix.c_str() << std::string("MethodSend:ERROR is  ") << adjust_output1.success;
            }
        });

        break;
    }
    case TestCommand::SUBSCRIBE_PARKING_BRAKE_EVENT:
    {
        control_channel->send_message(TestCommand::SUBSCRIBE_PARKING_BRAKE_EVENT);
        m_proxy->parkingBrakeEvent.Subscribe(3);
        break;
    }
    case TestCommand::UNSUBSCRIBE_PARKING_BRAKE:
    {
        control_channel->send_message(TestCommand::UNSUBSCRIBE_PARKING_BRAKE);
        m_proxy->parkingBrakeEvent.Unsubscribe();
        break;
    }
    case TestCommand::IS_PARKING_BRAKE_SUBSCRIBED:
    {
        if(m_proxy->parkingBrakeEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed)
        {
            control_channel->send_message(TestCommand::IS_PARKING_BRAKE_SUBSCRIBED);
        }
        else
        {
            control_channel->send_message(TestCommand::EXIT_CLIENT);
        }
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
