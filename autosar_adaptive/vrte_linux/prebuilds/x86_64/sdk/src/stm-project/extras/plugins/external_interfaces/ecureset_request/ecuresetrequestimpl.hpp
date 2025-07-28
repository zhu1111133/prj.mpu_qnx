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
/// @file      extras/plugins/external_interfaces/ecureset_request/ecuresetrequestimpl.hpp
/// @brief     ECUResetRequest skeleton header
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef ECURESETREQUESTIMPL_HPP_INCLUDED
#define ECURESETREQUESTIMPL_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"

#include "ara/core/promise.h"
#include "ara/diag/cancellation_handler.h"
#include "ara/diag/ecu_reset_request.h"
#include "ara/diag/meta_info.h"
#include "ecuresetrequestpersistency.hpp"

#include <condition_variable>
#include <mutex>
#include <string>

using namespace ara::diag;
namespace bosch
{
namespace vrte
{
namespace stm
{
namespace persistency
{
class CIPersistencyHandler;
}

namespace eh
{

class CIEventHandler;
class CEcuResetRequestImpl : public CIExternalInterface, public ara::diag::EcuResetRequest
{
public:
    /// @brief CEcuResetRequestImpl constructor
    /// @details Constructor of EcuResetREquest interface function implementation
    CEcuResetRequestImpl(CIEventHandler&                    f_eh,
                         const ecucfg::CIConfigManager&     f_ecucfg,
                         const std::string                  f_port,
                         persistency::CIPersistencyHandler& f_persistency);

    /// @brief CEcuResetRequestImpl constructor
    ~CEcuResetRequestImpl() override;

    /// @brief      Method to accept events from internal Stm components e.g cm, fgm, etc via EH
    /// @details    The event message is 64 bit variable which format can be found in src/inc/bosch/vrte/stm/event.hpp
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const std::string& f_data) override;

    /// @brief     Function to process incoming stm events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : Event payload
    void handleEvent(const uint64_t f_event, const std::string& f_data);

    /// @brief Interface for subFunction En-/DisableRapidShutdown
    /// @param [in] enable: When enable is set to true the rapid shutdown will be enabled, setting enable to false will
    /// disable rapid shutdown
    /// @param [in] metaInfo: MetaInfo of the request.
    /// @param [in] cancellationHandler: Set if the current conversation is canceled.
    /// @error DiagErrorDomain::DiagErrc::kRejected Requested operation was rejected due to
    /// StateManagements/machines internal state.
    /// @error DiagErrorDomain::DiagErrc::kResetTypeNotSupported The requested Diagnostic reset type is not supported
    /// by the Diagnostic Address instance.
    ara::core::Future<void>
    EnableRapidShutdown(bool enable, const MetaInfo& metaInfo, CancellationHandler cancellationHandler) override;

    /// @brief Interface subfunction to Request a reset type
    /// @param [in] resetType: Type of the requested reset.
    /// @param [in] id: id of the custom reset type. Will only be evaluated when resetType is "custom"
    /// @param [in] metaInfo: MetaInfo of the request.
    /// @param [in] cancellationHandler: Set if the current conversation is canceled.
    /// @error DiagErrorDomain::DiagErrc::kRejected Requested operation was rejected due to StateManagements/machines
    /// internal state.
    /// @error DiagErrorDomain::DiagErrc::kRequestFailed Diagnostic request could not be performed successfully.
    /// @error DiagErrorDomain::DiagErrc::kCustomResetTypeNotSupported The requested Diagnostic custom reset type is
    /// not supported by the Diagnostic Address instance.
    /// @error DiagErrorDomain::DiagErrc::kResetTypeNotSupported The requested Diagnostic reset type is not supported
    /// by the Diagnostic Address instance.
    ara::core::Future<void> RequestReset(ara::diag::ResetRequestType       resetType,
                                         ara::core::Optional<std::uint8_t> id,
                                         const ara::diag::MetaInfo&        metaInfo,
                                         ara::diag::CancellationHandler    cancellationHandler) override;

    /// @brief StateManagement has to execute the requested reset. Called after DM sent the response message to tester.
    /// @param [in] metaInfo: MetaInfo of the request
    void ExecuteReset(const ara::diag::MetaInfo& metaInfo) override;

private:
    CIEventHandler&                m_eh;
    const ecucfg::CIConfigManager& m_ecucfg;

    CEventLoop           m_events;
    CEcuResetPersistency m_persistency;
    bool                 m_respCheck        = false;
    bool                 m_respAccepted     = false;
    bool                 m_ersThreadStarted = false;

    std::string m_responseValue{""};

    // mutex used for the event response condition variable
    mutable std::mutex m_cvRespMutex;
    mutable std::mutex m_erscvMutex;

    // Condition variable for event response analysis after an ECUReset request
    std::condition_variable m_cv;
    std::condition_variable m_erscv;

    /// @brief Method used to check if callback thread started before sending event
    /// @param [in] f_timeout: maximum time to wait the thread to start
    bool waitForThread(std::chrono::milliseconds f_timeout);

    /// @brief Method used to load the configuration for ecu reset functionality
    void loadConfiguration();

protected:
    /// @brief Number of seconds to wait for the answer of a EcuReset request sent by the Diag
    std::chrono::milliseconds m_ecuresetResponseTimeout = ecucfg::ECURESET_RESPONSE_TIMEOUT_DURATION_DEFAULT_VALUE;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // ECURESETREQUESTIMPL_HPP_INCLUDED
