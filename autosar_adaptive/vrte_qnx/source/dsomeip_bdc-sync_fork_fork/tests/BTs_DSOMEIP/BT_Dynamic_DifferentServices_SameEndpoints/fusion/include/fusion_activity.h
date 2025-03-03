//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/core/future.h"
#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface3_proxy.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "client_sock_utils.h"

#include <mutex>
#include <random>
#include <string>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif
namespace fusion
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER   = "METHODS: ";
constexpr auto FIELDS_HEADER    = "FIELDS: ";
constexpr auto EXCEPTION_HEADER = "APPLICATION_ERROR: ";

enum class TestCommand : char
{
    START                     = 'S',
    SEND_FIND_19              = '1',
    SEND_FIND_18              = '2',
    RECEIVED_OFFER_19         = '3',
    RECEIVED_OFFER_18         = '4',
    SEND_UPDATE_RATE_19       = '5',
    CALL_ADJUST               = '6',
    ADJUST_RECEIVED_CORRECTLY = '7',
    EXIT                      = 'E'
};
/*!
 *  \brief Class implementing fusion activity.
 *
 *  Fusion activity implementing function of data fusion.
 */
class FusionActivity
{
public:
    FusionActivity(ara::core::String logPrefix);

    /*!
     *  \brief Initializes fusion activity.
     *
     *  Initializes fusion activity. This is called during initialization of the runtime.
     */
    void init();

    /*!
     *  \brief deInitializes fusion activity.
     *
     *  deInitializes fusion activity. This is called during deinitialization of the runtime.
     */
    void deinit();

    /*!
     *  \brief Runs fusion activity.
     *
     *  Executable unit triggered to perform fusion activity.
     */
    void act();

    inline bool shouldQuit() const
    {
        return this->quit;
    }

    void serviceAvailabilityCallback(
        ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
        ara::com::FindServiceHandle)
    {
        std::for_each(handles.begin(),
                      handles.end(),
                      [this](aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType instance) -> void {
                          m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ")
                                               << instance.GetInstanceId().ToString() << std::string(" is available");
                      });
        if (!handles.empty())
        {
            std::unique_lock<std::mutex> lock(m_proxy_control.m_proxy_mutex);
            if (nullptr == m_proxy_control.m_proxy)
            {
                auto it = std::find_if(handles.begin(),
                                       handles.end(),
                                       [](const aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType& obj) -> bool {
                                           return 19 == static_cast<std::uint32_t>(obj.GetInstanceId().getInstanceId());
                                       });
                if (it != handles.end())
                {
                    m_proxy_control.m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(*it);
                    m_pLogger->LogInfo() << m_logPrefix.c_str()
                                         << std::string("Created proxy from handle with instance: ")
                                         << it->GetInstanceId().ToString();
                    m_proxy_control.usable.store(true, std::memory_order_seq_cst);
                    this->control_channel->send_message(TestCommand::RECEIVED_OFFER_19);
                }
            }
            lock.unlock();
            m_proxy_control.m_proxy_cv.notify_one();
        }
        else if (m_proxy_control.m_proxy != nullptr)
        {
            // proxy is still made but handles array is empty, reset the flag
            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Handles array is empty");
            m_proxy_control.usable.store(false, std::memory_order_seq_cst); // reset the flag
        }
    }

