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

namespace fusion
{
FusionActivity::FusionActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

template<typename TProxy>
void FusionActivity::serviceAvailabilityCallback(ara::com::ServiceHandleContainer<typename TProxy::HandleType> handles,
                                                 ara::com::FindServiceHandle,
                                                 proxy_control<TProxy>& proxy_control,
                                                 uint32_t instance_id)
{
    std::for_each(handles.begin(), handles.end(), [this](auto instance) -> void {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ") << instance.GetInstanceId().ToString()
                             << std::string(" is available");
    });
    if (!handles.empty())
    {
        std::unique_lock<std::mutex> lock(proxy_control.m_proxy_mutex);
        if (nullptr == proxy_control.m_proxy)
        {
            auto it = std::find_if(handles.begin(), handles.end(), [instance_id](const auto& obj) -> bool {
                return instance_id == static_cast<std::uint32_t>(obj.GetInstanceId().getInstanceId());
            });
            if (it != handles.end())
            {
                proxy_control.m_proxy = std::make_shared<TProxy>(*it);
                m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Created proxy from handle with instance: ")
                                     << it->GetInstanceId().ToString();
            }
        }
        lock.unlock();
        proxy_control.m_proxy_cv.notify_one();
    }
    else if (proxy_control.m_proxy != nullptr)
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Handles array is empty");
    }
}

void FusionActivity::init()
{
    std::this_thread::sleep_for(std::chrono::seconds(5));
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

        ara::com::InstanceIdentifier radarInstanceId("SOMEIP:19");

        auto serviceHandlesResult = aubist::com_app::proxy::RadarSwcInterfaceProxy::StartFindService(
            [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
                   ara::com::FindServiceHandle handle) {
                serviceAvailabilityCallback(std::move(handles), handle, m_proxy_control, 19);
            },
            radarInstanceId);

        if (!serviceHandlesResult.HasValue())
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Find proxy error ") << serviceHandlesResult.Error();
        }
        else
        {
            m_handle = serviceHandlesResult.Value();
        }
    }
    {
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init2()");

        ara::com::InstanceIdentifier radarInstanceId2("SOMEIP:18");

        auto serviceHandlesResult2 = aubist::com_app::proxy::RadarSwcInterface3Proxy::StartFindService(
            [this](ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterface3Proxy::HandleType> handles,
                   ara::com::FindServiceHandle handle) {
                serviceAvailabilityCallback(std::move(handles), handle, m_proxy_control2, 18);
            },
            radarInstanceId2);

        if (!serviceHandlesResult2.HasValue())
        {
            m_pLogger->LogError() << ara::core::StringView(m_logPrefix.c_str())
                                  << ara::core::StringView("Find proxy error2 ") << serviceHandlesResult2.Error();
        }
        else
        {
            m_handle2 = serviceHandlesResult2.Value();
        }
    }
}

void FusionActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopFindService
    aubist::com_app::proxy::RadarSwcInterfaceProxy::StopFindService(this->m_handle);
    aubist::com_app::proxy::RadarSwcInterface3Proxy::StopFindService(this->m_handle2);
}

void FusionActivity::flushLogger()
{
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogError()).Flush();
    ara::log::Sync();
}

void FusionActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("fusion");
    // Sleep forever as act would not do anything for this test
    std::this_thread::sleep_for(std::chrono::seconds(1000));
}
} // namespace fusion
