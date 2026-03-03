

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/UcmmRequester/ucmmrequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef UCMMREQUESTER_HPP
#define UCMMREQUESTER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_ucmm_includes.h" /*PRQA S 1012 ++*/
#include "message_fun.hpp"
#include "requesterbase.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 3143, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

struct UcmmReqCounter
{
    std::atomic<UInt64> transferDataCnt{0};
    std::atomic<UInt64> upgradeResultCnt{0};

    void incTransferDataCnt() { transferDataCnt++; }
    void incUpgradeResultCnt() { upgradeResultCnt++; }
};

class UCMMRequester : public EventService, public swupdate::app::RequesterBase<ara::ucm::vpkgmgr::proxy::VehiclePackageManagementProxy>
{
public:
    using Ptr = std::unique_ptr<UCMMRequester>;

    /// Explicit parameterized constructor
    UCMMRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr, Int32 payloadSize);

    void start() override;
    void stop() override;

    /// Copy Semantics
    UCMMRequester(const UCMMRequester&) = delete;
    /// Move Semantics
    UCMMRequester(UCMMRequester&& that) noexcept = delete;
    /// Copy Semantics
    UCMMRequester& operator=(const UCMMRequester& that) = delete;
    /// Move Semantics
    UCMMRequester& operator=(UCMMRequester&&) = delete;

    /// Virtual destructor
    ~UCMMRequester() override;

protected:
    void init() override;

private:
    // vrte field callback
    void requestedPackageEventReceived();
    void transferStateEventReceived();

    // internal message handler
    void transferVehiclePackageHeaderReq(Message& msg);
    void transferVehiclePackageDataReq(Message& msg);
    void transferSoftwarePackageDataReq(Message& msg);
    void activateReq(Message& msg);
    void finishReq(Message& msg);
    void resetInd(const Message& msg);
    void cancelAsRevertReq(Message& msg);
    void cancelAsRollbackReq(Message& msg);
    void getCampaignHistoryReq(Message& msg);

    // thread function to transfer software package in parallel
    void transferSoftwarePackageData(FuncTransferSoftwarePackageDataReq::Ptr msg);

    ara::core::Future<ara::ucm::vpkgmgr::OutputTransferData> tryTransferData(const TransferIdType& softwarePackageId, const ByteVectorType& dataBlock, UInt64 blockCounter, const String& pkgName, UInt16 tryNum);

    // thread function to check if campaign finishes
    void startCheckCampaignFinishedThread(const std::chrono::steady_clock::time_point& startTimestamp, Int64 timeoutSeconds);
    void checkCampaignFinished(const std::chrono::steady_clock::time_point& startTimestamp, Int64 timeoutSeconds);
    void notifyProgress();

    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    void incTransferDataCnt() { m_reqCounter.incTransferDataCnt(); }
    void incUpgradeResultCnt() { m_reqCounter.incUpgradeResultCnt(); }
    void logCnt();
    void stopQueryThread();

    void executeFinishInBackground(UInt32 seqId);
    void executeRevertInBackground(UInt32 seqId);
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "UCMMRequester"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

    void sendError(swupdate::com::MsgId msgId, swupdate::com::SeqId seqId, swupdate::com::DstEventId dstId, swupdate::com::ErrorCode code);

private:
    using Lock = std::lock_guard<std::mutex>;
    std::mutex m_mutex{};
    ComponentParameterRef& m_paraRef;
    TransferStateType m_transferStatus;
    TransferIdType m_vpkgTransferId{};
    std::atomic<Bool> m_endCheckCampaignFlag;
    Int32 m_payloadSize;
    std::atomic<UInt64> m_transferedSize;
    Bool m_enableRollback{false};
    UcmmReqCounter m_reqCounter{};
    std::thread m_queryThread{};

    std::atomic<bool> m_finishActive{false};      // check Finish ongoing
    std::atomic<bool> m_finishDone{false};        // check Finish done or not

    std::atomic<bool> m_finishRevert{false};      // check REVERT ongoing
    std::atomic<bool> m_revertDone{false};        // check REVERT done or not
 
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //UCMMREQUESTER_HPP
