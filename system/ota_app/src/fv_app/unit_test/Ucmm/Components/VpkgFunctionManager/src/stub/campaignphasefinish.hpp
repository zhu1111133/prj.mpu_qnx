#ifndef UCMM_VPKGFUNCTIONMANAGER_CAMPAIGNPHASEFINISH_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_CAMPAIGNPHASEFINISH_STUB_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "message_vsm.hpp"
#include "componentParameterRef.hpp"

#ifndef kActivateDone
#define kActivateDone kVpmFinish
#endif
#ifndef kRollbackDone
#define kRollbackDone kVpmRollback
#endif
#ifndef kVehicleCheckDone
#define kVehicleCheckDone kVdaAllowCampaign
#endif
#ifndef kVpmCancel
#define kVpmCancel kVdaCancelCampaign
#endif

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::com::EventId;
using swupdate::com::kNewSeqId;
using swupdate::com::SeqId;

class CampaignPhaseFinish : public CampaignPhaseBase
{
public:
    using SeqIdCntMap = Map<SeqId, int16_t>;
    using NotIdleMap = Map<UCMIdentifierType, bool>;

    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kVehicleChecking = 1U,
        kFinishing = 2U,
        kDone = 3U,
    };

    CampaignPhaseFinish(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr)
        : CampaignPhaseBase{paraRef, PhaseId::kFinishing, event, stepMgr, subMgr}
        , m_stsId{StsId::kIdle}
        , m_pkgMgr{pkgMgr}
        , m_activateSeqId{0}
    {
    }

    ~CampaignPhaseFinish() override = default;
    CampaignPhaseFinish() = delete;
    CampaignPhaseFinish(const CampaignPhaseFinish&) = delete;
    CampaignPhaseFinish(CampaignPhaseFinish&&) = delete;
    CampaignPhaseFinish& operator=(const CampaignPhaseFinish&) = delete;
    CampaignPhaseFinish& operator=(CampaignPhaseFinish&&) = delete;

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(StsId stsId);
    void setSeqIdCnt(SeqId seqid);
    int16_t getSeqIdCnt(SeqId seqid);
    void setNotIdle(const UCMIdentifierType& ucmid);
    UInt64 getNotIdle(const UCMIdentifierType& ucmid);

    PhaseId activateDone(const Message& msg);
    PhaseId vsmVehicleCheck(Message& msg);
    PhaseId vehicleCheckDone(Message& msg);
    PhaseId rollbackDone(Message& msg);
    PhaseId vpmCancel(const Message& msg);
    PhaseId pmFinishRes(Message& msg);
    PhaseId pmCurrentStatusIdle(Message& msg);

    void finishProc();
    void cancelProc(SeqId seqId, bool req) const;

    StsId m_stsId;
    PkgMgr::Ptr m_pkgMgr;
    SeqIdCntMap m_seqIdCntMap{};
    NotIdleMap m_notIdleMap{};
    SeqId m_activateSeqId;
    swupdate::com::ErrorCode m_finishErrorCode{swupdate::com::ErrorCode::Ok};

    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
    };

    PhaseMap m_commonMap{
        {MsgId::kError, std::bind(&CampaignPhaseFinish::Error, this, std::placeholders::_1)},
        {MsgId::kPmCurrentStatus, std::bind(&CampaignPhaseFinish::pmCurrentStatusIdle, this, std::placeholders::_1)},
        {MsgId::kVdaGetSwProcessProgress, std::bind(&CampaignPhaseFinish::vdaGetSwProcessProgress, this, std::placeholders::_1)},
        {MsgId::kVpmGetUpgradeResult, std::bind(&CampaignPhaseFinish::vpmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseFinish::pmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&CampaignPhaseFinish::vpmGetCampaignHistory, this, std::placeholders::_1)},
        {MsgId::kPmGetHistory, std::bind(&CampaignPhaseFinish::pmGetCampaignHistory, this, std::placeholders::_1)},
    };

    PhaseMap m_idleMap{
        {MsgId::kActivateDone, std::bind(&CampaignPhaseFinish::activateDone, this, std::placeholders::_1)},
        {MsgId::kVpmFinish, std::bind(&CampaignPhaseFinish::activateDone, this, std::placeholders::_1)},
        {MsgId::kRollbackDone, std::bind(&CampaignPhaseFinish::rollbackDone, this, std::placeholders::_1)},
    };

    PhaseMap m_vehicleCheckingMap{
        {MsgId::kVsmVehicleCheck, std::bind(&CampaignPhaseFinish::vsmVehicleCheck, this, std::placeholders::_1)},
        {MsgId::kVehicleCheckDone, std::bind(&CampaignPhaseFinish::vehicleCheckDone, this, std::placeholders::_1)},
        {MsgId::kVpmCancel, std::bind(&CampaignPhaseFinish::vpmCancel, this, std::placeholders::_1)},
    };

    PhaseMap m_finishingMap{
        {MsgId::kPmFinish, std::bind(&CampaignPhaseFinish::pmFinishRes, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kVehicleChecking, m_vehicleCheckingMap},
        {StsId::kFinishing, m_finishingMap},
    };
};

std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseFinish::StsId& stsId);

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
