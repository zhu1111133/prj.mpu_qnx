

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

/// @file         src/app/Ucm/Components/FunctionManager/inc/campaignphaseswp.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASESWP_HPP
#define CAMPAIGNPHASESWP_HPP

#include <fstream>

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
namespace ucm
{
class CampaignPhaseSwp : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseSwp>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kWorking = 2U,
        kDone = 3U,
        kCancelling = 4U,
    };

    enum class BlockCounterCheckedResult : UInt8
    {
        kExpected = 0U,       // Ok
        kDuplicated = 1U,     // OK
        kNotContinuous = 2U,  // Not OK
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
    ~CampaignPhaseSwp() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);
    PhaseId transferSoftwarePackageDataReq(Message& msg);
    PhaseId transferSoftwarePackageDataRes(Message& msg);
    PhaseId startUpdating(Message& msg);

    PhaseId ucmTransferStart(Message& msg);
    PhaseId ucmTransferData(Message& msg);
    PhaseId ucmTransferExit(Message& msg);

    PhaseId ucmGetUpgradeResult(const Message& msg) const;

    Bool prepareDir() const;

    void incExpectedBlockCounter();
    BlockCounterCheckedResult judgeBlockCounter(UInt64 blockCounter) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseSwp"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kDone, PhaseId::kUpdating},
        {StsId::kCancelling, PhaseId::kCancelling},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseSwp::Error, this, std::placeholders::_1)},
        {MsgId::kPmTransferStart, std::bind(&CampaignPhaseSwp::ucmTransferStart, this, std::placeholders::_1)},
    };

    PhaseMap m_workingMap{
        {MsgId::kError, std::bind(&CampaignPhaseSwp::Error, this, std::placeholders::_1)},
        {MsgId::kPmTransferData, std::bind(&CampaignPhaseSwp::ucmTransferData, this, std::placeholders::_1)},
        {MsgId::kPmTransferExit, std::bind(&CampaignPhaseSwp::ucmTransferExit, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseSwp::ucmGetUpgradeResult, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kWorking, m_workingMap},
    };

    StsId m_stsId{StsId::kIdle};
    // DataMgr::Ptr m_dataMgr;  /// Data manager object
    std::ofstream m_stream{};
    UInt64 m_expectedBlockCounter;
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseSwp::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseSwp::StsId, String> stsMapStr =
        {
            {CampaignPhaseSwp::StsId::kIdle, "kIdle"},
            {CampaignPhaseSwp::StsId::kDone, "kDone"},
            {CampaignPhaseSwp::StsId::kCancelling, "kCancelling"},
        };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASESWP_HPP
