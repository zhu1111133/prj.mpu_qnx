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
    ara::com::InstanceIdentifier anyInstanceId(ara::com::AnyStringID);


    auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
               ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback(std::move(handles), handle);
        }, anyInstanceId);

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

void FusionActivity::asyncMethodCall() {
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

void FusionActivity::asyncMethodCall2() {
          // Increment the counter.
    m_sync_count2++;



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
    aubist::com_app::types::calibConfig configuration = "calibration_config_" + std::to_string(m_sync_count2);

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
        // Field Setter.
        /************************************/
        this->fieldSetter();

        m_pLogger->LogError() << std::string("called fields");
        /************************************/
        // Asynchronous Methods Call.
        /************************************/
        this->asyncMethodCall();
        sleep(1);
        this->asyncMethodCall2();
        
        std::this_thread::sleep_for(std::chrono::seconds(1000));

    }
    m_pLogger->LogError() << std::string("out of act");

    m_act_count++;

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
}  // namespace fusion
