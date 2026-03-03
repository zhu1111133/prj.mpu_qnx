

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphasefinish.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEFINISH_HPP
#define CAMPAIGNPHASEFINISH_HPP
#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "datamgr.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2502, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class CampaignPhaseFinish : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseFinish>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kWorking = 1U,
        kDone = 2U,
        kReverting = 3U,
        kCancelling = 4U,
    };

    /// Explicit parameterized constructor
    CampaignPhaseFinish(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseFinish(const CampaignPhaseFinish&) = delete;
    /// Move Semantics
    CampaignPhaseFinish(CampaignPhaseFinish&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseFinish& operator=(const CampaignPhaseFinish& that) = delete;
    /// Move Semantics
    CampaignPhaseFinish& operator=(CampaignPhaseFinish&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseFinish() noexcept override = default;

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);
    PhaseId startFinishing(const Message& msg);
    PhaseId finishAndReboot(const Message& msg);
    PhaseId changeBootChainAndRollback(const Message& msg);
    PhaseId finishRes(Message& msg);
    PhaseId updateFinish(Message& msg);
    StsId finishResult(Bool result, Bool needGetErrorCode, swupdate::com::SeqId seqId) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseFinish"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kIdle},
        {StsId::kReverting, PhaseId::kReverting},
        {StsId::kCancelling, PhaseId::kCancelling},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseFinish::Error, this, std::placeholders::_1)},
        {MsgId::kFuncStartFinishing, std::bind(&CampaignPhaseFinish::startFinishing, this, std::placeholders::_1)},
    };

    PhaseMap m_workingMap{
        {MsgId::kError, std::bind(&CampaignPhaseFinish::Error, this, std::placeholders::_1)},
        {MsgId::kUcmmUpdateFinish, std::bind(&CampaignPhaseFinish::updateFinish, this, std::placeholders::_1)},
        {MsgId::kFuncFinish, std::bind(&CampaignPhaseFinish::finishRes, this, std::placeholders::_1)},
        {MsgId::kDaFinishAndReboot, std::bind(&CampaignPhaseFinish::finishAndReboot, this, std::placeholders::_1)},
        {MsgId::kDaChangeBootChain, std::bind(&CampaignPhaseFinish::changeBootChainAndRollback, this, std::placeholders::_1)},
        {MsgId::kFuncGetCampaignHistory, std::bind(&CampaignPhaseFinish::getCampaignHistoryRes, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kWorking, m_workingMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    Bool m_rebootByDa;
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseFinish::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseFinish::StsId, String> stsMapStr =
        {
            {CampaignPhaseFinish::StsId::kIdle, "kIdle"},
            {CampaignPhaseFinish::StsId::kWorking, "kWorking"},
            {CampaignPhaseFinish::StsId::kDone, "kDone"},
            {CampaignPhaseFinish::StsId::kReverting, "kReverting"},
            {CampaignPhaseFinish::StsId::kCancelling, "kCancelling"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASECANCEL_HPP
