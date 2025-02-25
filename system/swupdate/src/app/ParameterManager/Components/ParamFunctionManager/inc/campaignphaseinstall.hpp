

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

/// @file         src/app/ParameterManager/Components/ParamFunctionManager/campaignphaseinstall.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEINSTALL_HPP
#define CAMPAIGNPHASEINSTALL_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
class CampaignPhaseInstall : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseInstall>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kInstallPreCheck = 1U,
        kDone = 2U,
        kFailed = 3U,

    };
    /// Explicit parameterized constructor
    CampaignPhaseInstall(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseInstall(const CampaignPhaseInstall&) = delete;
    /// Move Semantics
    CampaignPhaseInstall(CampaignPhaseInstall&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseInstall& operator=(const CampaignPhaseInstall& that) = delete;
    /// Move Semantics
    CampaignPhaseInstall& operator=(CampaignPhaseInstall&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseInstall() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);

    PhaseId installPreCheck(const Message& msg);
    PhaseId installParameterHashRes(Message& msg);

    PhaseId backupPkg(const Message& msg) const;
    PhaseId revertPkg(const Message& msg) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseInstall"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap = {
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kFailed, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kActivating},
    };

    PhaseMap m_idleMap = {
        {MsgId::kError, std::bind(&CampaignPhaseInstall::Error, this, std::placeholders::_1)},
        {MsgId::kParameterFuncInstallPreCheck, std::bind(&CampaignPhaseInstall::installPreCheck, this, std::placeholders::_1)},
        {MsgId::kParameterFuncRollback, std::bind(&CampaignPhaseInstall::revertPkg, this, std::placeholders::_1)},
        {MsgId::kParameterFuncFinish, std::bind(&CampaignPhaseInstall::backupPkg, this, std::placeholders::_1)}};

    PhaseMap m_installPreCheckMap = {
        {MsgId::kError, std::bind(&CampaignPhaseInstall::Error, this, std::placeholders::_1)},
        {MsgId::kSecurityHashCal, std::bind(&CampaignPhaseInstall::installParameterHashRes, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap = {
        {StsId::kIdle, m_idleMap},
        {StsId::kInstallPreCheck, m_installPreCheckMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseInstall::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseInstall::StsId, String> stsMapStr =
        {
            {CampaignPhaseInstall::StsId::kIdle, "kIdle"},
            {CampaignPhaseInstall::StsId::kInstallPreCheck, "kInstallPreCheck"},
            {CampaignPhaseInstall::StsId::kDone, "kDone"},
            {CampaignPhaseInstall::StsId::kFailed, "kFailed"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace param
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEINSTALL_HPP
