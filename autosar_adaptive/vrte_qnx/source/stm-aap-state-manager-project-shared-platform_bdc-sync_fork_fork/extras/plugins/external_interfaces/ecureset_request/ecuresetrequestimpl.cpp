//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/ecureset_request/ecuresetrequestimpl.cpp
/// @brief     ECUResetRequest skeleton implementation
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "ecuresetrequestimpl.hpp"

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/simple_stringstream.hpp"

#include <ara/diag/diag_error_domain.h>

#include <chrono>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CEcuResetRequestImpl::CEcuResetRequestImpl(CIEventHandler&                f_eh,
                                           const ecucfg::CIConfigManager& f_ecucfg,
                                           const String                   f_port)
    : CIExternalInterface()
    , EcuResetRequest(ara::core::InstanceSpecifier(f_port))
    , m_eh(f_eh)
    , m_name("PLUGIN_ECU_RESET_REQUEST")
    , m_events([&](uint64_t f_event, const String& f_data) { handleEvent(f_event, f_data); },
               CLogger::Context::EH,
               "IF_EcuResetRequest",
               f_ecucfg.getDuration(String(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME),
                                    ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
    , m_promise{}
    , m_mutex{}
    , m_ecuresetResponseTimeout{f_ecucfg.getDuration(String(ecucfg::ECURESET_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME),
                                                     ecucfg::ECURESET_RESPONSE_TIMEOUT_DURATION_DEFAULT_VALUE)}
{
    static_cast<void>(LOG_DEBUG());

    // Start event processing thread
    m_events.start();

    // Register with Event Handler in order to get events from STM context
    EStdReturnType retCode{EStdReturnType::NOT_OK};
    retCode = m_eh.intRegisterAtEventHandler(*this, m_name, true);
    if (EStdReturnType::OK == retCode)
    {
        LOG_DEBUG() << " EcuResetRequest interface registered at EH";
    }
    else
    {
        LOG_ERROR() << " EcuResetRequest failed to register interface at EH";
    }

    // enable the DM to forward request messages to this handler
    auto res{Offer()};
    if (!res)
    {
        ara::core::ErrorCode error{res.Error()};
        LOG_ERROR() << "Offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

CEcuResetRequestImpl::~CEcuResetRequestImpl()
{
    static_cast<void>(LOG_DEBUG());

    // deregister at EH
    // since we're already dead, can't do much if deregistration fails
    static_cast<void>(m_eh.intRemoveClientAtEventHandler(*this, m_name, true));
}

void CEcuResetRequestImpl::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

void CEcuResetRequestImpl::handleEvent(const uint64_t f_event, const String& f_data)
{
    if (f_event == EV_SH_ALIVE_TOKEN)
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_name);
        return;
    }

    std::lock_guard<std::mutex> lock{m_mutex};
    if (m_requestActive)
    {
        switch (f_event)
        {
        case EV_OSM_ECUERS_ACCEPTED:
        case EV_EH_ECURR_ACCEPTED:
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            m_promise.set_value();
            m_requestActive = false;
        }
        break;
        case EV_OSM_ECUERS_REJECTED:
        case EV_EH_ECURR_REJECTED:
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

            ara::diag::DiagErrc error{ara::diag::DiagErrc::kRejected};
            if (f_data == "ResetTypeNotSupported")
            {
                error = ara::diag::DiagErrc::kResetTypeNotSupported;
            }
            else if (f_data == "CustomResetTypeNotSupported")
            {
                error = ara::diag::DiagErrc::kCustomResetTypeNotSupported;
            }
            m_promise.SetError(error);
            m_requestActive = false;
        }
        break;
        default:
            break;  // noop
        }
    }
}

/*RULECHECKER_comment(3, 1, check_cheap_to_copy_in_parameter,
"defined by AUTOSAR, analyzed with PWI #35605", true);*/
ara::core::Future<void> CEcuResetRequestImpl::EnableRapidShutdown(bool                           enable,
                                                                  const ara::diag::MetaInfo&     metaInfo,
                                                                  ara::diag::CancellationHandler cancellationHandler)
{
    static_cast<void>(LOG_INFO());

    static_cast<void>(metaInfo);
    static_cast<void>(cancellationHandler);  // not yet supported

    // Only allow a single request at a time.
    std::lock_guard<std::mutex> lock{m_mutex};
    if (m_requestActive)
    {
        ara::core::Promise<void, ara::core::ErrorCode> promise{};
        promise.SetError(ara::diag::DiagErrc::kRejected);
        return promise.get_future();
    }

    m_requestActive = true;
    m_promise       = ara::core::Promise<void, ara::core::ErrorCode>{};

    String data{"0"};
    if (enable)
    {
        data = "1";
    }

    m_eh.acceptEvent(EV_EH_ECUERS_REQUEST, data);

    return m_promise.get_future();
}

/*RULECHECKER_comment(6, 1, check_cheap_to_copy_in_parameter,
"defined by AUTOSAR, analyzed with PWI #35605", true);*/
/*RULECHECKER_comment(2, 1, check_max_parameters,
"defined by AUTOSAR, analyzed with PWI #35605", true);*/
ara::core::Future<void> CEcuResetRequestImpl::RequestReset(ara::diag::ResetRequestType       resetType,
                                                           ara::core::Optional<std::uint8_t> id,
                                                           const ara::diag::MetaInfo&        metaInfo,
                                                           ara::diag::CancellationHandler    cancellationHandler)
{
    // we have to cast 'idVal' to another type, or pytatoo will not be able to decode the 0xFF char.
    LOG_INFO() << "RequestReset resetType: " << static_cast<std::uint32_t>(resetType)
               << " idVal : " << static_cast<uint32_t>(id.value_or(255));

    static_cast<void>(metaInfo);
    static_cast<void>(cancellationHandler);  // not yet supported

    // Only allow a single request at a time.
    std::lock_guard<std::mutex> lock{m_mutex};
    if (m_requestActive)
    {
        ara::core::Promise<void, ara::core::ErrorCode> promise{};
        promise.SetError(ara::diag::DiagErrc::kRejected);
        return promise.get_future();
    }

    m_requestActive = true;
    m_promise       = ara::core::Promise<void, ara::core::ErrorCode>{};

    // Send Request to EcuResetRequest SEHfv
    SimpleStringStream<SimpleStringStream<>::MaxLogNumSizeAsChar> sstream{};
    sstream << static_cast<std::uint32_t>(resetType);
    m_eh.acceptEvent(EV_EH_ECURR_REQUEST, String{sstream.c_str()});

    return m_promise.get_future();
}

/*RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter,
"defined by AUTOSAR, analyzed with PWI #35605", true);*/
void CEcuResetRequestImpl::ExecuteReset(const ara::diag::MetaInfo& metaInfo)
{
    static_cast<void>(LOG_INFO());
    static_cast<void>(metaInfo);
    m_eh.acceptEvent(EV_EH_ECURR_EXEC_RESET);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
