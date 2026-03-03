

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/campaignphasecancel.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASECANCEL_HPP
#define CAMPAIGNPHASECANCEL_HPP
#include "campaignphasebase.hpp"
#include "aratypes.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2502, 2524, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::com::EventId;
using swupdate::com::kNewSeqId;
using swupdate::com::SeqId;

// This class is for handling revert/rollback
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

    /// Explicit parameterized constructor
    CampaignPhaseCancel(ComponentParameterRef& paraRef, Event& event, StepMgr& steMgr, SubMgr& subMgr);

    /// Copy Semantics
    CampaignPhaseCancel(const CampaignPhaseCancel&) = delete;
    /// Move Semantics
    CampaignPhaseCancel(CampaignPhaseCancel&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseCancel& operator=(const CampaignPhaseCancel& that) = delete;
    /// Move Semantics
    CampaignPhaseCancel& operator=(CampaignPhaseCancel&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseCancel() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseCancel"; }

private:
    PhaseId changeSts(const StsId stsId);
    void setNotIdle(const UCMIdentifierType& ucmid);
    UInt64 getNotIdle(const UCMIdentifierType& ucmid);
    ARATypes::PackageManagerStatusType revertProc(const UCMIdentifierType& ucmid) const;
    ARATypes::PackageManagerStatusType rollbackProc(const UCMIdentifierType& ucmid) const;
//#if 0
//    bool cancelProc(const UCMIdentifierType& ucmid);
//#endif
    PhaseId cancelAsRevert(const Message& msg);
    PhaseId cancelAsRollback(Message& msg);
    PhaseId pmRevertRes(Message& msg);
    PhaseId pmRollbackRes(Message& msg);
    PhaseId pmFinishRes(const Message& msg);
    PhaseId pmCurrentStatusIdle(Message& msg);
//#if 0
//    PhaseId pmCurrentStatusRv(Message& msg);
//    PhaseId pmCurrentStatusRb(Message& msg);
//#endif

    StsId m_stsId;
    NotIdleMap m_notIdleMap{};
    SeqId m_seqid{kNewSeqId};
    swupdate::com::ErrorCode m_errorCode{swupdate::com::ErrorCode::Ok};

    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kDone, PhaseId::kIdle},
        {StsId::kIdle, PhaseId::kFinishing},
    };

    // register the functions which handle corresponding messages no matter in which StsId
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

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseCancel::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseCancel::StsId, String> stsMapStr = // PRQA S 2336 # Enum-to-string lookup table, static for performance.
        {
            {CampaignPhaseCancel::StsId::kIdle, "kIdle"},
            {CampaignPhaseCancel::StsId::kRevert, "kRevert"},
            {CampaignPhaseCancel::StsId::kRollback, "kRollback"},
            {CampaignPhaseCancel::StsId::kDone, "kDone"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASECANCEL_HPP
