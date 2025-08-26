#include <future>
#include "fusion_activity.h"
#include <stdint.h>
#include <iomanip>
#include <cstdlib>
#include <exception>
#include <cassert>
#include <iostream>
#include <sstream>
#include <thread>
using std::this_thread::sleep_for;
#include <chrono>

// includes for used services
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/types/impl_type_position.h"

const int loopInterval = 4000;  //loop interval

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

// Enable only StartFindService
    ara::com::InstanceIdentifier radarInstanceId("19");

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
}

void FusionActivity::deinit() {
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                         << ara::core::StringView("enter deinit()");

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
}

void FusionActivity::asyncMethodCallUDP() {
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

    adjust_future.then([&](ara::core::Future<aubist::com_app::OutputAdjust> l_result) {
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


void FusionActivity::asyncMethodCallTCP() {
          // Increment the counter.
    m_sync_count++;



    // Prepare the fusion variant.
    aubist::com_app::types::FusionVariant variant;
    if ((m_sync_count % 3) == 0) {
        variant = 1;
    } else if ((m_sync_count % 5) == 0) {
        variant = 2;
    } else if ((m_sync_count % 7) == 0) {
        variant = 3;
    } else {
        variant = 4;
    }

    // Prepare the calibration configuration string.
    aubist::com_app::types::calibConfig configuration = "calibration_config_" + std::to_string(m_sync_count);

    // Calling "Calibrate" method synchronously (Set() should be used).
    auto calibrate_future = m_proxy->Calibrate(configuration, variant);

    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << METHODS_HEADER
                         << std::string("Radar is calibrating, please wait ...");

    try {
        auto futureStatus = calibrate_future.wait_for(std::chrono::milliseconds(10000));
        if (futureStatus == ara::core::future_status::kReady) {

            m_pLogger->LogInfo() << m_logPrefix.c_str()
                                 << METHODS_HEADER
                                 << std::string("Calibration was successful");
        } else {
            m_pLogger->LogWarn() << m_logPrefix.c_str()
                                 << std::string("calibrate_future is not ready");
        }
    } catch (...){
        m_pLogger->LogWarn() << m_logPrefix.c_str()
                             << std::string("calibrate_output is error");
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



void FusionActivity::fieldSetter() {
    ara::log::LogStream logMsg{m_pLogger->LogVerbose()};
        // Use Setter to reset the Field value.
        auto resultUpdateRate = m_proxy->UpdateRate.Set(0);

        try {
            auto futureStatus = resultUpdateRate.wait_for(std::chrono::milliseconds(10000));
            if (futureStatus == ara::core::future_status::kReady) {
                logMsg << m_logPrefix.c_str()
                       << FIELDS_HEADER
                       << std::string(" setter Current Update Rate is ")
                       << resultUpdateRate.get();
            } else {
                m_pLogger->LogWarn() << m_logPrefix.c_str()
                                     << std::string("setter resultUpdateRate is not ready");
            }
        } catch (...) {
            m_pLogger->LogWarn() << m_logPrefix.c_str()
                                 << std::string("setter resultUpdateRate output is error");
        }
    
        std::uint16_t distance = 0x1234;
        // Use Setter to reset the Field value.
        auto resultObjectDetectionLimit = m_proxy->ObjectDetectionLimit.Set(distance);

        try {
            auto futureStatus = resultObjectDetectionLimit.wait_for(std::chrono::milliseconds(10000));
            if (futureStatus == ara::core::future_status::kReady) {
                logMsg << m_logPrefix.c_str()
                       << FIELDS_HEADER
                       << std::string(" setter Current ObjectDetectionLimit Distance is ")
                       << resultObjectDetectionLimit.get();
            } else {
                m_pLogger->LogWarn() << m_logPrefix.c_str()
                                     << std::string("setter resultObjectDetectionLimit is not ready");
            }
        } catch (...) {
            m_pLogger->LogWarn() << m_logPrefix.c_str()
                                 << std::string("setter resultObjectDetectionLimit output is error");
        }
    
}


void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("fusion");
    m_pLogger->LogError() << std::string("in act");
    if (nullptr != m_proxy) {
        m_pLogger->LogError() << std::string("m_proxy not null in act");
        /************************************/
        // Field Setter and Field Getter
        /************************************/
        this->fieldSetter();

        this->fieldGetter();

        m_pLogger->LogError() << std::string("called fields");
        /*****************************************/
        // Asynchronous TCP and UDP Methods Call.
        /*****************************************/
        this->asyncMethodCallTCP();
        
        this->asyncMethodCallUDP();

        std::this_thread::sleep_for(std::chrono::seconds(1000));

    }
    m_pLogger->LogError() << std::string("out of act");

    m_act_count++;

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
}  // namespace fusion
