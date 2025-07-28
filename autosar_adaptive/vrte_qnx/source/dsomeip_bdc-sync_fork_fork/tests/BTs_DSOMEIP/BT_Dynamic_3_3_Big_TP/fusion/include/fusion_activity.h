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
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "client_sock_utils.h"

#include <ara/log/sync.h>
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

/*!
 *  \brief Class implementing fusion activity.
 *
 *  Fusion activity implementing function of data fusion.
 */

enum class TestCommand : char
{
    START_TEST           = 'S',
    SEND_METHODS_GETTER  = '1',
    SEND_METHOD_ADJUST   = '2',
    SEND_METHOD_SEGMENT  = '3',
    SEND_METHOD_ADJUST_2 = '4',
    FIND_SERVICE         = '5',
    ADJUST_RESPONSE_OK   = '6',
    RECEIVED_OFFER       = '7',
    EXIT                 = 'E',
};
class FusionActivity
{
public:
    explicit FusionActivity(ara::core::String logPrefix);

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

    inline bool shouldQuit() const
    {
        return this->quit;
    }

protected:
    std::unique_ptr<sock_utils::ClientSock> control_channel;
    bool quit{false};
    struct proxy_control
    {
        std::mutex m_proxy_mutex;
        std::condition_variable m_proxy_cv;
        std::atomic<bool> usable{false};
        std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    } m_proxy_control;
    std::uint32_t m_async_count;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;
    ara::com::FindServiceHandle m_handle;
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
    void fieldGetter();

    /*!
     * Asynchrnous Segment Calls.
     *
     * \uptrace{SWS_CM_10457}
     */
    void asyncSegmentCall();
};
} // namespace fusion
