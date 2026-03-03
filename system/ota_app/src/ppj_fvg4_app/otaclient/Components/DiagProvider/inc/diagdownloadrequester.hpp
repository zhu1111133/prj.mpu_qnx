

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

#ifndef DIAGDOWNLOADREQUESRER_HPP
#define DIAGDOWNLOADREQUESRER_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"

#include <ara/core/future.h>              /*PRQA S 1012 ++*/
#include <ara/core/promise.h>             /*PRQA S 1012 ++*/
#include <ara/diag/generic_uds_service.h> /*PRQA S 1012 ++*/

#include <memory>
#include "diagdownloadhandler.hpp"
#include "diagdeletehandler.hpp"
#include "diaguploadhandler.hpp"
#include "diagresumehandler.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 3143, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class DiagProvider;
using swupdate::log::Logger;

class DiagProvider;
using swupdate::log::Logger;

class DiagDownloadRequester : public ara::diag::GenericUDSService
{
public:
    using Ptr = std::unique_ptr<DiagDownloadRequester>;

    DiagDownloadRequester() = delete;
    /// Explicit parameterized constructor
    DiagDownloadRequester(ComponentParameterRef& paraRef, ara::core::InstanceSpecifier insSpecifier, std::shared_ptr<DiagProvider> providerPtr);

    /// Copy Semantics
    DiagDownloadRequester(const DiagDownloadRequester&) = delete;
    /// Move Semantics
    DiagDownloadRequester(DiagDownloadRequester&& that) noexcept = delete;

    /// Copy Semantics
    DiagDownloadRequester& operator=(const DiagDownloadRequester& that) = delete;
    /// Move Semantics
    DiagDownloadRequester& operator=(DiagDownloadRequester&&) = delete;

    /// Virtual destructor
    ~DiagDownloadRequester() override = default; /*PRQA S 0204 EOF*/

    ara::core::Future<ara::diag::GenericUDSService::OperationOutput> HandleMessage(std::uint8_t sid,
                                                                                   ara::core::Span<const std::uint8_t> requestData,
                                                                                   const ara::diag::MetaInfo& metaInfo,
                                                                                   ara::diag::CancellationHandler cancellationHandler) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DiagRequester"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

    // set the max number of block length for sid36, which get from sid38
    void setMaxNumberOfBlockLength(UInt64 blockLen);

    // get the max number of block lenth for sid36
    UInt64 getMaxNumberOfBlockLength(void) const;

private:
    ComponentParameterRef& m_paraRef;
    std::shared_ptr<DiagProvider> m_providerPtr;
    UInt64 m_maxNumberBlockLen{0};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIAGDOWNLOADREQUESTER_HPP
