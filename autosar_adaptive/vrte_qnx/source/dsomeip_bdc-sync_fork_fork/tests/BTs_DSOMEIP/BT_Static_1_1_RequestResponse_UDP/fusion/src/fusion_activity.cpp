#include <future>
#include "fusion_activity.h"
#include <stdint.h>
#include <iomanip>
#include <cstdlib>
#include <exception>
#include <cassert>
#include <iostream>
#include <sstream>
#include "client_sock_utils.h"
#include "ara/log/sync.h"
#include <thread>
#include <chrono>
using std::this_thread::sleep_for;

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

namespace fusion {
FusionActivity::FusionActivity(ara::core::String logPrefix) :
    m_logPrefix(logPrefix) {
    m_pLogger->LogDebug() << m_logPrefix.c_str()
                          << std::string("object address")
                          << this;
}

void FusionActivity::init() {
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                          << std::string("enter init()");

    control_channel = std::make_unique<sock_utils::ClientSock>( "192.168.111.10", 31338  );
    control_channel->send_message(fusion::TestCommand::START);
}

void FusionActivity::serviceAvailabilityCallback(
    ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
    ara::com::FindServiceHandle)
{
    for (auto &it : handles) {
        m_pLogger->LogInfo() << m_logPrefix.c_str()
                             << std::string("Instance ")
                             << it.GetInstanceId().ToString()
                             << std::string(" is available");
    }
    if (!handles.empty()) {
        std::lock_guard<std::mutex> lock(m_proxy_mutex);
        if (nullptr == m_proxy) {
            for (auto &it : handles) {
                //Search for Service instance Id is 19. If found, create proxy Object accordingly.
                if ( 19 == static_cast<std::uint32_t>(it.GetInstanceId().getInstanceId())) {
                    m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(it);
                    m_pLogger->LogInfo() << m_logPrefix.c_str()
                                         << std::string("Created proxy from handle with instance: ")
                                         << it.GetInstanceId().ToString();
                    control_channel->send_message(fusion::TestCommand::RECEIVED_OFFER);
                }
            }
        }
    }
}


void FusionActivity::deinit() {
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                         << ara::core::StringView("enter deinit()");

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(fusion::TestCommand::EXIT);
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
        control_channel->send_message(fusion::TestCommand::ADJUST_RESPONSE);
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

void FusionActivity::brakeEventReceived()
{
    ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

    ara::core::Result<std::size_t> freeSample = m_proxy->brakeEvent.GetFreeSampleCount();
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: BrakeEvent: FreeSample: ")
                         << freeSample.Value();

    m_proxy->brakeEvent.GetNewSamples(
        [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> f) {
            if (f.Get() != nullptr)
            {
                if (!f->active)
                {
                    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("NOT active");
                }
                else
                {
                    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("active");
                }
                auto& l_dataVector = f->objectVector; // we don't really want to copy the data
                control_channel->send_message(reinterpret_cast<const uint8_t*>(&l_dataVector[0]),
                                                l_dataVector.size());
                logMsg.Flush();
            }
        },
        3);

    freeSample = m_proxy->FrontObjectDistance.GetFreeSampleCount();
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Remaining: ") << freeSample.Value();
}

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << "act waiting for control channel";
    char msg;
    int rv = control_channel->get_message_timeout(&msg, 1, 16); // timeout is in milliseconds
    if (rv == -1)                                               // if the socket times out -1 is received
    {
        std::this_thread::yield(); // yield some cpu time to other threads while nothing can be done
        return;                                   // execute the next act
    }
    else if (rv < -1)
    {
        control_channel->send_message(TestCommand::EXIT); // EXIT is also used for errors
        return;
    }
    while (m_proxy == nullptr && static_cast<fusion::TestCommand>(msg) != fusion::TestCommand::FIND_SERVICE)
    {
        // everything will break if you completely remove this yield, this must exist because m_proxy is not set
        // in this thread however, this does NOT mean that the test is dependent on timing, this simply gives cpu time
        // to other threads
        std::this_thread::yield();
    }

    switch (static_cast<fusion::TestCommand>(msg))
    {
    case fusion::TestCommand::EXIT:
    {
        quit = true;
        break;
    }
    case fusion::TestCommand::FIND_SERVICE:
    {
        control_channel->send_message(fusion::TestCommand::FIND_SERVICE);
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
        break;
    }
    case fusion::TestCommand::FIELD_GETTER:
    {
        control_channel->send_message(fusion::TestCommand::FIELD_GETTER);
        /************************************/
        // Field Getter.
        /************************************/
        this->fieldGetter();
        break;
    }
    case fusion::TestCommand::METHOD_CALL:
    {
        control_channel->send_message(fusion::TestCommand::METHOD_CALL);
        /************************************/
        // Asynchronous Methods Call.
        /************************************/
        this->asyncMethodCall();
        break;
    }
    case TestCommand::SEND_SUBSCRIBE:
    {
        m_proxy->brakeEvent.SetReceiveHandler([this] { this->brakeEventReceived(); });
        control_channel->send_message(TestCommand::SEND_SUBSCRIBE);
        // subscribe to event
        m_proxy->brakeEvent.Subscribe(3);

        // subscribe to event
        // kNewN -> kNewestN
        m_proxy->parkingBrakeEvent.Subscribe(1);

        m_proxy->UpdateRate.Subscribe(1);

        m_proxy->FrontObjectDistance.Subscribe(2);
        break;
    }
    default:
    {
        m_pLogger->LogError() << m_logPrefix << "Unknown control channel command";
        control_channel->send_message(fusion::TestCommand::EXIT);
        break;
    }
    }

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
}
}  // namespace fusion
