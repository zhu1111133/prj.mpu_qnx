#ifndef UCMM_VPKGFUNCTIONMANAGER_CAMPAIGNPHASESWP_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_CAMPAIGNPHASESWP_STUB_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "transfermgr.hpp"
#include "componentParameterRef.hpp"
#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class CampaignPhaseSwp : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseSwp>;
    using SeqIdTidMap = Map<swupdate::com::SeqId, ARATypes::TransferIdType>;
    using SeqIdSwNameMap = Map<swupdate::com::SeqId, SwNameType>;
    using SeqIdXferByteMap = Map<swupdate::com::SeqId, std::size_t>;
    using SeqIdCntMap = Map<swupdate::com::SeqId, int16_t>;
    using SeqIdRootMap = Map<swupdate::com::SeqId, swupdate::com::SeqId>;
    using ReadyMap = Map<UCMIdentifierType, bool>;

    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kApproving = 1U,
        kWorking = 2U,
        kWaitReady = 3U,
        kDone = 4U,
    };

    CampaignPhaseSwp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr);
    ~CampaignPhaseSwp() override = default;

    CampaignPhaseSwp(const CampaignPhaseSwp&) = delete;
    CampaignPhaseSwp(CampaignPhaseSwp&&) noexcept = delete;
    CampaignPhaseSwp& operator=(const CampaignPhaseSwp&) = delete;
    CampaignPhaseSwp& operator=(CampaignPhaseSwp&&) = delete;

    PhaseId proc(Message& msg) override;

    /* UT-only setters for driving specific internal states in tests. */
    void setParallel(bool v) { m_parallel = v; }
    void setSafeToUpdate(bool v) { m_safeToUpdate = v; }
    void setApproved(bool v) { m_approved = v; }
    void setStsId(StsId v) { m_stsId = v; }

private:
    void setSeqIdSwName(swupdate::com::SeqId seqid, const SwNameType& swname);
    SwNameType getSeqIdSwName(swupdate::com::SeqId seqid);
    void setSeqIdTid(swupdate::com::SeqId seqid, const ARATypes::TransferIdType& tid);
    ARATypes::TransferIdType getSeqIdTid(swupdate::com::SeqId seqid);
    void setSeqIdXterSize(swupdate::com::SeqId seqid, std::size_t size);
    std::size_t getSeqIdXterSize(swupdate::com::SeqId seqid);
    void setSeqIdCnt(swupdate::com::SeqId seqid);
    int16_t getSeqIdCnt(swupdate::com::SeqId seqid);
    void setSeqIdRoot(swupdate::com::SeqId subSeqId, swupdate::com::SeqId rootSeqId);
    swupdate::com::SeqId getSeqIdRoot(swupdate::com::SeqId seqid);

    void setWaitReady(const UCMIdentifierType& ucmid);
    std::size_t getWaitReady(const UCMIdentifierType& ucmid);
    std::tuple<std::size_t, Double> getTotal();
    std::unique_ptr<TransferMgr> buildTransferMgr();

    bool stepProc(StepMgr::StepCheck type, const UCMIdentifierType& ucmid, const SwNameType& swname = SwNameType());
    bool stepProc(StepMgr::StepCheck type, const ARATypes::TransferIdType& tid);
    void resumeStepProc();
    void approveProc(ARATypes::CampaignStateType state);
    bool allStepDoneProc();

    bool isSuspended() const
    {
        return (!m_safeToUpdate || !m_approved);
    }

    void processSwPackageReq(const ARATypes::TransferIdType& tid);
    void processSwPackageReq(const UCMIdentifierType& ucmid, const ARATypes::TransferIdType& tid);
    void requestedPackageReq();
    void requestedPackageReq(SwNameType const& swname);
    void requestSwPackageList(const Vector<SoftwarePackageName>& xferlist);
    void processSwPackageList(const Vector<SoftwarePackageName>& proclist);

    void campaignStateReq(ARATypes::CampaignStateType state) const;
    void campaignStateReq(bool suspended) const;
    void campaignStateReq(ARATypes::CampaignStateType state, bool suspended) const;

    bool checkNeedRsv(const SwNameType& swname) const;
    void storeUpgradedUcms(const String& ucmid) const;

    PhaseId campaignCmpVp(const Message& msg);
    PhaseId vpmTransferStart(Message& msg);
    PhaseId vpmTransferData(Message& msg);
    PhaseId vpmTransferExit(Message& msg);
    PhaseId vpmDeleteTransfer(Message& msg);
    PhaseId vpmCancel(Message& msg);
    PhaseId vpmRevert(const Message& msg);

    PhaseId pmTransferStart(Message& msg);
    PhaseId pmTransferData(Message& msg);
    PhaseId pmTransferExit(Message& msg);
    PhaseId pmDeleteTransfer(Message& msg);

    PhaseId vdaGetSwProcessProgress(Message& msg) override;
    PhaseId pmGetSwProcessProgress(Message& msg);
    PhaseId pmProcessSwPackage(Message& msg);
    PhaseId pmCurrentStatus(Message& msg);
    PhaseId vdaDriverApproval(Message& msg);
    PhaseId vsmSafetyState(Message& msg);
    PhaseId pmCurrentStatusWr(Message& msg);

