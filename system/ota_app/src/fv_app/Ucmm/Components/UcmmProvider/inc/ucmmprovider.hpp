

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

/// @file         src/app/Ucmm/Components/UcmmProvider/ucmmprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef UCMMPROVIDER_HPP
#define UCMMPROVIDER_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_ucmm_includes.h" /*PRQA S 1012 ++*/
#include "message_fun.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 3143, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

//using ara::ucm::vpkgmgr::VpmAllowCampaignOutput;
//using ara::ucm::vpkgmgr::CancelOutput;
//using ara::ucm::vpkgmgr::VpmCancelCampaignOutput;
//using ara::ucm::vpkgmgr::DeleteTransferOutput;
//using ara::ucm::vpkgmgr::VpmGetCampaignHistoryOutput;
//using ara::ucm::vpkgmgr::GetSwClusterInfoOutput;
//using ara::ucm::vpkgmgr::GetSwPackagesOutput;
//using ara::ucm::vpkgmgr::SwPackageInventoryOutput;
//using ara::ucm::vpkgmgr::TransferDataOutput;
//using ara::ucm::vpkgmgr::TransferExitOutput;
//using ara::ucm::vpkgmgr::TransferStartOutput;
//using ara::ucm::vpkgmgr::TransferVehiclePackageOutput;

using SwPackageInventoryOutput = ara::ucm::vpkgmgr::OutputSwPackageInventory;          /// using ara::ucm::vpkgmgr::OutputSwPackageInventory
using GetSwClusterInfoOutput = ara::ucm::vpkgmgr::OutputGetSwClusterInfo;              /// using ara::ucm::vpkgmgr::GetSwClusterInfoOutput
using GetSwPackagesOutput = ara::ucm::vpkgmgr::OutputGetSwPackages;                    /// using ara::ucm::vpkgmgr::OutputGetSwPackages
using TransferVehiclePackageOutput = ara::ucm::vpkgmgr::OutputTransferVehiclePackage;  /// using ara::ucm::vpkgmgr::OutputTransferVehiclePackage
using TransferStartOutput = ara::ucm::vpkgmgr::OutputTransferStart;                    /// using ara::ucm::vpkgmgr::OutputTransferStart
using TransferDataOutput = ara::ucm::vpkgmgr::OutputTransferData;                      /// using ara::ucm::vpkgmgr::OutputTransferData
using DeleteTransferOutput = ara::ucm::vpkgmgr::OutputDeleteTransfer;                  /// using ara::ucm::vpkgmgr::OutputDeleteTransfer
using CancelOutput = ara::ucm::vpkgmgr::OutputCancel;                                  /// using ara::ucm::vpkgmgr::OutputCancel
using VpmGetCampaignHistoryOutput = ara::ucm::vpkgmgr::OutputGetCampaignHistory;       /// using ara::ucm::vpkgmgr::OutputGetCampaignHistory
using TransferExitOutput = ara::ucm::vpkgmgr::OutputTransferExit;                      /// using ara::ucm::vpkgmgr::OutputTransferExit
using VpmAllowCampaignOutput = ara::ucm::vpkgmgr::OutputAllowCampaign;
using VpmCancelCampaignOutput = ara::ucm::vpkgmgr::OutputCancelCampaign;
using VpmGetUpgradeResultOutput = ara::ucm::vpkgmgr::OutputGetUpgradeResult;
using VpmActivateOutput = ara::ucm::vpkgmgr::OutputActivate;
using VpmFinishOutput = ara::ucm::vpkgmgr::OutputFinish;
using VpmRevertOutput = ara::ucm::vpkgmgr::OutputRevert;
using VpmRollbackOutput = ara::ucm::vpkgmgr::OutputRollback;

struct UcmmReqCounter
{
    std::atomic<UInt64> transferDataCnt{0};
    std::atomic<UInt64> upgradeResultCnt{0};

    void incTransferDataCnt() { transferDataCnt++; }
    void incUpgradeResultCnt() { upgradeResultCnt++; }
};

