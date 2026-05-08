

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

/// @file         src/app/otaclient/Components/FunctionManager/campaignphasebase.hpp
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
#include "upgradehistory.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
enum class PhaseId : std::uint16_t
{
    kIdle = 0U,
    kCheck = 1U,
    kVp = 2U,
    kSwp = 3U,
    kUpdating = 4U,
    kCancelling = 5U,
    kActivating = 6U,
    kReverting = 7U,
    kFinishing = 8U,
    kError = 9U
};

inline std::ostringstream& operator<<(std::ostringstream& out, const PhaseId& phaseId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    out << "PhaseId::";
    switch (phaseId) {
    case PhaseId::kIdle: {
        out << "kIdle";
        break;
    }
    case PhaseId::kCheck: {
        out << "kCheck";
        break;
    }
    case PhaseId::kVp: {
        out << "kVp";
        break;
    }
    case PhaseId::kSwp: {
        out << "kSwp";
        break;
    }
    case PhaseId::kUpdating: {
        out << "kUpdating";
        break;
    }
    case PhaseId::kCancelling: {
        out << "kCancelling";
        break;
    }
    case PhaseId::kActivating: {
        out << "kActivating";
        break;
    }
    case PhaseId::kReverting: {
        out << "kReverting";
        break;
    }
    case PhaseId::kFinishing: {
        out << "kFinishing";
        break;
    }
    case PhaseId::kError: {
        out << "kError";
        break;
    }
    default: {
        out << "Unknown";
        break;
    }
    }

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
    CampaignPhaseBase(ComponentParameterRef& paraRef, PhaseId phaseId, Event& event);

    /// Copy Semantics
    CampaignPhaseBase(const CampaignPhaseBase&) = delete;
    /// Move Semantics
    CampaignPhaseBase(CampaignPhaseBase&& that) noexcept = delete;
    /// Copy Semantics
    CampaignPhaseBase& operator=(const CampaignPhaseBase& that) = delete;
    /// Move Semantics
    CampaignPhaseBase& operator=(CampaignPhaseBase&&) = delete;

    /// Virtual destructor
    virtual ~CampaignPhaseBase() noexcept = default;

    virtual PhaseId proc(Message& msg) = 0;

    PhaseId getPhaseId() const;

    PhaseId getCampaignHistoryRes(Message& msg) const;

    void notifyProgress() const;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    //inline const Char* logComponentName() const { return "PhaseBase"; }

protected:
    PhaseId Error(const Message& msg) const;
    void cleanCampaignFlags() const;

    /// Common helper: if (!result && needHistory) send FuncGetCampaignHistoryReq to UcmmRequester,
    /// then always call cleanCampaignFlags(). Returns true when waiting for history (kWorking),
    /// false when done immediately (kDone). Centralises the identical finishResult() pattern
    /// that previously existed independently in CampaignPhaseActivate/Finish/Revert.
    bool tryRequestHistory(Bool result, Bool needGetErrorCode, swupdate::com::SeqId seqId) const;

    /// Common helper: log a wrong-message-type error, set WrongMessageType error code,
    /// clean campaign flags and notify progress, then return PhaseId::kIdle.
    /// Use this in all dynamic_cast-failure branches of response handlers to avoid
    /// leaving the state machine stuck in the current phase indefinitely.
    PhaseId failAndIdle(const char* context) const;

    ComponentParameterRef& m_paraRef;
    Event& m_event;

private:
    const PhaseId m_phaseId;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEBASE_HPP
