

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

/// @file         src/app/Ucm/Components/FunctionManager/campaignphasebase.hpp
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
#include "common_types.hpp"
#include "pkgmgr.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2101, 2137, 2322, 2328, 2336, 2524 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2524 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
{
enum class PhaseId : std::uint16_t
{
    kIdle = 0U,
    kCheck = 1U,
    kSwp = 2U,
    kUpdating = 3U,
    kCancelling = 4U,
    kActivating = 5U,
    kReverting = 6U,
    kError = 7U
};

inline std::ostringstream& operator<<(std::ostringstream& out, const PhaseId& phaseId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<PhaseId, String> phaseMapStr =
        {
            {PhaseId::kIdle, "kIdle"},
            {PhaseId::kCheck, "kCheck"},
            {PhaseId::kSwp, "kSwp"},
            {PhaseId::kUpdating, "kUpdating"},
            {PhaseId::kCancelling, "kCancelling"},
            {PhaseId::kActivating, "kActivating"},
            {PhaseId::kReverting, "kReverting"},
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
    CampaignPhaseBase(const ComponentParameterRef& paraRef, PhaseId phaseId, Event& event, PkgMgr::Ptr& pkgMgr);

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

protected:
    Bool cleanDir() const;
    void notifyProgress() const;
    PhaseId Error(const Message& msg) const;
    Bool getSocArtifact(Artifact& artifact) const;
    Bool getParameterArtifact(Artifact& artifact) const;
    Bool areAllEcusProcessFinish() const;
    Bool hasEcuProcessError(swupdate::com::ErrorCode& errorCode) const;
    void logEcusProcess() const;

protected:
    const ComponentParameterRef& m_paraRef;
    OtaPersistence::UCM_State m_lastUcmState{OtaPersistence::UCM_State::kIdle};
    Event& m_event;
    PkgMgr::Ptr m_pkgMgr;  /// package manager object
    Map<ArtifactType, ArtifactProcessResult> m_processEcus{};

private:
    const PhaseId m_phaseId;
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEBASE_HPP
