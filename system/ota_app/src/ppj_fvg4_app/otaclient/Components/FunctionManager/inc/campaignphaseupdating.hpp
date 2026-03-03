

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphaseupdating.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEUPDATING_HPP
#define CAMPAIGNPHASEUPDATING_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "componentParameterRef.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2502, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class CampaignPhaseUpdating : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseUpdating>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kUpdating = 1U,
        kReverting = 2U,
        kCancelling = 3U,
        kDone = 4U,
    };

    /// Explicit parameterized constructor
    CampaignPhaseUpdating(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseUpdating(const CampaignPhaseUpdating&) = delete;
    /// Move Semantics
    CampaignPhaseUpdating(CampaignPhaseUpdating&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseUpdating& operator=(const CampaignPhaseUpdating& that) = delete;
    /// Move Semantics
    CampaignPhaseUpdating& operator=(CampaignPhaseUpdating&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseUpdating() noexcept override = default;

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);
    PhaseId startUpdating(const Message& msg);

    PhaseId updateFailed(const Message& msg);
    PhaseId updateFinish(Message& msg);
    PhaseId cancelAsRevert(const Message& msg);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseUpdating"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kReverting, PhaseId::kReverting},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kIdle},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseUpdating::Error, this, std::placeholders::_1)},
        {MsgId::kFuncStartUpdating, std::bind(&CampaignPhaseUpdating::startUpdating, this, std::placeholders::_1)},
    };

    PhaseMap m_updatingMap{
        {MsgId::kError, std::bind(&CampaignPhaseUpdating::Error, this, std::placeholders::_1)},
        {MsgId::kUcmmCancellingUpdate, std::bind(&CampaignPhaseUpdating::updateFailed, this, std::placeholders::_1)},
        {MsgId::kUcmmUpdateFinish, std::bind(&CampaignPhaseUpdating::updateFinish, this, std::placeholders::_1)},
        {MsgId::kUcmmCancelAsRevert, std::bind(&CampaignPhaseUpdating::cancelAsRevert, this, std::placeholders::_1)},
        {MsgId::kFuncGetCampaignHistory, std::bind(&CampaignPhaseUpdating::getCampaignHistoryRes, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kUpdating, m_updatingMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseUpdating::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseUpdating::StsId, String> stsMapStr =
        {
            {CampaignPhaseUpdating::StsId::kIdle, "kIdle"},
            {CampaignPhaseUpdating::StsId::kUpdating, "kUpdating"},
            {CampaignPhaseUpdating::StsId::kReverting, "kReverting"},
            {CampaignPhaseUpdating::StsId::kCancelling, "kCancelling"},
            {CampaignPhaseUpdating::StsId::kDone, "kDone"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEUPDATING_HPP
