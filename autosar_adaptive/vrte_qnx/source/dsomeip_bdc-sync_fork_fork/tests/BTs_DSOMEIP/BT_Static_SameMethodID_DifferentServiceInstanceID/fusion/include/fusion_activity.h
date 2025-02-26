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
    START                        = 'S',
    SEND_FIND_19                 = '1',
    SEND_FIND_18                 = '2',
    CREATED_PROXY_19             = '3',
    CREATED_PROXY_18             = '4',
    SEND_UPDATE_RATE_19          = '5',
    CALL_ADJUST_18               = '6',
    ADJUST_18_RECEIVED_CORRECTLY = '7',
    CALL_ADJUST_19               = '8',
    ADJUST_19_RECEIVED_CORRECTLY = '9',
    SEND_UPDATE_RATE_18          = 'A',
    EXIT                         = 'E'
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

    /*!
     *  \brief Callback to change to radar service offer changes.
     *
     *  Callback executed whenever a change for radar service offers happen.
     *
     */
    void serviceAvailabilityCallback(
        ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
        ara::com::FindServiceHandle);

    void serviceAvailabilityCallback2(
        ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterface3Proxy::HandleType> handles,
        ara::com::FindServiceHandle);

    inline bool shouldQuit() const
    {
        return this->quit;
    }

    void flushLogger();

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
    std::uint32_t m_async_count;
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
    void asyncMethodCall();
    void asyncMethodCall2();
    /*!
     * Field Getter.
     */
    template<typename T>
    void fieldGetter(T proxy);
};
} // namespace fusion
