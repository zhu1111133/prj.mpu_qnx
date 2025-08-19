//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/ecureset_request/ecuresetrequestimpl.cpp
/// @brief     ECUResetRequest skeleton implementation
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "ecuresetrequestimpl.hpp"

// Event Handler connection
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
// Event definition for this interface
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "bosch/vrte/stm/thread.hpp"

#include "ara/diag/diag_error_domain.h"
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <chrono>
#include <thread>

using namespace ara::diag;
namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
/// Unique name of the interface plugin
static constexpr const char* g_InterfacePluginName = "PLUGIN_ECU_RESET_REQUEST";

CEcuResetRequestImpl::CEcuResetRequestImpl(CIEventHandler&                    f_eh,
                                           const ecucfg::CIConfigManager&     f_ecucfg,
                                           const std::string                  f_port,
                                           persistency::CIPersistencyHandler& f_persistency)
    : EcuResetRequest(ara::core::InstanceSpecifier(f_port))
    , m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_events(std::bind(&CEcuResetRequestImpl::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "IF_EcuResetRequest",
               f_ecucfg.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
    , m_persistency(f_persistency)
{
    static_cast<void>(LOG_DEBUG());

    // Start event processing thread
    m_events.start();

    // Register with Event Handler in order to get events from STM context
    auto retCode = m_eh.intRegisterAtEventHandler(*this, std::string(g_InterfacePluginName), true);
    if (EStdReturnType::OK == retCode)
    {
        LOG_DEBUG() << " EcuResetRequest interface registered at EH";
    }
    else
    {
        LOG_ERROR() << " EcuResetRequest failed to register interface at EH";
    }
    // enable the DM to forward request messages to this handler
    // Since there is nothing we can do if an error occurs, ignore it.
    (void)Offer();

    if (m_persistency.isRapidShutdownEnabled())
    {
        m_eh.acceptEvent(EV_EH_ECUERS_REQUEST, std::string("1"));
    }
    else
    {
        m_eh.acceptEvent(EV_EH_ECUERS_REQUEST, std::string("0"));
    }
    loadConfiguration();
}

CEcuResetRequestImpl::~CEcuResetRequestImpl()
{
    static_cast<void>(LOG_DEBUG());

    // deregister at EH
    static_cast<void>(
        m_eh.intRemoveClientAtEventHandler(*this, std::string(g_InterfacePluginName),
                                           true));  // since we're already dead, can't do much if deregistration fails
}

void CEcuResetRequestImpl::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    m_events.push(f_event, f_data);
}

void CEcuResetRequestImpl::handleEvent(const uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_OSM_ECUERS_ACCEPTED:
    case EV_EH_ECURR_ACCEPTED:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

        // Notify the new incoming event
        std::lock_guard<std::mutex> lck(m_cvRespMutex);
        m_respCheck    = true;
        m_respAccepted = true;
        m_cv.notify_one();
    }
    break;
    case EV_OSM_ECUERS_REJECTED:
    case EV_EH_ECURR_REJECTED:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

        std::lock_guard<std::mutex> lck(m_cvRespMutex);
        m_respCheck     = true;
        m_respAccepted  = false;
        m_responseValue = f_data;
        m_cv.notify_one();
    }
    break;
    case EV_SH_ALIVE_TOKEN:
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, std::string(g_InterfacePluginName));
    }
    break;
    default:
        break;
    }
}

bool CEcuResetRequestImpl::waitForThread(std::chrono::milliseconds f_timeout)
{
    std::unique_lock<std::mutex> lock(m_erscvMutex);
    return m_erscv.wait_for(lock, f_timeout, [this]() { return m_ersThreadStarted; });
}

// RULECHECKER_comment(2, 1, check_parameter_name_match, "Parameter unused. See PWI #27098", false);
ara::core::Future<void> CEcuResetRequestImpl::EnableRapidShutdown(bool enable,
                                                                  const MetaInfo& /*metaInfo*/,
                                                                  CancellationHandler cancellationHandler)
{
    static_cast<void>(LOG_DEBUG());
    ara::core::Promise<void, ara::core::ErrorCode> promise;
    m_respAccepted = false;

    auto responseValue = ara::diag::DiagErrc::kRejected;
    m_ersThreadStarted = false;

    std::string eventData{""};

    if (enable)
    {
        eventData = "1";
    }
    else
    {
        eventData = "0";
    }

    if (cancellationHandler.IsCanceled())
    {
        LOG_DEBUG() << "Current Monitor is canceled";
    }

    CThread waitThread("EcuResetRequestImpl_Ref", "EcuResetRequestImpl");
    auto    ret = waitThread.start([&]() {
        std::unique_lock<std::mutex> lock(m_erscvMutex);
        m_ersThreadStarted = true;
        lock.unlock();
        std::unique_lock<std::mutex> lck(m_cvRespMutex);
        m_respCheck = false;
        if (m_cv.wait_for(lck, m_ecuresetResponseTimeout, [this]() { return m_respCheck; }))
        {
            if (m_respAccepted)
            {
                m_persistency.changeRapidShutdownFlag(enable);
                promise.set_value();
            }
            else
            {
                if (m_responseValue == "ResetTypeNotSupported")
                {
                    responseValue = ara::diag::DiagErrc::kResetTypeNotSupported;
                }

                promise.SetError(responseValue);
            }
        }
    });
    if (!ret)
    {
        LOG_ERROR() << "Could not start wait thread";
        responseValue = ara::diag::DiagErrc::kFailed;
        promise.SetError(responseValue);
        return promise.get_future();
    }
    // Send Request to FSM Manager
    if (waitForThread(std::chrono::milliseconds(50)))
    {
        m_eh.acceptEvent(EV_EH_ECUERS_REQUEST, eventData);
    }

    waitThread.join();

    return promise.get_future();
}

