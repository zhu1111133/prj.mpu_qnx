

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/campaignphasevp.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEVP_HPP
#define CAMPAIGNPHASEVP_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "componentParameterRef.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2502, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class CampaignPhaseVp : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseVp>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kChecking = 1U,
        kWorking = 2U,
        kDone = 3U,
        kCancelling = 4U,
    };

    CampaignPhaseVp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseVp(const CampaignPhaseVp&) = delete;
    /// Move Semantics
    CampaignPhaseVp(CampaignPhaseVp&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseVp& operator=(const CampaignPhaseVp& that) = delete;
    /// Move Semantics
    CampaignPhaseVp& operator=(CampaignPhaseVp&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseVp() noexcept override;

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);
    PhaseId startVehiclePackageReq(const Message& msg);
    PhaseId transferVehiclePackageRes(const Message& msg);
    PhaseId transferVehiclePackageDataReq(const Message& msg);
    PhaseId transferVehiclePackageDataRes(const Message& msg);

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseVp"; } /* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */

    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kSwp},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseVp::Error, this, std::placeholders::_1)},
        {MsgId::kFuncStartVehiclePackage, std::bind(&CampaignPhaseVp::startVehiclePackageReq, this, std::placeholders::_1)},
    };

    PhaseMap m_checkingMap{
        {MsgId::kError, std::bind(&CampaignPhaseVp::Error, this, std::placeholders::_1)},
    };

    PhaseMap m_workingMap{
        {MsgId::kError, std::bind(&CampaignPhaseVp::Error, this, std::placeholders::_1)},
        {MsgId::kFuncTransferVehiclePackage, std::bind(&CampaignPhaseVp::transferVehiclePackageRes, this, std::placeholders::_1)},
        {MsgId::kUcmmVehiclePackageTransfer, std::bind(&CampaignPhaseVp::transferVehiclePackageDataReq, this, std::placeholders::_1)},
        {MsgId::kFuncTransferVehiclePackageData, std::bind(&CampaignPhaseVp::transferVehiclePackageDataRes, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kChecking, m_checkingMap},
        {StsId::kWorking, m_workingMap},
    };

    StsId m_stsId{StsId::kIdle};

    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
    std::atomic<Bool> m_endPercent;
    std::thread m_percentThread{};
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseVp::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseVp::StsId, String> stsMapStr =
        {
            {CampaignPhaseVp::StsId::kIdle, "kIdle"},
            {CampaignPhaseVp::StsId::kChecking, "kChecking"},
            {CampaignPhaseVp::StsId::kWorking, "kWorking"},
            {CampaignPhaseVp::StsId::kCancelling, "kCancelling"},
            {CampaignPhaseVp::StsId::kDone, "kDone"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEVP_HPP