    void serviceAvailabilityCallback2(
        ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterface3Proxy::HandleType> handles,
        ara::com::FindServiceHandle)
    {
        std::for_each(handles.begin(),
                      handles.end(),
                      [this](aubist::com_app::proxy::RadarSwcInterface3Proxy::HandleType instance) -> void {
                          m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ")
                                               << instance.GetInstanceId().ToString() << std::string(" is available");
                      });
        if (!handles.empty())
        {
            std::unique_lock<std::mutex> lock(m_proxy_control2.m_proxy_mutex);
            if (nullptr == m_proxy_control2.m_proxy)
            {
                auto it = std::find_if(handles.begin(),
                                       handles.end(),
                                       [](const aubist::com_app::proxy::RadarSwcInterface3Proxy::HandleType& obj)
                                           -> bool {
                                           return 18 == static_cast<std::uint32_t>(obj.GetInstanceId().getInstanceId());
                                       });
                if (it != handles.end())
                {
                    m_proxy_control2.m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterface3Proxy>(*it);
                    m_pLogger->LogInfo() << m_logPrefix.c_str()
                                         << std::string("Created proxy from handle with instance: ")
                                         << it->GetInstanceId().ToString();
                    m_proxy_control2.usable.store(true, std::memory_order_seq_cst);
                    this->control_channel->send_message(TestCommand::RECEIVED_OFFER_18);
                }
            }
            lock.unlock();
            m_proxy_control2.m_proxy_cv.notify_one();
        }
        else if (m_proxy_control2.m_proxy != nullptr)
        {
            // proxy is still made but handles array is empty, reset the flag
            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Handles array is empty");
            m_proxy_control2.usable.store(false, std::memory_order_seq_cst); // reset the flag
        }
    }

    /*!
     * \brief Callback Received when the Field Update Rate is changed.
     *
     * Callback Received when the Field Update Rate is changed.
     */

    void updateRateReceived()
    {
        ara::log::LogStream logMsg{m_pLogger->LogVerbose()};

        ara::core::Result<std::size_t> freeSample = m_proxy_control.m_proxy->UpdateRate.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Callback: UpdateRate: FreeSample: ")
                             << freeSample.Value();

        m_proxy_control.m_proxy->UpdateRate.GetNewSamples(
            [this, &logMsg](ara::com::SamplePtr<uint32_t const> f) {
                if (f.Get() != nullptr)
                {
                    logMsg << m_logPrefix.c_str() << std::string(FIELDS_HEADER) << std::string("Callback: Sample: ")
                           << static_cast<std::uint32_t>(*f);
                }
                else
                {
                    logMsg << m_logPrefix.c_str() << std::string("Callback: No Sample");
                }
                logMsg.Flush();
            },
            1);

        freeSample = m_proxy_control.m_proxy->UpdateRate.GetFreeSampleCount();
        m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Remaining: ") << freeSample.Value();
    }

protected:
    template<typename T>
    struct proxy_control
    {
        std::mutex m_proxy_mutex;
        std::condition_variable m_proxy_cv;
        std::atomic<bool> usable{false};
        std::shared_ptr<T> m_proxy;
    };
    proxy_control<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy_control;
    proxy_control<aubist::com_app::proxy::RadarSwcInterface3Proxy> m_proxy_control2;
    std::unique_ptr<sock_utils::ClientSock> control_channel;

    bool quit{false};
    std::uint32_t m_sync_count;
    std::uint32_t m_async_count;
    std::uint32_t m_act_count;
    std::default_random_engine m_rand_eng;
    std::uniform_int_distribution<std::int16_t> m_ud_min_500_500;
    std::uniform_int_distribution<std::uint16_t> m_ud_5_30;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;
    ara::com::FindServiceHandle m_handle;
    ara::com::FindServiceHandle m_handle2;
    /*!
     * Asynchrnous Method Calls.
     *
     * \uptrace{SWS_CM_00197}
     * \uptrace{SWS_CM_00191}
     * \uptrace{SWS_CM_00195}
     * \uptrace{SWS_CM_00193}
     */
    void asyncMethodCall2();

    /*!
     * Synchrnous Method Calls.
     *
     * \uptrace{SWS_CM_00191}
     * \uptrace{SWS_CM_00195}
     * \uptrace{SWS_CM_00192}
     */
    void syncMethodCall();

    /*!
     * Subscribe to Update Rate Field.
     */
    void updateRateSubscription();

    /*!
     * Subscribe to Front Object Distance Field.
     */
    void frontObjectDistanceSubscription();

    /*!
     * Field Getter.
     */
    template<typename T>
    void fieldGetter(T proxy);

    /*!
     * Field Setter.
     */
    void fieldSetter();
};
} // namespace fusion
