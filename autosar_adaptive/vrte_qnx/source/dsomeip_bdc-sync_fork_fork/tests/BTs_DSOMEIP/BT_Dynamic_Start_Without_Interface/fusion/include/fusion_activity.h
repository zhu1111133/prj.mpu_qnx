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
#include "common_functions.h"

#include <ara/log/sync.h>
#include <mutex>
#include <random>
#include <string>

namespace fusion
{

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
    template<typename TProxy>
    void serviceAvailabilityCallback(ara::com::ServiceHandleContainer<typename TProxy::HandleType> handles,
                                     ara::com::FindServiceHandle,
                                     proxy_control<TProxy>& proxy_control,
                                     uint32_t instance_id);

    void flushLogger();

protected:
    proxy_control<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy_control;
    proxy_control<aubist::com_app::proxy::RadarSwcInterface3Proxy> m_proxy_control2;
    // Prefix of log
    ara::core::String m_logPrefix;
    // Pointer to Logger
    ara::log::Logger* m_pLogger;
    ara::com::FindServiceHandle m_handle;
    ara::com::FindServiceHandle m_handle2;
};
} // namespace fusion
