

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

/// @file         src/app/FlashAdapter/Components/FLAFunctionManager/inc/campaignphasecheck.hpp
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

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
class CampaignPhaseCheck : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseCheck>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kTransfer = 1U,
        kActivating = 2U,
        kFinishing = 3U,
        kReverting = 4U,
        kRollback = 5U,
        kDone = 6U,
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
    ~CampaignPhaseCheck() override = default; /*PRQA S 0204 EOF*/

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(const StsId stsId);
    PhaseId ucmTransferStart(const Message& msg);
    PhaseId ucmActivate(const Message& msg);
    PhaseId ucmFinish(const Message& msg);
    PhaseId ucmRevert(const Message& msg);
    PhaseId ucmRollBack(const Message& msg);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "PhaseCheck"; }

private:
    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kTransfer, PhaseId::kTransfer},
        {StsId::kActivating, PhaseId::kActivating},
        {StsId::kFinishing, PhaseId::kFinishing},
        {StsId::kReverting, PhaseId::kReverting},
        {StsId::kRollback, PhaseId::kRollback},
    };

    PhaseMap m_idleMap{
        {MsgId::kError, std::bind(&CampaignPhaseCheck::Error, this, std::placeholders::_1)},
        {MsgId::kPmTransferStart, std::bind(&CampaignPhaseCheck::ucmTransferStart, this, std::placeholders::_1)},
        {MsgId::kPmActivate, std::bind(&CampaignPhaseCheck::ucmActivate, this, std::placeholders::_1)},
        {MsgId::kPmFinish, std::bind(&CampaignPhaseCheck::ucmFinish, this, std::placeholders::_1)},
        {MsgId::kPmRevertProcessedSwPackages, std::bind(&CampaignPhaseCheck::ucmRevert, this, std::placeholders::_1)},
        {MsgId::kPmRollback, std::bind(&CampaignPhaseCheck::ucmRollBack, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
    };

    StsId m_stsId{StsId::kIdle};

    PkgMgr::Ptr m_pkgMgr;  /// package manager object
};

inline std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseCheck::StsId& stsId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<CampaignPhaseCheck::StsId, String> stsMapStr = {
        {CampaignPhaseCheck::StsId::kIdle, "kIdle"},
        {CampaignPhaseCheck::StsId::kTransfer, "kTransfer"},
        {CampaignPhaseCheck::StsId::kActivating, "kActivating"},
        {CampaignPhaseCheck::StsId::kFinishing, "kFinishing"},
        {CampaignPhaseCheck::StsId::kReverting, "kReverting"},
        {CampaignPhaseCheck::StsId::kRollback, "kRollback"},
        {CampaignPhaseCheck::StsId::kDone, "kDone"},
    };
    out << "StsId::" << stsMapStr[stsId];
    return out;
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASECHECK_HPP
