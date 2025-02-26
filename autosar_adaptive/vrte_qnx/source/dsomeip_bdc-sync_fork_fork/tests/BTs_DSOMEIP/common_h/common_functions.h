//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef COMMON_FUNCTIONS_H
#define COMMON_FUNCTIONS_H

#include <string>

#include "ara/log/logger.h"

#include "ara/core/future.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/radarswcinterface3_proxy.h"

namespace fusion {

    // Header of Methods Output Messages.
    constexpr auto METHODS_HEADER    = "METHODS: ";
    constexpr auto FIELDS_HEADER     = "FIELDS: ";
    constexpr auto  EXCEPTION_HEADER = "APPLICATION_ERROR: ";

    template<typename T>
    struct proxy_control
    {
        std::mutex m_proxy_mutex;
        std::condition_variable m_proxy_cv;
        std::atomic<bool> usable{false};
        std::shared_ptr<T> m_proxy;
    };

    template<typename FusionActivity, typename MethodT, typename T, typename P>
    void asyncMethodCall(FusionActivity* fusion, MethodT& method, T message_received, P target_position)
    {
        // Calling "Adjust" method asynchronously (get() should not be used unless results are ready).
        auto adjust_future = method(target_position);
    
        fusion->m_pLogger->LogInfo() << fusion->m_logPrefix.c_str() << METHODS_HEADER
                            << std::string("Radar is adjusting position, you will be notified when done ...");
    
        adjust_future.then([=](auto result) {
            auto output_result = result.GetResult();
            if (output_result.HasValue())
            {
                auto adjust_output = output_result.Value();
                if ((adjust_output.success) && (adjust_output.effective_position.x == target_position.x)
                    && (adjust_output.effective_position.y == target_position.y)
                    && (adjust_output.effective_position.z == target_position.z))
                {
                    fusion->control_channel->send_message(static_cast<char>(message_received));
                    fusion->m_pLogger->LogInfo() << fusion->m_logPrefix.c_str() << METHODS_HEADER
                                        << std::string(
                                                "Adjusting position was successful, effective position is (")
                                        << std::string("x, y, z (") << adjust_output.effective_position.x << std::string(",")
                                        << adjust_output.effective_position.y << std::string(",")
                                        << adjust_output.effective_position.z << std::string(") )");
                }
                else
                {
                    fusion->m_pLogger->LogWarn()
                        << std::string(fusion->m_logPrefix.c_str()) << METHODS_HEADER
                        << std::string(
                            "Adjusting position was not successful, deviation from the target position is (")
                        << adjust_output.effective_position.x - target_position.x << std::string(",")
                        << adjust_output.effective_position.y - target_position.y << std::string(",")
                        << adjust_output.effective_position.z - target_position.z << std::string(")");
                }
                fusion->m_pLogger->LogInfo() << fusion->m_logPrefix.c_str() << METHODS_HEADER
                                    << std::string("Notification! Adjusting position has finished");
            }
            else
            {
                fusion->m_pLogger->LogWarn() << ara::core::StringView(fusion->m_logPrefix.c_str())
                                    << ara::core::StringView("Received a future with an error instead of a value") 
                                    << output_result.Error();
            }          
        });
    }

    template<typename FusionActivity, typename TProxy, typename S>
    void serviceAvailabilityCallback(
        FusionActivity* fusion,
        ara::com::ServiceHandleContainer<typename TProxy::HandleType> handles,
        ara::com::FindServiceHandle,
        proxy_control<TProxy> &proxy_control,
        S message_sent,
        uint32_t instance_id)
    {
        std::for_each(handles.begin(),
                        handles.end(),
                        [fusion](auto instance) -> void {
                            fusion->m_pLogger->LogInfo() << fusion->m_logPrefix.c_str() << std::string("Instance ")
                                                << instance.GetInstanceId().ToString() << std::string(" is available");
                        });
        if (!handles.empty())
        {
            std::unique_lock<std::mutex> lock(proxy_control.m_proxy_mutex);
            if (nullptr == proxy_control.m_proxy)
            {
                auto it = std::find_if(handles.begin(),
                                        handles.end(),
                                        [instance_id](const auto& obj) -> bool {
                                            return instance_id == static_cast<std::uint32_t>(obj.GetInstanceId().getInstanceId());
                                        });
                if (it != handles.end())
                {
                    proxy_control.m_proxy = std::make_shared<TProxy>(*it);
                    fusion->m_pLogger->LogInfo() << fusion->m_logPrefix.c_str()
                                            << std::string("Created proxy from handle with instance: ")
                                            << it->GetInstanceId().ToString();
                    proxy_control.usable.store(true, std::memory_order_seq_cst);
                    fusion->control_channel->send_message(message_sent);
                }
            }
            lock.unlock();
            proxy_control.m_proxy_cv.notify_one();
        }
        else if (proxy_control.m_proxy != nullptr)
        {
            fusion->m_pLogger->LogInfo() << fusion->m_logPrefix.c_str() << std::string("Handles array is empty");
            proxy_control.usable.store(false, std::memory_order_seq_cst); // reset the flag     
        }
    }

    template<typename FusionActivity, typename T>
    void fieldGetter(FusionActivity* fusion, T proxy)
    {
        ara::log::LogStream logMsgUpdate{fusion->m_pLogger->LogError()};
        // Use Getter to get the Field value.
        auto resultUpdateRate = proxy->UpdateRate.Get();
        try
        {
            auto futureStatus = resultUpdateRate.wait_for(std::chrono::milliseconds(100));
            if (futureStatus == ara::core::future_status::kReady)
            {
                logMsgUpdate << fusion->m_logPrefix.c_str() << FIELDS_HEADER << std::string(" getter Current Update Rate is ")
                            << resultUpdateRate.get();
            }
            else
            {
                fusion->m_pLogger->LogWarn() << fusion->m_logPrefix.c_str() << std::string("getter resultUpdateRate is not ready");
            }
        }
        catch (...)
        {
            fusion->m_pLogger->LogWarn() << fusion->m_logPrefix.c_str() << std::string("getter resultUpdateRate output is error");
        }
    }

} // end namespace fusion

namespace radar {

} // end namespace radar

#endif // COMMON_FUNCTIONS_H
