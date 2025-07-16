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

    // Unsubscribe
    if (nullptr != m_proxy) {
        m_proxy->emptyEvent.Unsubscribe();
    }

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
}

void FusionActivity::act()
{
    static bool done{false};

    m_pLogger->LogInfo() << m_logPrefix.c_str()
                         << std::string("fusion act ") << m_act_count++;
    if (done) {
        return;
    }
    if (nullptr != m_proxy) 
    {
        if (m_proxy->emptyEvent.GetSubscriptionState() == ara::com::SubscriptionState::kNotSubscribed) {
            m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                        << ara::core::StringView("==== Subscribe to EmptyEvent ====");
            m_proxy->emptyEvent.Subscribe(1);
        }
        if (m_proxy->emptyEvent.GetSubscriptionState() == ara::com::SubscriptionState::kSubscribed) {
            ara::log::LogStream logMsg{m_pLogger->LogWarn()};

            m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str())
                        << ara::core::StringView("==== Trying to get samples for EmptyEvent ====");

            ara::core::Result<std::size_t> freeSample = m_proxy->emptyEvent.GetFreeSampleCount();
            if (freeSample.HasValue()) {
                m_pLogger->LogWarn() << m_logPrefix.c_str()
                                    << std::string("emptyEvent: FreeSample: OK")
                                    << freeSample.Value();
            } else {
                m_pLogger->LogWarn() << m_logPrefix.c_str()
                                    << std::string("emptyEvent: FreeSample: ! HasValue()");
            }

            m_proxy->emptyEvent.GetNewSamples(
                [this, &logMsg](ara::com::SamplePtr<aubist::com_app::types::EmptyStruct const> f) {
                    m_pLogger->LogWarn() << "Got new EmptyEvent sample";
                    if (f.Get() != nullptr) {
                        m_pLogger->LogInfo() << m_logPrefix.c_str() << "Received EmptyEvent";
                        m_proxy->emptyEvent.Unsubscribe();
                        m_proxy->StopFindService(m_handle);
                        done = true;
                    }
            }, 1);
        }
    }

    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogWarn()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
}  // namespace fusion
