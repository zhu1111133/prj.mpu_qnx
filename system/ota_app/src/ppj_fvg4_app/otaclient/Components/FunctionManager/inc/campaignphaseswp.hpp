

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphaseswp.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASESWP_HPP
#define CAMPAIGNPHASESWP_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "componentParameterRef.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1055, 1074, 2322, 2328, 2336, 2502, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class CampaignPhaseSwp : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseSwp>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kChecking = 1U,
        kWorking = 2U,
        kDone = 3U,
        kCancelling = 4U,
    };

    ///  constructor
    CampaignPhaseSwp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseSwp(const CampaignPhaseSwp&) = delete;
    /// Move Semantics
    CampaignPhaseSwp(CampaignPhaseSwp&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseSwp& operator=(const CampaignPhaseSwp& that) = delete;
    /// Move Semantics
    CampaignPhaseSwp& operator=(CampaignPhaseSwp&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseSwp() noexcept override;

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);
    PhaseId transferSoftwarePackageDataReq(Message& msg);
    PhaseId transferSoftwarePackageDataRes(Message& msg);
    PhaseId startUpdating(const Message& msg);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseSwp"; } /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */

#if 0
    // currently, this function not used by any event, but future maybe.
    PhaseId updateFailed(Message& msg);
#endif

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kUpdating},
        {StsId::kCancelling, PhaseId::kCancelling},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseSwp::Error, this, std::placeholders::_1)},
        {MsgId::kUcmmSoftwarePackageTransfer, std::bind(&CampaignPhaseSwp::transferSoftwarePackageDataReq, this, std::placeholders::_1)},
    };

    PhaseMap m_checkingMap{
        {MsgId::kError, std::bind(&CampaignPhaseSwp::Error, this, std::placeholders::_1)},
    };

    PhaseMap m_workingMap{
        {MsgId::kError, std::bind(&CampaignPhaseSwp::Error, this, std::placeholders::_1)},
        {MsgId::kUcmmSoftwarePackageTransfer, std::bind(&CampaignPhaseSwp::transferSoftwarePackageDataReq, this, std::placeholders::_1)},
        {MsgId::kFuncTransferSoftwarePackageData, std::bind(&CampaignPhaseSwp::transferSoftwarePackageDataRes, this, std::placeholders::_1)},
        {MsgId::kUcmmStartUpdating, std::bind(&CampaignPhaseSwp::startUpdating, this, std::placeholders::_1)},

    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kChecking, m_checkingMap},
        {StsId::kWorking, m_workingMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseSwp::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseSwp::StsId, String> stsMapStr =
        {
            {CampaignPhaseSwp::StsId::kIdle, "kIdle"},
            {CampaignPhaseSwp::StsId::kChecking, "kChecking"},
            {CampaignPhaseSwp::StsId::kWorking, "kWorking"},
            {CampaignPhaseSwp::StsId::kCancelling, "kCancelling"},
            {CampaignPhaseSwp::StsId::kDone, "kDone"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASESWP_HPP