class UCMMProvider : public EventService,
                     public ara::ucm::vpkgmgr::skeleton::VehiclePackageManagementSkeleton
{
public:
    using Ptr = std::unique_ptr<UCMMProvider>;

    /// Explicit parameterized constructor
    UCMMProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const ara::com::InstanceIdentifier& instance, ara::com::MethodCallProcessingMode mode);

    /// Copy Semantics
    UCMMProvider(const UCMMProvider&) = delete;
    /// Move Semantics
    UCMMProvider(UCMMProvider&& that) noexcept = delete;
    /// Copy Semantics
    UCMMProvider& operator=(const UCMMProvider& that) = delete;
    /// Move Semantics
    UCMMProvider& operator=(UCMMProvider&&) = delete;
    ~UCMMProvider() override;

    Future<SwPackageInventoryOutput> SwPackageInventory(const SwNameVersionVectorType input0) override;
    Future<GetSwClusterInfoOutput> GetSwClusterInfo(void) override;
    Future<GetSwPackagesOutput> GetSwPackages(void) override;
    Future<TransferStartOutput> TransferStart(const SwNameType input0) override;
    Future<TransferVehiclePackageOutput> TransferVehiclePackage(const uint64_t input0) override;
    Future<TransferDataOutput> TransferData(const TransferIdType input0, const ByteVectorType input1, const uint64_t input2) override;
    Future<TransferExitOutput> TransferExit(const TransferIdType input0) override;
    Future<DeleteTransferOutput> DeleteTransfer(const TransferIdType input0) override;
    Future<CancelOutput> Cancel(const TransferIdType input0) override;
    Future<VpmGetCampaignHistoryOutput> GetCampaignHistory(const uint64_t input0, const uint64_t input1) override;
    Future<VpmAllowCampaignOutput> AllowCampaign(void) override;
    Future<VpmCancelCampaignOutput> CancelCampaign(const bool input0) override;
    Future<VpmGetUpgradeResultOutput> GetUpgradeResult() override;
    Future<VpmActivateOutput> Activate() override;
    Future<VpmFinishOutput> Finish() override;
    Future<VpmRevertOutput> Revert() override;
    Future<VpmRollbackOutput> Rollback() override;
    void start() override;
    void stop() override;

    using DoPromiseType = ara::core::Variant<ara::core::Promise<SwPackageInventoryOutput>,
                                             ara::core::Promise<GetSwClusterInfoOutput>,
                                             ara::core::Promise<GetSwPackagesOutput>,
                                             ara::core::Promise<TransferStartOutput>,
                                             ara::core::Promise<TransferVehiclePackageOutput>,
                                             ara::core::Promise<TransferDataOutput>,
                                             ara::core::Promise<TransferExitOutput>,
                                             ara::core::Promise<DeleteTransferOutput>,
                                             ara::core::Promise<CancelOutput>,
                                             ara::core::Promise<VpmGetCampaignHistoryOutput>,
                                             ara::core::Promise<VpmCancelCampaignOutput>,
                                             ara::core::Promise<VpmAllowCampaignOutput>,
                                             ara::core::Promise<VpmGetUpgradeResultOutput>,
                                             ara::core::Promise<VpmActivateOutput>,
                                             ara::core::Promise<VpmFinishOutput>,
                                             ara::core::Promise<VpmRevertOutput>,
                                             ara::core::Promise<VpmRollbackOutput>>;  /// using ara::core::Variant

private:
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

    void setTransferState(TransferStateType state);
    void setRequestedPackage(const SwNameVersionType& package);
    void setSafetyStatesVector(const SafetyStatesVectorType& states);
    void setSafetyConditions(const SafetyConditionsVectorType& safetyConditions);

    void initProvider();

private:
//#if 0
//    void resSwPackageInventory(Message& msg);
//    void resGetSwClusterInfo(Message& msg);
//    void resGetSwPackages(Message& msg);
//    void resAllowCampaign(Message& msg);
//    void resCancelCampaign(Message& msg);
//#endif
    void resTransferStart(Message& msg);
    void resTransferVehiclePackage(Message& msg);
    void resTransferData(const Message& msg);
    void resTransferExit(const Message& msg);
//#if 0
//    void resDeleteTransfer(Message& msg);
//    void resCancel(Message& msg);
//#endif
    void resGetCampaignHistory(Message& msg);
    void resSetTransferState(Message& msg);
    void resSetRequestedPackage(Message& msg);
    void reqSetSafetyState(Message& msg);
    void reqSetSafetyConditions(Message& msg);
    void resGetUpgradeResult(Message& msg);
    void resActivate(const Message& msg);
    void resFinish(const Message& msg);
    void resRevert(const Message& msg);
    void resRollback(const Message& msg);

    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    void incTransferDataCnt() { m_reqCounter.incTransferDataCnt(); }
    void incUpgradeResultCnt() { m_reqCounter.incUpgradeResultCnt(); }
    void logCnt();

private:
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "UCMMProvider"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

    // Internal copies of the interface fields
    TransferStateType m_transferState;              /// variable that holds the current transfer state
    SwNameVersionType m_requestedPackage{};         /// variable that holds the current requested package
    SafetyStatesVectorType m_safetyStatesVector{};  /// copy of safetyStates
    SafetyConditionsVectorType m_currSftyConds{};   /// variable that holds the safety conditions currently in use
    UcmmReqCounter m_reqCounter{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //UCMMPROVIDER_HPP