// RULECHECKER_comment(3, 1, check_parameter_name_match, "Parameter unused. See PWI #27098", false);
ara::core::Future<void> CEcuResetRequestImpl::RequestReset(ResetRequestType                  resetType,
                                                           ara::core::Optional<std::uint8_t> id,
                                                           const MetaInfo& /*metaInfo*/,
                                                           CancellationHandler cancellationHandler)
{
    static_cast<void>(LOG_DEBUG());
    ara::core::Promise<void, ara::core::ErrorCode> promise;
    m_respAccepted = false;
    // Custom IDs are not yet defined.
    auto idVal = id.value_or(255);
    LOG_DEBUG() << "RequestReset resetType: " << static_cast<std::uint32_t>(resetType) << " idVal : " << idVal;

    // convert to string in order to send it as event payload
    std::string rstType = std::to_string(static_cast<uint32_t>(resetType));

    auto responseValue = ara::diag::DiagErrc::kRejected;

    if (cancellationHandler.IsCanceled())
    {
        LOG_DEBUG() << "Current Monitor is canceled";
    }

    CThread waitThread("EcuResetRequestImpl_Ref", "EcuResetRequestImpl");
    // Wait for the answer from STM
    /// @todo Check if DIAG implementation is ready to use the behaviour of future/promise in order to remove this
    // synchronous task. The promise can be saved and then set it the handleEvent function.
    auto ret = waitThread.start([&]() {
        std::unique_lock<std::mutex> lck(m_cvRespMutex);
        m_respCheck = false;
        if (m_cv.wait_for(lck, m_ecuresetResponseTimeout, [this]() { return m_respCheck; }))
        {
            if (m_respAccepted)
            {
                promise.set_value();
            }
            else
            {
                if (m_responseValue == "ResetTypeNotSupported")
                {
                    responseValue = ara::diag::DiagErrc::kResetTypeNotSupported;
                }
                else if (m_responseValue == "CustomResetTypeNotSupported")
                {
                    responseValue = ara::diag::DiagErrc::kCustomResetTypeNotSupported;
                }

                promise.SetError(responseValue);
            }
        }
        else  // no response arrived from before timeout expiration, do nothing else.
        {
            LOG_WARN() << "No response arrived from EH before timeout, considering ECUResetRequest as kRequestFailed";
            responseValue = ara::diag::DiagErrc::kRequestFailed;
            promise.SetError(responseValue);
        }
    });
    if (!ret)
    {
        LOG_ERROR() << "Could not start wait thread";
        responseValue = ara::diag::DiagErrc::kFailed;
        promise.SetError(responseValue);
        return promise.get_future();
    }
    // Send Request to EcuResetRequest SEHfv
    m_eh.acceptEvent(EV_EH_ECURR_REQUEST, rstType);

    waitThread.join();

    return promise.get_future();
}

// RULECHECKER_comment(1, 1, check_parameter_name_match, "Parameter unused. See PWI #27098", false);
void CEcuResetRequestImpl::ExecuteReset(const MetaInfo& /*metaInfo*/)
{
    static_cast<void>(LOG_DEBUG());
    m_eh.acceptEvent(EV_EH_ECURR_EXEC_RESET);
}

void CEcuResetRequestImpl::loadConfiguration()
{
    static_cast<void>(LOG_DEBUG());
    // load the value ecuresetResponseTimeoutDuration from arxml configuration files
    std::string ecuresetResponseTimeoutDuration = "";
    if (m_ecucfg.getStmConfigParameter(ecuresetResponseTimeoutDuration,
                                       ecucfg::ECURESET_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME,
                                       ecucfg::SHORTNAME_MACHINE, ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION))
    {
        uint32_t value = 0;
        if (ToUint32(ecuresetResponseTimeoutDuration, value))
        {
            LOG_DEBUG() << "Loading ecuresetResponseTimeoutDuration value from the configuration file "
                        << ecuresetResponseTimeoutDuration << " seconds";
            m_ecuresetResponseTimeout = std::chrono::milliseconds(value * 1000);
        }
        else
        {
            LOG_ERROR() << "Converting ecuresetResponseTimeoutDuration value to uint32_t failed.";
        }
    }
    else
    {
        LOG_DEBUG() << "Loading ecuresetResponseTimeoutDuration value from the default value";
    }
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
