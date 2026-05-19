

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
#ifndef DIAGDOWNLOADDID_HPP
#define DIAGDOWNLOADDID_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"

#include <ara/core/future.h>                  /*PRQA S 1012 ++*/
#include <ara/core/promise.h>                 /*PRQA S 1012 ++*/
#include <ara/diag/generic_data_identifier.h> /*PRQA S 1012 ++*/
namespace bosch
{
namespace bsw
{
namespace otaclient
{
class DiagProvider;
using swupdate::log::Logger;

using DiagGetActiveBootChainOutput = struct DiagGetActiveBootChain
{
    String bootchain{""};
};

class DiagDownloadDid : public ara::diag::GenericDataIdentifier
{
public:
    using Ptr = std::unique_ptr<DiagDownloadDid>;

    DiagDownloadDid() = delete;
    /// Explicit parameterized constructor
    DiagDownloadDid(ComponentParameterRef& paraRef, ara::core::InstanceSpecifier insSpecifier, std::shared_ptr<DiagProvider> providerPtr);

    /// Copy Semantics
    DiagDownloadDid(const DiagDownloadDid&) = delete;
    /// Move Semantics
    DiagDownloadDid(DiagDownloadDid&& that) noexcept = delete;

    /// Copy Semantics
    DiagDownloadDid& operator=(const DiagDownloadDid& that) = delete;
    /// Move Semantics
    DiagDownloadDid& operator=(DiagDownloadDid&&) = delete;

    /// Virtual destructor
    ~DiagDownloadDid() override = default; /*PRQA S 0204 EOF*/

    ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>
    Read(std::uint16_t dataIdentifier, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

    ara::core::Future<void> Write(std::uint16_t dataIdentifier, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DiagDid"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    ComponentParameterRef& m_paraRef;
    std::shared_ptr<DiagProvider> m_providerPtr;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
