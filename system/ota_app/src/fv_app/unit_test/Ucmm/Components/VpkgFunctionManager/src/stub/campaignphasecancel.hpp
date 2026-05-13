#ifndef UCMM_VPKGFUNCTIONMANAGER_CAMPAIGNPHASECANCEL_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_CAMPAIGNPHASECANCEL_STUB_HPP

#include "campaignphasebase.hpp"
#include "aratypes.hpp"

#ifndef kCancelAsRevert
#define kCancelAsRevert kFuncCancelAsRevert
#endif
#ifndef kCancelAsRollback
#define kCancelAsRollback kFuncCancelAsRollback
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

class CampaignPhaseCancel : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseCancel>;
    using SeqIdCntMap = Map<SeqId, int16_t>;
    using NotIdleMap = Map<UCMIdentifierType, bool>;

    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kRevert = 1U,
        kRollback = 2U,
        kDone = 3U,
    };

    CampaignPhaseCancel(ComponentParameterRef& paraRef, Event& event, StepMgr& stepMgr, SubMgr& subMgr);
    ~CampaignPhaseCancel() override = default;

    CampaignPhaseCancel(const CampaignPhaseCancel&) = delete;
    CampaignPhaseCancel(CampaignPhaseCancel&&) noexcept = delete;
    CampaignPhaseCancel& operator=(const CampaignPhaseCancel&) = delete;
    CampaignPhaseCancel& operator=(CampaignPhaseCancel&&) = delete;

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(StsId stsId);
    void setNotIdle(const UCMIdentifierType& ucmid);
    UInt64 getNotIdle(const UCMIdentifierType& ucmid);
    ARATypes::PackageManagerStatusType revertProc(const UCMIdentifierType& ucmid) const;
    ARATypes::PackageManagerStatusType rollbackProc(const UCMIdentifierType& ucmid) const;

    PhaseId cancelAsRevert(const Message& msg);
    PhaseId cancelAsRollback(Message& msg);
    PhaseId pmRevertRes(Message& msg);
    PhaseId pmRollbackRes(Message& msg);
    PhaseId pmFinishRes(const Message& msg);
    PhaseId pmCurrentStatusIdle(Message& msg);

    StsId m_stsId;
    NotIdleMap m_notIdleMap{};
    SeqId m_seqid{kNewSeqId};
    swupdate::com::ErrorCode m_errorCode{swupdate::com::ErrorCode::Ok};

    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kDone, PhaseId::kIdle},
        {StsId::kIdle, PhaseId::kFinishing},
    };

    PhaseMap m_commonMap{
        {MsgId::kError, std::bind(&CampaignPhaseCancel::Error, this, std::placeholders::_1)},
        {MsgId::kPmCurrentStatus, std::bind(&CampaignPhaseCancel::pmCurrentStatusIdle, this, std::placeholders::_1)},
        {MsgId::kVdaGetSwProcessProgress, std::bind(&CampaignPhaseCancel::vdaGetSwProcessProgress, this, std::placeholders::_1)},
        {MsgId::kVpmGetUpgradeResult, std::bind(&CampaignPhaseCancel::vpmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseCancel::pmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&CampaignPhaseCancel::vpmGetCampaignHistory, this, std::placeholders::_1)},
        {MsgId::kPmGetHistory, std::bind(&CampaignPhaseCancel::pmGetCampaignHistory, this, std::placeholders::_1)},
    };

    PhaseMap m_idleMap{
        {MsgId::kCancelAsRevert, std::bind(&CampaignPhaseCancel::cancelAsRevert, this, std::placeholders::_1)},
        {MsgId::kCancelAsRollback, std::bind(&CampaignPhaseCancel::cancelAsRollback, this, std::placeholders::_1)},
    };

    PhaseMap m_revertMap{
        {MsgId::kPmRevertProcessedSwPackages, std::bind(&CampaignPhaseCancel::pmRevertRes, this, std::placeholders::_1)},
    };

    PhaseMap m_rollbackMap{
        {MsgId::kPmRevertProcessedSwPackages, std::bind(&CampaignPhaseCancel::pmRevertRes, this, std::placeholders::_1)},
        {MsgId::kPmRollback, std::bind(&CampaignPhaseCancel::pmRollbackRes, this, std::placeholders::_1)},
        {MsgId::kPmFinish, std::bind(&CampaignPhaseCancel::pmFinishRes, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kRevert, m_revertMap},
        {StsId::kRollback, m_rollbackMap},
    };
};

std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseCancel::StsId& stsId);

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
