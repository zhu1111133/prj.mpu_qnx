#ifndef VDAPROVIDER_HPP
#define VDAPROVIDER_HPP

#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_vda_includes.h"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::kNewSeqId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

using ::ara::ucm::pkgmgr::vdi::OutputAllowCampaign;
using ::ara::ucm::pkgmgr::vdi::OutputCancelCampaign;
using ::ara::ucm::pkgmgr::vdi::OutputDriverApproval;
using ::ara::ucm::pkgmgr::vdi::OutputGetCampaignHistory;
using ::ara::ucm::pkgmgr::vdi::OutputGetSwClusterDescription;
using ::ara::ucm::pkgmgr::vdi::OutputGetSwPackageDescription;
using ::ara::ucm::pkgmgr::vdi::OutputGetSwProcessProgress;
using ::ara::ucm::pkgmgr::vdi::OutputGetSwTransferProgress;

using SkeletonVDA = ::ara::ucm::pkgmgr::vdi::VehicleDriverApplication;
using CancelCampaignOutput = ::ara::ucm::pkgmgr::vdi::OutputCancelCampaign;
using AllowCampaignOutput = ::ara::ucm::pkgmgr::vdi::OutputAllowCampaign;
using DriverApprovalOutput = ::ara::ucm::pkgmgr::vdi::OutputDriverApproval;
using GetCampaignHistoryOutput = ::ara::ucm::pkgmgr::vdi::OutputGetCampaignHistory;
using GetSwClusterDescriptionOutput = ::ara::ucm::pkgmgr::vdi::OutputGetSwClusterDescription;
using GetSwPackageDescriptionOutput = ::ara::ucm::pkgmgr::vdi::OutputGetSwPackageDescription;
using GetSwProcessProgressOutputVda = ::ara::ucm::pkgmgr::vdi::OutputGetSwProcessProgress;
using GetSwTransferProgressOutputVda = ::ara::ucm::pkgmgr::vdi::OutputGetSwTransferProgress;
using DoPromiseTypeVda = ::ara::core::Variant<::ara::core::Promise<CancelCampaignOutput>,
                                              ::ara::core::Promise<AllowCampaignOutput>,
                                              ::ara::core::Promise<DriverApprovalOutput>,
                                              ::ara::core::Promise<GetCampaignHistoryOutput>,
                                              ::ara::core::Promise<GetSwClusterDescriptionOutput>,
                                              ::ara::core::Promise<GetSwPackageDescriptionOutput>,
                                              ::ara::core::Promise<GetSwProcessProgressOutputVda>,
                                              ::ara::core::Promise<GetSwTransferProgressOutputVda>>;

struct VdaReqCounter
{
    std::atomic<UInt64> swProcessProgressCnt{0};
    void incSwProcessProgressCnt() { swProcessProgressCnt++; }
};

namespace com = ::ara::com;

class VdaProvider : public EventService, public ::ara::ucm::pkgmgr::vdi::skeleton::VehicleDriverApplicationSkeleton
{
public:
    using Ptr = std::unique_ptr<VdaProvider>;

    VdaProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const com::InstanceIdentifier& instance, ::ara::com::MethodCallProcessingMode mode);
    ~VdaProvider() override;

    Future<OutputCancelCampaign> CancelCampaign(const bool input0) override;
    Future<OutputAllowCampaign> AllowCampaign(void) override;
    Future<OutputDriverApproval> DriverApproval(const bool input0, const SafetyStatesVectorType input1) override;
    Future<OutputGetCampaignHistory> GetCampaignHistory(const uint64_t input0, const uint64_t input1) override;
    Future<OutputGetSwClusterDescription> GetSwClusterDescription(void) override;
    Future<OutputGetSwPackageDescription> GetSwPackageDescription(void) override;
    Future<OutputGetSwProcessProgress> GetSwProcessProgress(void) override;
    Future<OutputGetSwTransferProgress> GetSwTransferProgress(void) override;

    void start() override;
    void stop() override;

private:
    void setCampaignStateInner(CampaignStateType state);
    void setSafetyConditionsInner(const SafetyConditionsVectorType& safetyConditions);
    void setApprovalState(bool state);
    void setSafetyStates(const SafetyStatesVectorType& state);

    void resCancelCampaign(const Message& msg);
    void resAllowCampaign(const Message& msg);
    void resDriverApproval(const Message& msg);
    void resGetCampaignHistory(Message& msg);
    void resGetSwClusterDescription(Message& msg);
    void resGetSwPackageDescription(Message& msg);
    void resGetSwTransferProgress(Message& msg);
    void resGetSwProcessProgress(Message& msg);
    void setCampaignState(Message& msg);
    void setSafetyConditions(Message& msg);
    void setSafety(Message& msg);
    void setApprovalRequired(Message& msg);

    void safeMapEmplace(SeqId seqId, DoPromiseTypeVda&& pr);
    DoPromiseTypeVda&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

    void incSwProcessProgressCnt() { m_reqCounter.incSwProcessProgressCnt(); }
    void logCnt();

private:
    ComponentParameterRef& m_paraRef;
    CampaignStateType m_curCampState{CampaignStateType::kIdle};
    bool m_currApprState{false};
    SafetyConditionsVectorType m_currSftyConds{};
    SafetyStatesVectorType m_currSftyStates{};
    std::mutex m_promiseMapMutex{};
    ::ara::core::Map<SeqId, DoPromiseTypeVda> m_promiseMap{};
    VdaReqCounter m_reqCounter{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
