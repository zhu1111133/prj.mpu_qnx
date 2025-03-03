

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

/// @file         src/app/ParameterManager/Components/ParamFunctionManager/campaignphaseintegritycheck.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEINTEGRITYCHECK_HPP
#define CAMPAIGNPHASEINTEGRITYCHECK_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
class CampaignPhaseIntegrityCheck : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseIntegrityCheck>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kInstallParameterCheck = 1U,
        kBackupParameterCheck = 2U,
        kRecoveryPkg = 3U,
        kDone = 4U,
        kFailed = 5U,

    };

    /// Explicit parameterized constructor
    CampaignPhaseIntegrityCheck(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr);

    /// Copy Semantics
    CampaignPhaseIntegrityCheck(const CampaignPhaseIntegrityCheck&) = delete;
    /// Move Semantics
    CampaignPhaseIntegrityCheck(CampaignPhaseIntegrityCheck&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseIntegrityCheck& operator=(const CampaignPhaseIntegrityCheck& that) = delete;
    /// Move Semantics
    CampaignPhaseIntegrityCheck& operator=(CampaignPhaseIntegrityCheck&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseIntegrityCheck() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);

    PhaseId integrityCheck(const Message& msg);
    PhaseId installParameterCheck(const Message& msg);
    PhaseId backUpParameterCheck(const Message& msg);

    PhaseId recoveryPkg(const Message& msg);

    PhaseId installParameterHashRes(Message& msg);
    PhaseId backUpParameterHashRes(Message& msg);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseIntegrityCheck"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap = {
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kFailed, PhaseId::kCancelling},
        {StsId::kDone, PhaseId::kActivating},
    };

    PhaseMap m_idleMap = {
        {MsgId::kError, std::bind(&CampaignPhaseIntegrityCheck::Error, this, std::placeholders::_1)},
        {MsgId::kParameterFuncIntegrityCheck, std::bind(&CampaignPhaseIntegrityCheck::integrityCheck, this, std::placeholders::_1)}};

    PhaseMap m_installCheckMap = {
        {MsgId::kError, std::bind(&CampaignPhaseIntegrityCheck::Error, this, std::placeholders::_1)},
        {MsgId::kSecurityHashCal, std::bind(&CampaignPhaseIntegrityCheck::installParameterHashRes, this, std::placeholders::_1)},
        {MsgId::kParameterFuncInstallPkgCheck, std::bind(&CampaignPhaseIntegrityCheck::installParameterCheck, this, std::placeholders::_1)}};

    PhaseMap m_backupCheckMap = {
        {MsgId::kError, std::bind(&CampaignPhaseIntegrityCheck::Error, this, std::placeholders::_1)},
        {MsgId::kSecurityHashCal, std::bind(&CampaignPhaseIntegrityCheck::backUpParameterHashRes, this, std::placeholders::_1)},
        {MsgId::kParameterFuncBackupPkgCheck, std::bind(&CampaignPhaseIntegrityCheck::backUpParameterCheck, this, std::placeholders::_1)}};

    PhaseMap m_recoveryPkgMap = {
        {MsgId::kError, std::bind(&CampaignPhaseIntegrityCheck::Error, this, std::placeholders::_1)},
        {MsgId::kParameterFuncRecoveryPkg, std::bind(&CampaignPhaseIntegrityCheck::recoveryPkg, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap = {
        {StsId::kIdle, m_idleMap},
        {StsId::kInstallParameterCheck, m_installCheckMap},
        {StsId::kBackupParameterCheck, m_backupCheckMap},
        {StsId::kRecoveryPkg, m_recoveryPkgMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object

    Bool m_install_parameter_flag{true};
    Bool m_backup_parameter_flag{true};
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseIntegrityCheck::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseIntegrityCheck::StsId, String> stsMapStr =
        {
            {CampaignPhaseIntegrityCheck::StsId::kIdle, "kIdle"},
            {CampaignPhaseIntegrityCheck::StsId::kInstallParameterCheck, "kInstallParameterCheck"},
            {CampaignPhaseIntegrityCheck::StsId::kBackupParameterCheck, "kBackupParameterCheck"},
            {CampaignPhaseIntegrityCheck::StsId::kRecoveryPkg, "kRecoveryPkg"},
            {CampaignPhaseIntegrityCheck::StsId::kDone, "kDone"},
            {CampaignPhaseIntegrityCheck::StsId::kFailed, "kFailed"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace param
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEINTEGRITYCHECK_HPP
