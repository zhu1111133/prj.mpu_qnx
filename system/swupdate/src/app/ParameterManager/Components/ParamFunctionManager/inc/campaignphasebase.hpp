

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

namespace bosch
{
namespace bsw
{
namespace param
{
enum class PhaseId : std::uint16_t
{
    kIdle = 0U,
    kIntegrityCheck = 1U,
    kInstallPkg = 2U,
    kActivating = 3U,
    kError = 4U,
    kCancelling = 5U,

};

inline std::ostringstream& operator<<(std::ostringstream& out, const PhaseId& phaseId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static Map<PhaseId, String> phaseMapStr =
        {
            {PhaseId::kIdle, "kIdle"},
            {PhaseId::kIntegrityCheck, "kCheck"},
            {PhaseId::kInstallPkg, "kInstallPkg"},
            {PhaseId::kActivating, "kActivating"},
            {PhaseId::kError, "kError"},
            {PhaseId::kCancelling, "kCancelling"}};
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
    virtual ~CampaignPhaseBase() = default;

    virtual PhaseId proc(Message& msg) = 0;

    PhaseId getPhaseId() const;

protected:
    PhaseId Error(const Message& msg) const;
    ComponentParameterRef& m_paraRef;
    Event& m_event;

private:
    const PhaseId m_phaseId;
};

}  // namespace param
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEBASE_HPP
