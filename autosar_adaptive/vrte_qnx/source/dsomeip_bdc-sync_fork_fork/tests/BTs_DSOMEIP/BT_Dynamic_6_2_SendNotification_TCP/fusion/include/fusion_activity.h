//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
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
    START_TEST                 = 'S',
    SEND_SUBSCRIBE             = '1',
    SEND_UNSUBSCRIBE           = '2',
    SEND_NOTIFICATION_SETUP    = '3',
    RECEIVED_OFFER             = '4',
    SEND_FIND                  = '5',
    EXIT                       = 'E'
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

    void parkingBrakeEventReceived();
    /*!
     * \brief Callback Received when the Field Update Rate is changed.
     *
     * Callback Received when the Field Update Rate is changed.
     */

    void updateRateReceived();

    inline bool shouldQuit() const
    {
        return this->quit;
    }

protected:
    struct proxy_control
    {
        std::mutex proxy_mutex;
        std::condition_variable proxy_cv;
        std::atomic<bool> usable{false};
        std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> proxy;
    } m_proxy_control;
    std::unique_ptr<sock_utils::ClientSock> control_channel;
    bool quit{false};
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;
    ara::com::FindServiceHandle m_handle;
    void flush();
};
} // namespace fusion
