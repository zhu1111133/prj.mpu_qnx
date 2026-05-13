

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/DiagProvider/diagdownloadrequster.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       mse1sgh
/// @version
/// @remarks

#ifndef DIAGDOWNLOADRID_HPP
#define DIAGDOWNLOADRID_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"

#include <ara/core/future.h>          /*PRQA S 1012 ++*/
#include <ara/core/promise.h>         /*PRQA S 1012 ++*/
#include <ara/diag/generic_routine.h> /*PRQA S 1012 ++*/

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class DiagProvider;
using swupdate::log::Logger;

class DiagDownloadRid : public ara::diag::GenericRoutine
{
public:
    using Ptr = std::unique_ptr<DiagDownloadRid>;

    DiagDownloadRid() = delete;
    /// Explicit parameterized constructor
    DiagDownloadRid(ComponentParameterRef& paraRef, ara::core::InstanceSpecifier insSpecifier, std::shared_ptr<DiagProvider> providerPtr);

    /// Copy Semantics
    DiagDownloadRid(const DiagDownloadRid&) = delete;
    /// Move Semantics
    DiagDownloadRid(DiagDownloadRid&& that) noexcept = delete;

    /// Copy Semantics
    DiagDownloadRid& operator=(const DiagDownloadRid& that) = delete;
    /// Move Semantics
    DiagDownloadRid& operator=(DiagDownloadRid&&) = delete;

    /// Virtual destructor
    ~DiagDownloadRid() override = default; /*PRQA S 0204 EOF*/

    ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
    Start(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;
    
    ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
    RequestResults(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

private:
    using StartPromise = ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode>;

    bool runStartPolicyChecks(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, StartPromise& promise);
    void fulfillStartOutput(const Vector<UInt8>& data, StartPromise& promise);
    void handleProgramDependencyCheckStart(const Vector<UInt8>& reqData, StartPromise& promise);
    void handleSecuritySignatureVerifyStart(StartPromise& promise);
    void handleVersionInstallationStart(const Vector<UInt8>& reqData, StartPromise& promise);
    void handlePartitionSwitchStart(const Vector<UInt8>& reqData, StartPromise& promise);
    void handleBlockPartitionSwitchStart(const Vector<UInt8>& reqData, StartPromise& promise);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DiagRid"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    ComponentParameterRef& m_paraRef;
    std::shared_ptr<DiagProvider> m_providerPtr;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
#endif
