#include "fusion_activity.h"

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

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"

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

    control_channel = std::make_unique<sock_utils::ClientSock>("192.168.111.10", 31339);

    control_channel->send_message(fusion::TestCommand::START); // start the tests
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");
    if (!m_proxy_control.usable.load(std::memory_order_seq_cst))
{
    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
}
    std::this_thread::sleep_for(std::chrono::milliseconds(32));
    control_channel->send_message(fusion::TestCommand::EXIT);
}

void FusionActivity::serviceAvailabilityCallback(
    ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
    ara::com::FindServiceHandle)
{
    // list the instance ID to make sure that it's available
    std::for_each(handles.begin(),
                  handles.end(),
                  [this](aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType instance) -> void {
                      m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ")
                                           << instance.GetInstanceId().ToString() << std::string(" is available");
                  });
    if (!handles.empty())
    {

        std::unique_lock<std::mutex> lock(m_proxy_control.m_proxy_mutex);
        if (m_proxy_control.usable.load(std::memory_order_seq_cst) == false)
        {
            auto it = std::find_if(handles.begin(),
                                   handles.end(),
                                   [](const aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType& obj) -> bool {
                                       return 19 == static_cast<std::uint32_t>(obj.GetInstanceId().getInstanceId());
                                   });
            if (it != handles.end())
            {
                m_proxy_control.m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(*it);
                m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Created proxy from handle with instance: ")
                                     << it->GetInstanceId().ToString();
                m_proxy_control.usable.store(true, std::memory_order_seq_cst);
                this->control_channel->send_message(TestCommand::RECEIVED_OFFER);
            }
        }
        lock.unlock();
        m_proxy_control.m_proxy_cv.notify_one(); // proxy done, notify the act thread
    }
    else
    {
        // proxy is still made but handles array is empty, reset the flag
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Handles array is empty");
        m_proxy_control.usable.store(false, std::memory_order_seq_cst); // reset the flag
    }
}

void FusionActivity::asyncMethodCall()
{
    // Increment the counter.
    m_sync_count++;

    // Prepare the fusion variant.
    aubist::com_app::types::FusionVariant variant;
    if ((m_sync_count % 3) == 0)
    {
        variant = 1;
    }
    else if ((m_sync_count % 5) == 0)
    {
        variant = 2;
    }
    else if ((m_sync_count % 7) == 0)
    {
        variant = 3;
    }
    else
    {
        variant = 4;
    }

    // Prepare the calibration configuration string.
    aubist::com_app::types::calibConfig configuration = "calibration_config_" + std::to_string(m_sync_count);

    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    if (proxyDone)
    {
    // Calling "Calibrate" method synchronously (Set() should be used).
    auto calibrate_future = m_proxy_control.m_proxy->Calibrate(configuration, variant);
    m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                         << std::string("Radar is calibrating, please wait ...");

    try
    {
        auto futureStatus = calibrate_future.wait_for(std::chrono::milliseconds(10));
        if (futureStatus == ara::core::future_status::kReady)
        {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER << std::string("Calibration was successful");
        }
        else
        {
            m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("calibrate_future is not ready");
        }
    }
    catch (...)
    {
        m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("calibrate_output is error");
    }
    }
}

void FusionActivity::fieldSetter()
{
    ara::log::LogStream logMsg{m_pLogger->LogVerbose()};
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    if (proxyDone)
    {
    // Use Setter to reset the Field value.
    auto resultUpdateRate = m_proxy_control.m_proxy->UpdateRate.Set(0);

    try
    {
        auto futureStatus = resultUpdateRate.wait_for(std::chrono::milliseconds(10));
        if (futureStatus == ara::core::future_status::kReady)
        {
            logMsg << m_logPrefix.c_str() << FIELDS_HEADER << std::string(" setter Current Update Rate is ")
                   << resultUpdateRate.get();
        }
        else
        {
            m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("setter resultUpdateRate is not ready");
        }
    }
    catch (...)
    {
        m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("setter resultUpdateRate output is error");
    }

    std::uint16_t distance = 0x1234;
    // Use Setter to reset the Field value.
    auto resultObjectDetectionLimit = m_proxy_control.m_proxy->ObjectDetectionLimit.Set(distance);

    try
    {
        auto futureStatus = resultObjectDetectionLimit.wait_for(std::chrono::milliseconds(10));
        if (futureStatus == ara::core::future_status::kReady)
        {
            logMsg << m_logPrefix.c_str() << FIELDS_HEADER
                   << std::string(" setter Current ObjectDetectionLimit Distance is ")
                   << resultObjectDetectionLimit.get();
        }
        else
        {
            m_pLogger->LogWarn() << m_logPrefix.c_str()
                                 << std::string("setter resultObjectDetectionLimit is not ready");
        }
    }
    catch (...)
    {
        m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("setter resultObjectDetectionLimit output is error");
    }
    }
}

void FusionActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
    (m_pLogger->LogError()).Flush();
    (m_pLogger->LogWarn()).Flush();
    ara::log::Sync();
}

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("fusion act waiting for command ");
    char msg;
    control_channel->get_message(&msg, sizeof msg);

    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};

    if (static_cast<fusion::TestCommand>(msg) != fusion::TestCommand::SEND_FIND && !proxyDone)
    {
        // find service was not called before, then exit the test
        m_pLogger->LogError() << m_logPrefix.c_str()
                              << std::string("Attempt to call a method BEFORE creating the proxy! Exiting...");
        quit = true;
        return;
    }

    switch (static_cast<fusion::TestCommand>(msg))
    {
    case fusion::TestCommand::EXIT:
    {
        quit = true;
        return;
    }
    case fusion::TestCommand::SEND_FIND:
    {
        control_channel->send_message(TestCommand::SEND_FIND);
        // Enable only StartFindService
        // Provide the generic instance ID for the proxy, in this case the predefined one
        // if you want to modify it, your code would suffer modifications also on the other side
        ara::com::InstanceIdentifier anyInstanceId("SOMEIP:ANY");
        auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
            [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
                   ara::com::FindServiceHandle handle) {
                FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
            },
            anyInstanceId);
        std::unique_lock<std::mutex> lock(m_proxy_control.m_proxy_mutex);
        if (m_proxy_control.usable.load(std::memory_order_seq_cst) == false)
        {
            m_proxy_control.m_proxy_cv.wait(lock, [this] {
                return this->m_proxy_control.usable.load(std::memory_order_seq_cst);
            });
        }
        else
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Proxy error : proxy already done ");
            control_channel->send_message(TestCommand::PROXY_ALREADY_DONE);
        }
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
    case fusion::TestCommand::FIELD_SETTER:
    {
        //     /************************************/
        //     // Field Setter.
        //     /************************************/

        control_channel->send_message(fusion::TestCommand::FIELD_SETTER);
        m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                             << ara::core::StringView("Field Setter METHOD CALL");
        this->fieldSetter();

        break;
    }
    case fusion::TestCommand::CALL_CALIBRATE_METHOD:
    {
        //     /************************************/
        //     // Asynchronous Method Call.
        //     /************************************/

        control_channel->send_message(fusion::TestCommand::CALL_CALIBRATE_METHOD);
        this->asyncMethodCall();
        m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                             << ara::core::StringView("CALIBRATE METHOD CALL");

        break;
    }
    default:
    {
        m_pLogger->LogError() << "Unknown command received from peer";
        break;
    }
    }

    flushLogger(); // flush the logger on used levels
}
} // namespace fusion
