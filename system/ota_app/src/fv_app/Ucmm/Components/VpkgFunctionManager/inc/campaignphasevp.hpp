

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/campaignphasevp.hpp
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
#include "vehiclepackage.hpp"
#include "aratypes.hpp"
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2502, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

//#include "ara/ara_ucm_ucmm_includes.h" /*PRQA S 1012 ++*/ // do not include any autosar headers in VpkgFunctionManager

namespace bosch
{
namespace bsw
{
namespace ucmm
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
        kActivating = 3U,
        kDone = 4U,
    };

    CampaignPhaseVp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr);

    /// Copy Semantics
    CampaignPhaseVp(const CampaignPhaseVp&) = delete;
    /// Move Semantics
    CampaignPhaseVp(CampaignPhaseVp&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseVp& operator=(const CampaignPhaseVp& that) = delete;
    /// Move Semantics
    CampaignPhaseVp& operator=(CampaignPhaseVp&&) = delete;

    /// Virtual destructor
    ~CampaignPhaseVp() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);

    PhaseId transferVehiclePackage(Message& msg);
    PhaseId transferData(Message& msg);
    PhaseId deleteTransfer(const Message& msg);
    PhaseId transferExit(Message& msg);
    // campaignphasevp is the first phase of campaign, for activate/cancel/revert message, forward it to campaignphaseactivate.
    PhaseId vpmActivate(Message& msg);
    PhaseId vpmCancel(Message& msg);
    PhaseId vpmRevert(Message& msg);
    PhaseId checkVPackage(Message& msg);
    PhaseId continueAfterRestart(Message& msg);

    Bool prepareWorkDir();
    void cleanupLastUpdateStatus() const;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseVp"; }

    VPkg::Ptr m_vpkg{nullptr};
    ARATypes::TransferIdType m_transferId;  // Id of Vpackage
    std::uint64_t m_expectedBytes;          // Total size
    std::uint64_t m_receivedBytes;          // Receive size
    std::uint64_t m_expectedBlock;
    Int32 m_fd;

    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kActivating, PhaseId::kActivating},
        {StsId::kDone, PhaseId::kSwp},
    };

    // register the functions which handle corresponding messages no matter in which StsId
    PhaseMap m_commonMap{
        {MsgId::kError, std::bind(&CampaignPhaseVp::Error, this, std::placeholders::_1)},
        {MsgId::kVdaGetSwProcessProgress, std::bind(&CampaignPhaseVp::vdaGetSwProcessProgress, this, std::placeholders::_1)},
        {MsgId::kVpmGetUpgradeResult, std::bind(&CampaignPhaseVp::vpmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseVp::pmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&CampaignPhaseVp::vpmGetCampaignHistory, this, std::placeholders::_1)},
        {MsgId::kPmGetHistory, std::bind(&CampaignPhaseVp::pmGetCampaignHistory, this, std::placeholders::_1)},
    };

    PhaseMap m_idleMap{
        {MsgId::kVpmTransferVehiclePackage, std::bind(&CampaignPhaseVp::transferVehiclePackage, this, std::placeholders::_1)},
        {MsgId::kVpmActivate, std::bind(&CampaignPhaseVp::vpmActivate, this, std::placeholders::_1)},  // forward the message to campaignphaseactivate
        {MsgId::kVpmCancel, std::bind(&CampaignPhaseVp::vpmCancel, this, std::placeholders::_1)},      // forward the message to campaignphaseactivate
        {MsgId::kVpmRevert, std::bind(&CampaignPhaseVp::vpmRevert, this, std::placeholders::_1)},      // forward the message to campaignphaseactivate
    };

    PhaseMap m_workingMap{
        {MsgId::kVpmTransferData, std::bind(&CampaignPhaseVp::transferData, this, std::placeholders::_1)},
        {MsgId::kVpmDeleteTransfer, std::bind(&CampaignPhaseVp::deleteTransfer, this, std::placeholders::_1)},
        {MsgId::kVpmTransferExit, std::bind(&CampaignPhaseVp::transferExit, this, std::placeholders::_1)},
    };

    PhaseMap m_checkingMap{
        {MsgId::kCheckVPackage, std::bind(&CampaignPhaseVp::checkVPackage, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kWorking, m_workingMap},
        {StsId::kChecking, m_checkingMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    String m_baseDir;
    String m_ucmmDir;
    String m_workDir;
    String m_vpkgFilePath;
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseVp::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseVp::StsId, String> stsMapStr = // PRQA S 2336 # Enum-to-string lookup table, static for performance.
        {
            {CampaignPhaseVp::StsId::kIdle, "kIdle"},
            {CampaignPhaseVp::StsId::kChecking, "kChecking"},
            {CampaignPhaseVp::StsId::kWorking, "kWorking"},
            {CampaignPhaseVp::StsId::kActivating, "kActivating"},
            {CampaignPhaseVp::StsId::kDone, "kDone"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEVP_HPP