private:
    PhaseId changeSts(StsId stsId);

    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kActivating},
    };

    PhaseMap m_commonMap{
        {MsgId::kError, std::bind(&CampaignPhaseSwp::Error, this, std::placeholders::_1)},
        {MsgId::kVpmCancel, std::bind(&CampaignPhaseSwp::vpmCancel, this, std::placeholders::_1)},
        {MsgId::kVpmRevert, std::bind(&CampaignPhaseSwp::vpmRevert, this, std::placeholders::_1)},
        {MsgId::kPmCurrentStatus, std::bind(&CampaignPhaseSwp::pmCurrentStatus, this, std::placeholders::_1)},
        {MsgId::kVdaGetSwProcessProgress, std::bind(&CampaignPhaseSwp::vdaGetSwProcessProgress, this, std::placeholders::_1)},
        {MsgId::kPmGetSwProcessProgress, std::bind(&CampaignPhaseSwp::pmGetSwProcessProgress, this, std::placeholders::_1)},
        {MsgId::kVpmGetUpgradeResult, std::bind(&CampaignPhaseSwp::vpmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseSwp::pmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&CampaignPhaseSwp::vpmGetCampaignHistory, this, std::placeholders::_1)},
        {MsgId::kPmGetHistory, std::bind(&CampaignPhaseSwp::pmGetCampaignHistory, this, std::placeholders::_1)},
    };

    PhaseMap m_idleMap{{MsgId::kCampaignCmpVp, std::bind(&CampaignPhaseSwp::campaignCmpVp, this, std::placeholders::_1)}};

    PhaseMap m_approvingMap{
        {MsgId::kVpmDeleteTransfer, std::bind(&CampaignPhaseSwp::vpmDeleteTransfer, this, std::placeholders::_1)},
        {MsgId::kPmTransferStart, std::bind(&CampaignPhaseSwp::pmTransferStart, this, std::placeholders::_1)},
        {MsgId::kPmTransferData, std::bind(&CampaignPhaseSwp::pmTransferData, this, std::placeholders::_1)},
        {MsgId::kPmTransferExit, std::bind(&CampaignPhaseSwp::pmTransferExit, this, std::placeholders::_1)},
        {MsgId::kPmDeleteTransfer, std::bind(&CampaignPhaseSwp::pmDeleteTransfer, this, std::placeholders::_1)},
        {MsgId::kPmProcessSwPackage, std::bind(&CampaignPhaseSwp::pmProcessSwPackage, this, std::placeholders::_1)},
        {MsgId::kVsmSafetyState, std::bind(&CampaignPhaseSwp::vsmSafetyState, this, std::placeholders::_1)},
        {MsgId::kVdaDriverApproval, std::bind(&CampaignPhaseSwp::vdaDriverApproval, this, std::placeholders::_1)},
    };

    PhaseMap m_workingMap{
        {MsgId::kVpmTransferStart, std::bind(&CampaignPhaseSwp::vpmTransferStart, this, std::placeholders::_1)},
        {MsgId::kVpmTransferData, std::bind(&CampaignPhaseSwp::vpmTransferData, this, std::placeholders::_1)},
        {MsgId::kVpmTransferExit, std::bind(&CampaignPhaseSwp::vpmTransferExit, this, std::placeholders::_1)},
        {MsgId::kVpmDeleteTransfer, std::bind(&CampaignPhaseSwp::vpmDeleteTransfer, this, std::placeholders::_1)},
        {MsgId::kPmTransferStart, std::bind(&CampaignPhaseSwp::pmTransferStart, this, std::placeholders::_1)},
        {MsgId::kPmTransferData, std::bind(&CampaignPhaseSwp::pmTransferData, this, std::placeholders::_1)},
        {MsgId::kPmTransferExit, std::bind(&CampaignPhaseSwp::pmTransferExit, this, std::placeholders::_1)},
        {MsgId::kPmDeleteTransfer, std::bind(&CampaignPhaseSwp::pmDeleteTransfer, this, std::placeholders::_1)},
        {MsgId::kPmProcessSwPackage, std::bind(&CampaignPhaseSwp::pmProcessSwPackage, this, std::placeholders::_1)},
        {MsgId::kVsmSafetyState, std::bind(&CampaignPhaseSwp::vsmSafetyState, this, std::placeholders::_1)},
    };

    PhaseMap m_waitreadyMap{
        {MsgId::kPmCurrentStatus, std::bind(&CampaignPhaseSwp::pmCurrentStatusWr, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kApproving, m_approvingMap},
        {StsId::kWorking, m_workingMap},
        {StsId::kWaitReady, m_waitreadyMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;
    std::unique_ptr<TransferMgr> m_transferMgr{nullptr};
    SeqIdSwNameMap m_seqIdSwNameMap{};
    SeqIdTidMap m_seqIdTidMap{};
    SeqIdXferByteMap m_seqIdXferByteMap{};
    SeqIdCntMap m_seqIdCntMap{};
    SeqIdRootMap m_seqIdRootMap{};
    ReadyMap m_readyMap{};
    bool m_approved{false};
    bool m_approval_required{false};
    bool m_safeToUpdate{false};
    bool m_parallel{true};
};

std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseSwp::StsId& stsId);

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
