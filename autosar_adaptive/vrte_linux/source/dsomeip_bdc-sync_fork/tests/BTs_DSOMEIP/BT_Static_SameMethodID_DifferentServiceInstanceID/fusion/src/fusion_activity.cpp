//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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
#include "aubist/com_app/radarswcinterface3_proxy.h"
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
    {
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                          << std::string("enter init()");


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
    {
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                          << std::string("enter init2()");


    ara::com::InstanceIdentifier radarInstanceId2("18");

    auto serviceHandlesResult2 = aubist::com_app::proxy::RadarSwcInterface3Proxy::StartFindService(
        [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterface3Proxy::HandleType> handles,
               ara::com::FindServiceHandle handle) {
            FusionActivity::serviceAvailabilityCallback2(std::move(handles), handle);
        }, radarInstanceId2);

    if (!serviceHandlesResult2.HasValue())
    {
        m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                        << ara::core::StringView("Find proxy error2 ")
                        << serviceHandlesResult2.Error();
    }
    else
    {
        m_handle2 = serviceHandlesResult2.Value();
    }
    }
}


void FusionActivity::deinit() {
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                         << ara::core::StringView("enter deinit()");

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    aubist::com_app::proxy::RadarSwcInterface3Proxy::StopFindService(this->m_handle2);  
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

void FusionActivity::asyncMethodCall2() {
    // Calling "Adjust" method asynchronously (get() should not be used unless results are ready).
    // Set random target position from -500 to 500.
    aubist::com_app::types::Position target_position;
    target_position.x = 0x10203040;//m_ud_min_500_500(m_rand_eng);
    target_position.y = 0x11213141;//m_ud_min_500_500(m_rand_eng);
    target_position.z = 0x12223242;//m_ud_min_500_500(m_rand_eng);

    // Increment the counter.
    m_async_count++;

    // Get future.
    auto adjust_future2 = m_proxy2->Adjust2(target_position);


    m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                         << std::string("Radar2 is adjusting position, you will be notified when done ...");

    adjust_future2.then([&](ara::core::Future<aubist::com_app::OutputAdjust2> l_result2) {
        auto adjust_output2 = l_result2.get();
        if (adjust_output2.success)
        {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                                 << std::string(
                                        "!poll_mode. Adjusting position was successful, effective position is (")
                                 << std::string("x, y, z (") << adjust_output2.effective_position.x << std::string(",")
                                 << adjust_output2.effective_position.y << std::string(",")
                                 << adjust_output2.effective_position.z << std::string(") )");
        }
        else
        {
            m_pLogger->LogWarn()
                << std::string(m_logPrefix.c_str()) << METHODS_HEADER
                << std::string(
                       "!poll_mode. Adjusting position was not successful, deviation from the target position is (")
                << adjust_output2.effective_position.x - target_position.x << std::string(",")
                << adjust_output2.effective_position.y - target_position.y << std::string(",")
                << adjust_output2.effective_position.z - target_position.z << std::string(")");
        }
        m_pLogger->LogInfo() << m_logPrefix.c_str() << METHODS_HEADER
                             << std::string("Notification! Adjusting position has finished");
    });
}

template<typename T>
void FusionActivity::fieldGetter( T proxy) {
    ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};
    // Use Getter to get the Field value.
    auto resultUpdateRate = proxy->UpdateRate.Get();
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
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("fusion");
    m_pLogger->LogError() << std::string("in act");

    if ((nullptr != m_proxy) &&  (nullptr != m_proxy2)) {
        m_pLogger->LogError() << std::string("m_proxy not null in act");
        /************************************/
        // Field Getter.
        /************************************/
        this->fieldGetter(m_proxy);

        m_pLogger->LogError() << std::string("called fields");
        /************************************/
        // Asynchronous Methods Call.
        /************************************/
        this->asyncMethodCall();

        
        m_pLogger->LogError() << std::string("m_proxy2 not null in act");
        /************************************/
        // Field Getter.
        /************************************/
        this->fieldGetter(m_proxy2);

        m_pLogger->LogError() << std::string("called fields");
        /************************************/
        // Asynchronous Methods Call.
        /************************************/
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
