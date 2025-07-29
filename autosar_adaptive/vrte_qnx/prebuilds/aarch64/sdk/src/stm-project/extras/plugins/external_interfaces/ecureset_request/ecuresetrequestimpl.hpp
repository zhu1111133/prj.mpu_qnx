//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/ecureset_request/ecuresetrequestimpl.hpp
/// @brief     ECUResetRequest skeleton header
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef ECURESETREQUESTIMPL_HPP_INCLUDED
#define ECURESETREQUESTIMPL_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/timeout.hpp"
#include "bosch/vrte/stm/types.hpp"

#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/promise.h"
#include "ara/diag/cancellation_handler.h"
#include "ara/diag/ecu_reset_request.h"
#include "ara/diag/meta_info.h"

#include <mutex>

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace ecucfg
{
class CIConfigManager;
}  // namespace ecucfg

namespace persistency
{
class CIPersistencyHandler;
}

namespace eh
{

using PromiseEcu = ara::core::Promise<void, ara::core::ErrorCode>;

class CIEventHandler;
// RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "Analysed with PWI #34953", false);
class CEcuResetRequestImpl : public CIExternalInterface, public ara::diag::EcuResetRequest
{
public:
    /// @brief CEcuResetRequestImpl constructor
    /// @details Constructor of EcuResetREquest interface function implementation
    CEcuResetRequestImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg, const String f_port);

    /// @brief CEcuResetRequestImpl constructor
    ~CEcuResetRequestImpl() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CEcuResetRequestImpl);

    /// @brief      Method to accept events from SMM via EH
    /// @details    The event message is 64 bit variable which format can be found in src/inc/bosch/vrte/stm/event.hpp
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const String& f_data) override;

    /// @brief     Function to process incoming stm events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : Event payload
    void handleEvent(const uint64_t f_event, const String& f_data);

    /// @brief Interface for subFunction En-/DisableRapidShutdown
    /// @param [in] enable: When enable is set to true the rapid shutdown will be enabled, setting enable to false will
    /// disable rapid shutdown
    /// @param [in] metaInfo: MetaInfo of the request.
    /// @param [in] cancellationHandler: Set if the current conversation is canceled.
    /// @error DiagErrorDomain::DiagErrc::kRejected Requested operation was rejected due to
    /// StateManagements/machines internal state.
    /// @error DiagErrorDomain::DiagErrc::kResetTypeNotSupported The requested Diagnostic reset type is not supported
    /// by the Diagnostic Address instance.
    /*RULECHECKER_comment(3, 1, check_cheap_to_copy_in_parameter,
    "defined by AUTOSAR, analyzed with PWI #35605", true);*/
    ara::core::Future<void> EnableRapidShutdown(bool                           enable,
                                                const ara::diag::MetaInfo&     metaInfo,
                                                ara::diag::CancellationHandler cancellationHandler) override;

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
    /*RULECHECKER_comment(6, 1, check_cheap_to_copy_in_parameter,
    "defined by AUTOSAR, analyzed with PWI #35605", true);*/
    /*RULECHECKER_comment(2, 1, check_max_parameters,
    "defined by AUTOSAR, analyzed with PWI #35605", true);*/
    ara::core::Future<void> RequestReset(ara::diag::ResetRequestType       resetType,
                                         ara::core::Optional<std::uint8_t> id,
                                         const ara::diag::MetaInfo&        metaInfo,
                                         ara::diag::CancellationHandler    cancellationHandler) override;

    /// @brief StateManagement has to execute the requested reset. Called after DM sent the response message to tester.
    /// @param [in] metaInfo: MetaInfo of the request
    /*RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter,
    "defined by AUTOSAR, analyzed with PWI #35605", true);*/
    void ExecuteReset(const ara::diag::MetaInfo& metaInfo) override;

private:
    CIEventHandler& m_eh;
    const String    m_name;
    uint32_t        m_requestedResetType;

    CEventLoop m_events;

    ara::core::Promise<void, ara::core::ErrorCode> m_promise;
    bool                                           m_requestActive{false};
    bool                                           m_diagSession{false};
    bool                                           m_timeoutExceeded{false};

    std::mutex m_mutex;

    /// @brief Number of seconds to wait for the answer of a EcuReset request sent by the Diag
    std::chrono::milliseconds m_ecuresetResponseTimeout;
    CTimeout                  m_ecuresetTimeoutThread;

    // Memory resource used by the allocator. It has to be made sure that it outlives both promise and future
    ara::core::pmr::safe_memory_resource promiseResource_{8192};
    // Allocator used to allocate promise. It has to be made sure that it outlives both promise and future
    ara::core::pmr::polymorphic_allocator<PromiseEcu> promiseAllocator_{&promiseResource_};
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // ECURESETREQUESTIMPL_HPP_INCLUDED
