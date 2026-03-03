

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

/// @file         src/app/otaclient/Components/FunctionManager/campaignphasecheck.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASECHECK_HPP
#define CAMPAIGNPHASECHECK_HPP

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
class CampaignPhaseCheck : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseCheck>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kSecurityCheck = 1U,
        kChecking = 2U,
        kModeChange = 3U,
        kModeRestore = 4U,
        kDone = 5U,
        kCancelling = 6U,
        kReverting = 7U,
    };
    /// constructor
    CampaignPhaseCheck(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseCheck(const CampaignPhaseCheck&) = delete;
    /// Move Semantics
    CampaignPhaseCheck(CampaignPhaseCheck&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseCheck& operator=(const CampaignPhaseCheck& that) = delete;
    /// Move Semantics
    CampaignPhaseCheck& operator=(CampaignPhaseCheck&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseCheck() noexcept override = default;

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);
    PhaseId daUpgradeStart(const Message& msg);
    PhaseId diagUpgradeStart(const Message& msg);
    //PhaseId daFinish(const Message& msg);
    PhaseId getVariantInfoRes(Message& msg);
    PhaseId vehicleStatusCheckReq(const Message& msg);
    PhaseId vehicleStatusCheckRes(Message& msg);

    PhaseId verifyCheckReq(Message& msg);
    PhaseId verifyCheckRes(Message& msg);

    PhaseId systemModeChangeRes(const Message& msg);
    PhaseId postStatusCheckReq(const Message& msg);
    PhaseId restoreUpdateCampaign(const Message& msg);

    PhaseId securityLifeCycleRes(Message& msg);
    void setFingerInfo() const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseCheck"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kSecurityCheck, PhaseId::kIdle},
        {StsId::kModeRestore, PhaseId::kActivating},
        {StsId::kCancelling, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kVp},
        {StsId::kReverting, PhaseId::kReverting},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseCheck::Error, this, std::placeholders::_1)},
        {MsgId::kDaUpgradeStart, std::bind(&CampaignPhaseCheck::daUpgradeStart, this, std::placeholders::_1)},
        {MsgId::kDiagVerifyCheck, std::bind(&CampaignPhaseCheck::verifyCheckReq, this, std::placeholders::_1)},
        {MsgId::kDiagUpgradeStart, std::bind(&CampaignPhaseCheck::diagUpgradeStart, this, std::placeholders::_1)},
        {MsgId::kStmEnterUpdateMode, std::bind(&CampaignPhaseCheck::postStatusCheckReq, this, std::placeholders::_1)},
        {MsgId::kStmExitUpdateMode, std::bind(&CampaignPhaseCheck::restoreUpdateCampaign, this, std::placeholders::_1)},
        //{MsgId::kDaFinishAndReboot, std::bind(&CampaignPhaseCheck::daFinish, this, std::placeholders::_1)},
    };

    PhaseMap m_checkingMap{
        {MsgId::kError, std::bind(&CampaignPhaseCheck::Error, this, std::placeholders::_1)},
        {MsgId::kFuncGetVariantInfo, std::bind(&CampaignPhaseCheck::getVariantInfoRes, this, std::placeholders::_1)},
        {MsgId::kSecurityCheck, std::bind(&CampaignPhaseCheck::verifyCheckRes, this, std::placeholders::_1)},
        {MsgId::kFuncGetVehicleStatus, std::bind(&CampaignPhaseCheck::vehicleStatusCheckRes, this, std::placeholders::_1)},
        {MsgId::kSecurityLifeCycle, std::bind(&CampaignPhaseCheck::securityLifeCycleRes, this, std::placeholders::_1)},
    };

    PhaseMap m_ModeChangeMap{
        {MsgId::kError, std::bind(&CampaignPhaseCheck::Error, this, std::placeholders::_1)},
        {MsgId::kFuncChangeSystemMode, std::bind(&CampaignPhaseCheck::systemModeChangeRes, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kChecking, m_checkingMap},
        {StsId::kModeChange, m_ModeChangeMap},
    };

    StsId m_stsId{StsId::kIdle};

    PkgMgr::Ptr m_pkgMgr;  /// package manager object
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseCheck::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseCheck::StsId, String> stsMapStr =
        {
            {CampaignPhaseCheck::StsId::kIdle, "kIdle"},
            {CampaignPhaseCheck::StsId::kSecurityCheck, "kSecurityCheck"},
            {CampaignPhaseCheck::StsId::kChecking, "kChecking"},
            {CampaignPhaseCheck::StsId::kModeChange, "kModeChange"},
            {CampaignPhaseCheck::StsId::kModeRestore, "kModeRestore"},
            {CampaignPhaseCheck::StsId::kDone, "kDone"},
            {CampaignPhaseCheck::StsId::kCancelling, "kCancelling"},
            {CampaignPhaseCheck::StsId::kReverting, "kReverting"},
        };

    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASECHECK_HPP
