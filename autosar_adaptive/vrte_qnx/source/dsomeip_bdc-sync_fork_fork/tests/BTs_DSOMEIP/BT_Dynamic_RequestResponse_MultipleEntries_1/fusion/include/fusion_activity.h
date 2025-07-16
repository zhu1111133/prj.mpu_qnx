//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <mutex>
#include <string>
#include <random>

#include "ara/log/logger.h"

#include "ara/core/future.h"
#include "aubist/com_app/radarswcinterface_proxy.h"
#include "aubist/com_app/radarswcinterface2_proxy.h"

namespace fusion
{
// Header of Methods Output Messages.
constexpr auto METHODS_HEADER    = "METHODS: ";
constexpr auto FIELDS_HEADER     = "FIELDS: ";
constexpr auto  EXCEPTION_HEADER = "APPLICATION_ERROR: ";

/*!
 *  \brief Class implementing fusion activity.
 *
 *  Fusion activity implementing function of data fusion.
 */
class FusionActivity {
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
        ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterface2Proxy::HandleType> handles,
        ara::com::FindServiceHandle);

 protected:
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
    std::shared_ptr<aubist::com_app::proxy::RadarSwcInterface2Proxy> m_proxy2;
    std::mutex m_proxy_mutex;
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
    void asyncMethodCall();
    void asyncMethodCall2();    

    /*!
     * Field Getter.
     */
    template<typename T>
    void fieldGetter(T proxy);
};
}  // namespace fusion
