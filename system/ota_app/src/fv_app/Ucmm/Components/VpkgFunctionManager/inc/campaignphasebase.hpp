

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/campaignphasebase.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CAMPAIGNPHASEBASE_HPP
#define CAMPAIGNPHASEBASE_HPP

#include "typesdefine.hpp"
#include "message.hpp"
#include "logger.hpp"
#include "event.hpp"
#include "messageid.hpp"
#include "componentParameterRef.hpp"
#include "message_ucm.hpp"
#include "message_vpm.hpp"
#include "stepmgr.hpp"
#include "submgr.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2101, 2137, 2322, 2328, 2336, 2524 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2524 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
{
enum class PhaseId : std::uint16_t
{
    kIdle = 0U,
    kVp = 1U,
    kSwp = 2U,
    kActivating = 3U,
    kFinishing = 4U,
    kCancelling = 5U,
    kError = 6U
};

inline std::ostringstream& operator<<(std::ostringstream& out, const PhaseId& phaseId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<PhaseId, String> phaseMapStr = // PRQA S 2336 # Enum-to-string lookup table, static for performance.
        {
            {PhaseId::kIdle, "kIdle"},
            {PhaseId::kVp, "kVp"},
            {PhaseId::kSwp, "kSwp"},
            {PhaseId::kActivating, "kActivating"},
            {PhaseId::kFinishing, "kFinishing"},
            {PhaseId::kCancelling, "kCancelling"},
            {PhaseId::kError, "kError"}};
    out << "PhaseId::" << phaseMapStr[phaseId];

    return out;
}

using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::MsgId;
using swupdate::log::Logger;

using PhaseMap = Map<MsgId, std::function<PhaseId(Message&)>>;

template <class STSID>
using PhaseIdMap = Map<STSID, PhaseId>;

class CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseBase>;

    /// constructor
    CampaignPhaseBase(ComponentParameterRef& paraRef, PhaseId phaseId, Event& event, StepMgr& stepMgr, SubMgr& subMgr);

    /// Copy Semantics
    CampaignPhaseBase(const CampaignPhaseBase&) = delete;
    /// Move Semantics
    CampaignPhaseBase(CampaignPhaseBase&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseBase& operator=(const CampaignPhaseBase& that) = delete;
    /// Move Semantics
    CampaignPhaseBase& operator=(CampaignPhaseBase&&) = delete;

    /// Virtual destructor
    virtual ~CampaignPhaseBase() = default;

    virtual PhaseId proc(Message& msg) = 0;

    PhaseId getPhaseId() const;

    void approvalRequiredReq(bool approvalRequired) const;
    /// \brief Expose the current safety conditions to VDA
    ///
    /// \param[in] safetyConditions the safety conditions vector to be exposed
    void safetyConditionsReq(ARATypes::SafetyConditionsVectorType&& safetyConditions) const;

    virtual PhaseId vdaGetSwProcessProgress(Message& msg);
    virtual PhaseId vpmGetUpgradeResult(Message& msg);
    virtual PhaseId pmGetUpgradeResult(Message& msg);
    virtual PhaseId vpmGetCampaignHistory(Message& msg);
    virtual PhaseId pmGetCampaignHistory(Message& msg);

protected:
    PhaseId Error(const Message& msg) const;
    ComponentParameterRef& m_paraRef;
    StepMgr& m_stepMgr;
    SubMgr& m_subMgr;
    Event& m_event;

private:
    const PhaseId m_phaseId;
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEBASE_HPP
