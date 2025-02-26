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
#include "aubist/com_app/types/impl_type_position.h"

const int loopInterval = 4000;  //loop interval

namespace fusion {

std::atomic<std::uint32_t> m_count{0};
std::atomic<std::uint32_t> m_bool{10};
std::atomic<std::uint32_t> m_field{0};

ara::core::Future<aubist::com_app::OutputHelper> fusionImpl::Helper(const uint32_t)
{
    m_pLogger->LogDebug() << m_logPrefix.c_str()
                         << std::string("fusionImpl::methodExecuteHelper");
    struct aubist::com_app::OutputHelper output;
    
    auto count = ++m_count;
    m_pLogger->LogDebug() << m_logPrefix.c_str() << "count: " << count;

    if ((count == 12) || (count % 2 != 0)) {
        auto eventBool=m_bool.load(std::memory_order_acquire);
        output.outParam=eventBool;
        ara::core::Promise<aubist::com_app::OutputHelper> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    } else {
        auto eventField=m_field.load(std::memory_order_acquire);
        output.outParam=eventField;
        ara::core::Promise<aubist::com_app::OutputHelper> promise;
        promise.set_value(std::move(output));
        return promise.get_future();
    }
}

FusionActivity::FusionActivity(ara::core::String logPrefix) :
    m_logPrefix(logPrefix) {
    m_pLogger->LogDebug() << m_logPrefix.c_str()
                          << std::string("object address")
                          << this;

	ara::com::InstanceIdentifier l_instance("20");
    m_skeleton.reset(new fusionImpl(l_instance));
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

    // Offering Service.
    m_skeleton->OfferService();
}

void FusionActivity::deinit() {
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                         << ara::core::StringView("enter deinit()");

    // Unsubscribe
    if (nullptr != m_proxy) {
        m_proxy->UpdateRate.Unsubscribe();
        m_proxy->brakeEvent.Unsubscribe();
    }

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);

    if (nullptr != m_skeleton) {
        m_skeleton.reset(nullptr);
    }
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

void FusionActivity::updateRateSubscription() {
    if (m_proxy->UpdateRate.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed) {
        // m_proxy got initialized via callback.
        ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};

        // Register event receive callback
        //m_proxy->UpdateRate.SetReceiveHandler([this]() {
        //    FusionActivity::updateRateReceived();
        //});
        
        m_proxy->UpdateRate.Subscribe(1);
    }
}

void FusionActivity::frontObjectDistanceSubscription() {
    if (m_proxy->FrontObjectDistance.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed) {
        // m_proxy got initialized via callback.
        ara::log::LogStream logMsgUpdate{m_pLogger->LogError()};

        // Register event receive callback
        //m_proxy->FrontObjectDistance.SetReceiveHandler([this]() {
        //    FusionActivity::frontObjectDistanceReceived();
        //});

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
    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("fusion");
    m_pLogger->LogError() << std::string("in act");

    std::lock_guard<std::mutex> lock(m_proxy_mutex);

    if (nullptr != m_proxy) 
    {
        auto count=m_count.load(std::memory_order_acquire);

        
        // SOMEIP Test
        if (count == 2)
        {
            m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                                 << ara::core::StringView("==== StopSubscribe ====");
            // stopsubscribe to event
            m_proxy->brakeEvent.Unsubscribe();

            m_proxy->UpdateRate.Unsubscribe();

        }else {
            if (m_proxy->brakeEvent.GetSubscriptionState() != ara::com::SubscriptionState::kNotSubscribed) 
            {
                ara::log::LogStream logMsg{m_pLogger->LogVerbose()};


                m_proxy->brakeEvent.GetNewSamples(
                    [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::RadarObjects const> f) {
                    if (f.Get() != nullptr) {
                        if (!f->active) {
                            m_bool.store(0, std::memory_order_release);
                            m_pLogger->LogInfo() << m_logPrefix.c_str()
                                                 << std::string("NOT active ");
                                                 
                        } else {
                            m_bool.store(1, std::memory_order_release); 
                            m_pLogger->LogInfo() << m_logPrefix.c_str()
                                                 << std::string("active ");
                                                 
                        }       
                    }
                }, 3);

            } else if(count == 4 || count == 0)
            {
                 m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("countt brake event") << count;
                // m_proxy got initialized via callback.
                // subscribe to event
                m_proxy->brakeEvent.Subscribe(3);

            }

            if (m_proxy->UpdateRate.GetSubscriptionState() != ara::com::SubscriptionState::kNotSubscribed) 
            {
                ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

                m_proxy->UpdateRate.GetNewSamples(
                    [this, &logMsg](ara::com::SamplePtr<uint32_t const> f) {
                    if (f.Get() != nullptr) {  
                        m_field.store(*f, std::memory_order_release);
                        m_pLogger->LogInfo() << m_logPrefix.c_str()
                                                << "m_field: " << *f;

                    }
                }, 1);

            } else if(count == 4 || count == 0)
            {
                 m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("countt UPDATERATE") << count;
                // m_proxy got initialized via callback.

                // subscribe to event
                m_proxy->UpdateRate.Subscribe(1);

            }
           
        }

    }

    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
}  // namespace fusion