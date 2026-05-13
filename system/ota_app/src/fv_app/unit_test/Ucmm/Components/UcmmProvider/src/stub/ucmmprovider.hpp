#ifndef UCMMPROVIDER_HPP
#define UCMMPROVIDER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_ucmm_includes.h"
#include "message_fun.hpp"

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
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

using SwPackageInventoryOutput = ara::ucm::vpkgmgr::OutputSwPackageInventory;
using GetSwClusterInfoOutput = ara::ucm::vpkgmgr::OutputGetSwClusterInfo;
using GetSwPackagesOutput = ara::ucm::vpkgmgr::OutputGetSwPackages;
using TransferVehiclePackageOutput = ara::ucm::vpkgmgr::OutputTransferVehiclePackage;
using TransferStartOutput = ara::ucm::vpkgmgr::OutputTransferStart;
using TransferDataOutput = ara::ucm::vpkgmgr::OutputTransferData;
using DeleteTransferOutput = ara::ucm::vpkgmgr::OutputDeleteTransfer;
using CancelOutput = ara::ucm::vpkgmgr::OutputCancel;
using VpmGetCampaignHistoryOutput = ara::ucm::vpkgmgr::OutputGetCampaignHistory;
using TransferExitOutput = ara::ucm::vpkgmgr::OutputTransferExit;
using VpmAllowCampaignOutput = ara::ucm::vpkgmgr::OutputAllowCampaign;
using VpmCancelCampaignOutput = ara::ucm::vpkgmgr::OutputCancelCampaign;
using VpmGetUpgradeResultOutput = ara::ucm::vpkgmgr::OutputGetUpgradeResult;
using VpmActivateOutput = ara::ucm::vpkgmgr::OutputActivate;
using VpmFinishOutput = ara::ucm::vpkgmgr::OutputFinish;
using VpmRevertOutput = ara::ucm::vpkgmgr::OutputRevert;
using VpmRollbackOutput = ara::ucm::vpkgmgr::OutputRollback;

using SwNameType = ara::ucm::vpkgmgr::SwNameType;
using SwNameVersionType = ara::ucm::vpkgmgr::SwNameVersionType;
using SwNameVersionVectorType = ara::ucm::vpkgmgr::SwNameVersionVectorType;
using TransferIdType = ara::ucm::vpkgmgr::TransferIdType;
using ByteVectorType = ara::ucm::vpkgmgr::ByteVectorType;
using SafetyStatesVectorType = ara::ucm::vpkgmgr::SafetyStatesVectorType;
using SafetyConditionsVectorType = ara::ucm::vpkgmgr::SafetyConditionsVectorType;
using UpgradeResultVectorType = ara::ucm::vpkgmgr::UpgradeResultVectorType;
using TransferStateType = ara::ucm::vpkgmgr::TransferStateType;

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

    UCMMProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const ara::com::InstanceIdentifier& instance, ara::com::MethodCallProcessingMode mode);

    UCMMProvider(const UCMMProvider&) = delete;
    UCMMProvider(UCMMProvider&& that) noexcept = delete;
    UCMMProvider& operator=(const UCMMProvider& that) = delete;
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
                                             ara::core::Promise<VpmRollbackOutput>>;

private:
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

    void setTransferState(TransferStateType state);
    void setRequestedPackage(const SwNameVersionType& package);
    void setSafetyStatesVector(const SafetyStatesVectorType& states);
    void setSafetyConditions(const SafetyConditionsVectorType& safetyConditions);

    void initProvider();

    void resTransferStart(Message& msg);
    void resTransferVehiclePackage(Message& msg);
    void resTransferData(const Message& msg);
    void resTransferExit(const Message& msg);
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

    void incTransferDataCnt() { m_reqCounter.incTransferDataCnt(); }
    void incUpgradeResultCnt() { m_reqCounter.incUpgradeResultCnt(); }
    void logCnt();

private:
    Map<SeqId, DoPromiseType> m_promiseMap{};
    std::mutex m_promiseMapMutex{};
    ComponentParameterRef& m_paraRef;

    inline const Char* logComponentName() const { return "UCMMProvider"; }

    TransferStateType m_transferState;
    SwNameVersionType m_requestedPackage{};
    SafetyStatesVectorType m_safetyStatesVector{};
    SafetyConditionsVectorType m_currSftyConds{};
    UcmmReqCounter m_reqCounter{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
