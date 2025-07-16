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

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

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
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    control_channel->send_message(fusion::TestCommand::EXIT);
}

void FusionActivity::asyncMethodCallUDP()
{
    // Calling "Adjust" method asynchronously (get() should not be used unless results are ready).
    // Set random target position from -500 to 500.
    aubist::com_app::types::Position target_position;
    target_position.x = 0x10203040; // m_ud_min_500_500(m_rand_eng);
    target_position.y = 0x11213141; // m_ud_min_500_500(m_rand_eng);
    target_position.z = 0x12223242; // m_ud_min_500_500(m_rand_eng);

    // Get future.
    auto adjust_future = m_proxy_control.m_proxy->Adjust(target_position);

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

void FusionActivity::asyncMethodCallTCP()
{
    // Prepare the fusion variant.
    aubist::com_app::types::FusionVariant variant;
    variant = 4;

    // Prepare the calibration configuration string.
    aubist::com_app::types::calibConfig configuration = "calibration_config_" + std::to_string(1);

    // Calling "Calibrate" method synchronously (Set() should be used).
    auto calibrate_future = m_proxy_control.m_proxy->Calibrate(configuration, variant);

    m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                         << std::string("Radar is calibrating, please wait ...");

    try
    {
        auto futureStatus = calibrate_future.wait_for(std::chrono::milliseconds(10000));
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

void FusionActivity::fieldGetter()
{
    ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};
    // Use Getter to get the Field value.
    bool proxyDone{this->m_proxy_control.usable.load(std::memory_order_seq_cst)};
    if (proxyDone)
    {
        auto resultUpdateRate = m_proxy_control.m_proxy->UpdateRate.Get();
        try
        {
            auto futureStatus = resultUpdateRate.wait_for(std::chrono::milliseconds(10000));
            if (futureStatus == ara::core::future_status::kReady)
            {
                logMsgUpdate << m_logPrefix.c_str() << FIELDS_HEADER << std::string(" getter Current Update Rate is ")
                             << resultUpdateRate.get();
            }
            else
            {
                m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("getter resultUpdateRate is not ready");
            }
        }
        catch (...)
        {
            m_pLogger->LogWarn() << m_logPrefix.c_str() << std::string("getter resultUpdateRate output is error");
        }

        ara::log::LogStream logMsgDistance{m_pLogger->LogVerbose()};
        // Use Getter to get the Field value.
        auto resultRearObjectDistance = m_proxy_control.m_proxy->RearObjectDistance.Get();
        try
        {
            auto futureStatus = resultRearObjectDistance.wait_for(std::chrono::milliseconds(10000));
            if (futureStatus == ara::core::future_status::kReady)
            {
                logMsgDistance << m_logPrefix.c_str() << FIELDS_HEADER
                               << std::string(" getter Current Rear Object Distance is ")
                               << resultRearObjectDistance.get();
            }
            else
            {
                m_pLogger->LogWarn() << m_logPrefix.c_str()
                                     << std::string("getter resultRearObjectDistance is not ready");
            }
        }
        catch (...)
        {
            m_pLogger->LogWarn() << m_logPrefix.c_str()
                                 << std::string("getter resultRearObjectDistance output is error");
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
            m_pLogger->LogWarn() << m_logPrefix.c_str()
                                 << std::string("setter resultObjectDetectionLimit output is error");
        }
    }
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
        // Enable only StartFindService
        ara::com::InstanceIdentifier radarInstanceId("SOMEIP:19");

        auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
            [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
                   ara::com::FindServiceHandle handle) {
                FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
            },
            radarInstanceId);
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
        /************************************/
        // Field Setter.
        /************************************/
        control_channel->send_message(fusion::TestCommand::FIELD_SETTER);
        m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                             << ara::core::StringView("Field Setter METHOD CALL");
        this->fieldSetter();
        break;
    }
    case fusion::TestCommand::FIELD_GETTER:
    {
        /************************************/
        // Field Getter.
        /************************************/
        control_channel->send_message(fusion::TestCommand::FIELD_GETTER);
        m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                             << ara::core::StringView("Field Getter METHOD CALL");
        this->fieldGetter();
        break;
    }
    case fusion::TestCommand::CALL_CALIBRATE_METHOD:
    {
        /*****************************************/
        // Asynchronous Method Call TCP.
        /*****************************************/
        control_channel->send_message(fusion::TestCommand::CALL_CALIBRATE_METHOD);
        this->asyncMethodCallTCP();
        m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                             << ara::core::StringView("CALIBRATE METHOD CALL TCP");
        break;
    }
    case fusion::TestCommand::CALL_SECOND_CALIBRATE_METHOD:
    {
        /*****************************************/
        // Asynchronous Method Call UDP.
        /*****************************************/
        control_channel->send_message(fusion::TestCommand::CALL_SECOND_CALIBRATE_METHOD);
        this->asyncMethodCallUDP();
        m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                             << ara::core::StringView("CALIBRATE METHOD CALL UDP");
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
