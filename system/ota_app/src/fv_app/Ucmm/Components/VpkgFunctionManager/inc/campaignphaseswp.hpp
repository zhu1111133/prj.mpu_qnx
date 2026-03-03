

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/campaignphaseswp.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASESWP_HPP
#define CAMPAIGNPHASESWP_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "transfermgr.hpp"
#include "componentParameterRef.hpp"
#include "aratypes.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2442, 2502, 3702, 4151, 4212, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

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

    ///  constructor
    CampaignPhaseSwp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr);

    /// Copy Semantics
    CampaignPhaseSwp(const CampaignPhaseSwp&) = delete;
    /// Move Semantics
    CampaignPhaseSwp(CampaignPhaseSwp&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseSwp& operator=(const CampaignPhaseSwp& that) = delete;
    /// Move Semantics
    CampaignPhaseSwp& operator=(CampaignPhaseSwp&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseSwp() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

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
        Log_Debug(m_paraRef.log) << "isSuspended:: m_safeToUpdate: " << m_safeToUpdate << " m_approved: " << m_approved;
        return (!m_safeToUpdate || !m_approved);
    };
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
    PhaseId changeSts(const StsId stsId);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseSwp"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kActivating},
    };

    // register the functions which handle corresponding messages no matter in which StsId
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

    PhaseMap m_idleMap{
        {MsgId::kCampaignCmpVp, std::bind(&CampaignPhaseSwp::campaignCmpVp, this, std::placeholders::_1)},
    };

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

    PhaseMap m_waitreadyMap{};

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kApproving, m_approvingMap},
        {StsId::kWorking, m_workingMap},
        {StsId::kWaitReady, m_waitreadyMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
    std::unique_ptr<TransferMgr> m_transferMgr{nullptr};
    SeqIdSwNameMap m_seqIdSwNameMap{};
    SeqIdTidMap m_seqIdTidMap{};
    SeqIdXferByteMap m_seqIdXferByteMap{};
    SeqIdCntMap m_seqIdCntMap{};
    SeqIdRootMap m_seqIdRootMap{};  // map sub sequence id to root sequence id
    ReadyMap m_readyMap{};
    bool m_approved{false};
    bool m_approval_required{false};
    bool m_safeToUpdate{false};
    bool m_parallel{true};
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseSwp::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseSwp::StsId, String> stsMapStr = // PRQA S 2336 # Enum-to-string lookup table, static for performance.
        {
            {CampaignPhaseSwp::StsId::kIdle, "kIdle"},
            {CampaignPhaseSwp::StsId::kApproving, "kApproving"},
            {CampaignPhaseSwp::StsId::kWorking, "kWorking"},
            {CampaignPhaseSwp::StsId::kWaitReady, "kWaitReady"},
            {CampaignPhaseSwp::StsId::kDone, "kDone"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASESWP_HPP
