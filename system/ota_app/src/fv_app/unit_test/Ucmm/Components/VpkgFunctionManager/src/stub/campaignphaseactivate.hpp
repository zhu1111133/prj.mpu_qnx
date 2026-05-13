#ifndef CAMPAIGNPHASEACTIVATE_HPP
#define CAMPAIGNPHASEACTIVATE_HPP

#include "stepmgr.hpp"
#include "submgr.hpp"
#include "pkgmgr.hpp"
#include "campaignphasebase.hpp"
#include "componentParameterRef.hpp"
#include "vehiclepackage.hpp"

#define kAllStepDone kError
#define kVpmCancel kPmCancel
#define EventVsmProvider EventUcmmProvider
#define EventUcmRequesterMgr EventUcmRequester1
#define NotAbleToRevertPackages RevertFailed
#define NotAbleToRollback RollbackFailed

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::com::EventId;
using swupdate::com::kNewSeqId;
using swupdate::com::SeqId;
using swupdate::com::Message;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::MessageInfo;

class CampaignPhaseActivate : public CampaignPhaseBase
{
public:
    using SeqIdCntMap = Map<SeqId, int16_t>;
    using InactiveMap = Map<UCMIdentifierType, bool>;

    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kApproving,
        kWorking,
        kCancelling,
        kDone,
    };

    CampaignPhaseActivate(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr)
        : CampaignPhaseBase{paraRef, PhaseId::kActivating, event, stepMgr, subMgr}
        , m_pkgMgr{pkgMgr}
        , m_stsId{StsId::kIdle}
        , m_activateSeqId{0}
    {
    }

    ~CampaignPhaseActivate() override = default;

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);
    void setSeqIdCnt(SeqId seqid);
    void setInactive(const UCMIdentifierType& ucmid);
    UInt64 getInactive(const UCMIdentifierType& ucmid);
    StsId activateProc(bool suspended);
    bool approveProc();
    void campaignStateReq(bool suspended) const;
    bool isSuspended() const { return (!m_safeToUpdate || !m_approved); }

    PhaseId allStepDone(const Message& msg);
    PhaseId vpmRevert(const Message& msg);
    PhaseId vpmRollback(const Message& msg);
    PhaseId vpmCancelAp(const Message& msg);
    PhaseId vpmCancelWk(const Message& msg);
    PhaseId vpmActivate(const Message& msg);
    PhaseId pmActivateRes(Message& msg);
    PhaseId pmCurrentStatusIdle(Message& msg);
    PhaseId vdaDriverApproval(Message& msg);
    PhaseId vsmSafetyState(Message& msg);
    PhaseId vdaGetSwProcessProgress(Message& msg) override;

private:
    VPkg::Ptr m_vpkg{nullptr};
    PkgMgr::Ptr m_pkgMgr;
    StsId m_stsId;
    SeqIdCntMap m_seqIdCntMap{};
    bool m_approved{false};
    bool m_approval_required{false};
    bool m_safeToUpdate{false};
    InactiveMap m_inactiveMap{};
    SeqId m_activateSeqId;
    swupdate::com::ErrorCode m_activateErrorCode{swupdate::com::ErrorCode::Ok};

    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kFinishing},
    };

    PhaseMap m_commonMap{
        {MsgId::kError, std::bind(&CampaignPhaseActivate::Error, this, std::placeholders::_1)},
        {MsgId::kPmCurrentStatus, std::bind(&CampaignPhaseActivate::pmCurrentStatusIdle, this, std::placeholders::_1)},
        {MsgId::kVpmRollback, std::bind(&CampaignPhaseActivate::vpmRollback, this, std::placeholders::_1)},
        {MsgId::kVpmRevert, std::bind(&CampaignPhaseActivate::vpmRevert, this, std::placeholders::_1)},
        {MsgId::kVdaGetSwProcessProgress, std::bind(&CampaignPhaseActivate::vdaGetSwProcessProgress, this, std::placeholders::_1)},
        {MsgId::kVpmGetUpgradeResult, std::bind(&CampaignPhaseActivate::vpmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseActivate::pmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&CampaignPhaseActivate::vpmGetCampaignHistory, this, std::placeholders::_1)},
        {MsgId::kPmGetHistory, std::bind(&CampaignPhaseActivate::pmGetCampaignHistory, this, std::placeholders::_1)},
    };

    PhaseMap m_idleMap{
        {MsgId::kVpmActivate, std::bind(&CampaignPhaseActivate::vpmActivate, this, std::placeholders::_1)},
        {MsgId::kAllStepDone, std::bind(&CampaignPhaseActivate::allStepDone, this, std::placeholders::_1)},
    };

    PhaseMap m_approvingMap{
        {MsgId::kVpmCancel, std::bind(&CampaignPhaseActivate::vpmCancelAp, this, std::placeholders::_1)},
        {MsgId::kVsmSafetyState, std::bind(&CampaignPhaseActivate::vsmSafetyState, this, std::placeholders::_1)},
        {MsgId::kVdaDriverApproval, std::bind(&CampaignPhaseActivate::vdaDriverApproval, this, std::placeholders::_1)},
    };

    PhaseMap m_workingMap{
        {MsgId::kVpmCancel, std::bind(&CampaignPhaseActivate::vpmCancelWk, this, std::placeholders::_1)},
        {MsgId::kPmActivate, std::bind(&CampaignPhaseActivate::pmActivateRes, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kApproving, m_approvingMap},
        {StsId::kWorking, m_workingMap},
    };
};

std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseActivate::StsId& stsId);

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
