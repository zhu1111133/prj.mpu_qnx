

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

/// @file         src/app/pkg_manager_test/Components/UcmProvider/ucmprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef UCMPROVIDER_HPP
#define UCMPROVIDER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_ucmm_includes.h" /*PRQA S 1012 ++*/

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 3143, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

using ara::ucm::pkgmgr::OutputActivate;
using ara::ucm::pkgmgr::OutputCancel;
using ara::ucm::pkgmgr::OutputDeleteTransfer;
using ara::ucm::pkgmgr::OutputFinish;
using ara::ucm::pkgmgr::OutputGetHistory;
using ara::ucm::pkgmgr::OutputGetId;
using ara::ucm::pkgmgr::OutputGetSwClusterChangeInfo;
using ara::ucm::pkgmgr::OutputGetSwClusterDescription;
using ara::ucm::pkgmgr::OutputGetSwClusterInfo;
using ara::ucm::pkgmgr::OutputGetSwPackages;
using ara::ucm::pkgmgr::OutputGetSwProcessProgress;
//using ara::ucm::pkgmgr::OutputGetUpgradeResult;
using ara::ucm::pkgmgr::OutputProcessSwPackage;
using ara::ucm::pkgmgr::OutputRevertProcessedSwPackages;
using ara::ucm::pkgmgr::OutputRollback;
using ara::ucm::pkgmgr::OutputTransferData;
using ara::ucm::pkgmgr::OutputTransferExit;
using ara::ucm::pkgmgr::OutputTransferStart;

struct UcmReqCounter
{
    std::atomic<UInt64> transferDataCnt{0};
    std::atomic<UInt64> swProcessProgressCnt{0};

    void incTransferDataCnt() { transferDataCnt++; }
    void incSwProcessProgressCnt() { swProcessProgressCnt++; }
};

class UCMProvider : public EventService, public ara::ucm::pkgmgr::skeleton::PackageManagementSkeleton
{
public:
    using Ptr = std::unique_ptr<UCMProvider>;
    /// Explicit parameterized constructor
    UCMProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const ara::com::InstanceIdentifier& instance, const String& name, ara::com::MethodCallProcessingMode mode);

    /// Copy Semantics
    UCMProvider(const UCMProvider&) = delete;
    /// Move Semantics
    UCMProvider(UCMProvider&& that) noexcept = delete;
    /// Copy Semantics
    UCMProvider& operator=(const UCMProvider& that) = delete;
    /// Move Semantics
    UCMProvider& operator=(UCMProvider&&) = delete;

    /// Virtual destructor
    ~UCMProvider() override;

public:
    void start() override;
    void stop() override;

    Future<OutputGetId> GetId(void) override;
    Future<OutputFinish> Finish(void) override;
    Future<OutputCancel> Cancel(const TransferIdType input0) override;
    Future<OutputRollback> Rollback(void) override;
    Future<OutputActivate> Activate(void) override;
    Future<OutputTransferStart> TransferStart(const uint64_t input0) override;
    Future<OutputTransferData> TransferData(const TransferIdType input0, const ByteVectorType input1, const uint64_t input2) override;
    Future<OutputTransferExit> TransferExit(const TransferIdType input0) override;
    Future<OutputProcessSwPackage> ProcessSwPackage(const TransferIdType input0) override;
    Future<OutputGetSwProcessProgress> GetSwProcessProgress(const TransferIdType input0) override;
    Future<OutputGetSwClusterChangeInfo> GetSwClusterChangeInfo(void) override;
    Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType input0) override;
    Future<OutputGetSwClusterInfo> GetSwClusterInfo(void) override;
    Future<OutputGetSwPackages> GetSwPackages(void) override;
    Future<OutputRevertProcessedSwPackages> RevertProcessedSwPackages(void) override;
    Future<OutputGetSwClusterDescription> GetSwClusterDescription(void) override;
    Future<OutputGetHistory> GetHistory(const uint64_t input0, const uint64_t input1) override;

    using DoPromiseType = ara::core::Variant<ara::core::Promise<OutputGetId>,
                                             ara::core::Promise<OutputFinish>,
                                             ara::core::Promise<OutputCancel>,
                                             ara::core::Promise<OutputRollback>,
                                             ara::core::Promise<OutputActivate>,
                                             ara::core::Promise<OutputTransferStart>,
                                             ara::core::Promise<OutputTransferData>,
                                             ara::core::Promise<OutputTransferExit>,
                                             ara::core::Promise<OutputProcessSwPackage>,
                                             ara::core::Promise<OutputGetSwProcessProgress>,
                                             ara::core::Promise<OutputGetSwClusterChangeInfo>,
                                             ara::core::Promise<OutputDeleteTransfer>,
                                             ara::core::Promise<OutputGetSwClusterInfo>,
                                             ara::core::Promise<OutputGetSwPackages>,
                                             ara::core::Promise<OutputRevertProcessedSwPackages>,
                                             ara::core::Promise<OutputGetSwClusterDescription>,
                                             ara::core::Promise<OutputGetHistory>>;  /// using ara::core::Variant

private:
    //    void getUpgradeResultReq();
    void transferStartRes(Message& msg);
    void transferDataRes(Message& msg);
    void transferExitRes(const Message& msg);

    void processSwPackageRes(Message& msg);

    //void indSwProcessProgress(Message& msg);
    void activateRes(Message& msg);
    void finishRes(Message& msg);
    void revertProcessedSwPackagesRes(Message& msg);
    void rollbackRes(Message& msg);

    void notifyUpgradeResult(Message& msg);

    //    void getUpgradeResultRes(Message& msg);

    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    void incTransferDataCnt() { m_reqCounter.incTransferDataCnt(); }
    void incSwProcessProgressCnt() { m_reqCounter.incSwProcessProgressCnt(); }
    void logCnt();

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "UcmProvider"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;
    UInt8 m_progress{0};
    swupdate::com::ErrorCode m_errorCode{swupdate::com::ErrorCode::Ok};
    String m_name{""};
    com::InstanceIdentifier m_id;
    UcmReqCounter m_reqCounter{};
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //UCMPROVIDER_HPP
