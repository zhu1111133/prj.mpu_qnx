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
#include "aubist/com_app/types/impl_type_position.h"
#include "client_sock_utils.h"
#include "common_functions.h"

#include <ara/log/sync.h>
#include <mutex>
#include <random>
#include <string>

#ifndef EVENT_DRIVEN
#    define EVENT_DRIVEN
#endif
namespace fusion
{
using namespace std::chrono_literals;

enum class TestCommand : char
{
    START              = 'S',
    SEND_FIND_19       = '1',
    SEND_FIND_18       = '2',
    RECEIVED_OFFER_19  = '3',
    RECEIVED_OFFER_18  = '4',
    CALL_GETTER        = '5',
    CALL_ADJUST_19     = '6',
    ADJUST_RECEIVED_19 = '7',
    EXIT               = 'E'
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
    template<typename FusionActivity, typename TProxy, typename S>
    friend void serviceAvailabilityCallback(FusionActivity* fusion,
                                            ara::com::ServiceHandleContainer<typename TProxy::HandleType> handles,
                                            ara::com::FindServiceHandle,
                                            proxy_control<TProxy>& proxy_control,
                                            S message_sent,
                                            uint32_t instance_id);

    inline bool shouldQuit() const
    {
        return this->quit;
    }

    void flushLogger();

protected:
    proxy_control<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy_control;
    proxy_control<aubist::com_app::proxy::RadarSwcInterface3Proxy> m_proxy_control2;
    std::unique_ptr<sock_utils::ClientSock> control_channel;

    bool quit{false};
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
    template<typename FusionActivity, typename MethodT, typename T, typename P>
    friend void asyncMethodCall(FusionActivity* fusion, MethodT& method, T message_received, P target_position);
    /*!
     * Field Getter.
     */
    template<typename FusionActivity, typename T>
    friend void fieldGetter(FusionActivity* fusion, T proxy);
};
} // namespace fusion
