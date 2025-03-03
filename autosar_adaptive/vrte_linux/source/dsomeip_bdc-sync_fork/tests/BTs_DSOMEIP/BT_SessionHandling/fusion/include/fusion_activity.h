//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO CORPORATION. All rights reserved.
//
//  This file is property of DENSO CORPORATION. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/core/future.h"
#include "ara/log/logger.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "client_sock_utils.h"

#include <mutex>
#include <random>
#include <string>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif

enum class TestCommand : char
{
    START          = 'S',
    SEND_ADJUST    = '1',
    ADJUST_OK      = '2',
    SEND_SUBSCRIBE = '3',
    EVENT_OK       = '5', 
    SEND_FIND      = '6',
    ADJUST_FAIL    = '7',
    EVENT_FAIL     = '8', 
    EXIT           = 'E'
};

namespace fusion
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER   = "METHODS: ";
constexpr auto FIELDS_HEADER    = "FIELDS: ";
constexpr auto EXCEPTION_HEADER = "APPLICATION_ERROR: ";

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

    /*!
     *  \brief Callback to change to radar service offer changes.
     *
     *  Callback executed whenever a change for radar service offers happen.
     *
     */
    void serviceAvailabilityCallback(
        ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
        ara::com::FindServiceHandle)
    {
        for (auto it : handles)
        {
            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("Instance ") << it.GetInstanceId().ToString()
                                 << std::string(" is available");
        }
        if (handles.size() > 0)
        {
            std::lock_guard<std::mutex> lock(m_proxy_mutex);
            if (nullptr == m_proxy)
            {
                for (auto it : handles)
                {
                    // Search for Service instance Id is 19. If found, create proxy Object accordingly.
                    if (19 == static_cast<std::uint32_t>(it.GetInstanceId()))
                    {
                        m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>(it);
                        m_pLogger->LogInfo()
                            << m_logPrefix.c_str() << std::string("Created proxy from handle with instance: ")
                            << it.GetInstanceId().ToString();
                    }
                }
            }
        }
    }

    template<typename eventType>
    void WaitForEventSubscription(eventType& event, size_t secondsToWait = 100u)
    {
        size_t noOfSubscriptionChecks = 0u;
        size_t amountOfChecks         = secondsToWait * 10u;
        while ((noOfSubscriptionChecks < amountOfChecks)
               && (ara::com::SubscriptionState::kSubscribed != event.GetSubscriptionState()))
        {
            noOfSubscriptionChecks++;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("noOfSubscriptionChecks:")
                                 << noOfSubscriptionChecks;
        }
        if (noOfSubscriptionChecks == amountOfChecks)
        {
            m_pLogger->LogError() << m_logPrefix.c_str() << std::string("Subscribtion failed, waited for ")
                                  << secondsToWait << " seconds.";
        }
    }
    bool shouldQuit() const
    {
        return this->quit;
    }

protected:
    bool quit{false};
    std::unique_ptr<sock_utils::ClientSock> control_channel;
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    std::mutex m_proxy_mutex;
    std::uint32_t m_async_count;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger = &(
        ara::log::CreateLogger("ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose));
    ara::com::FindServiceHandle m_handle;
    /*!
     * Asynchrnous Method Calls.
     *
     * \uptrace{SWS_CM_00197}
     * \uptrace{SWS_CM_00191}
     * \uptrace{SWS_CM_00195}
     * \uptrace{SWS_CM_00193}
     */
    void asyncMethodCall(uint32_t stringSize);

    /*!
     * Event Receive.
     */
    void eventReceive();

};
} // namespace fusion
