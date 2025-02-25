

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
namespace recovery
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
    kError = 7U
};

inline std::ostringstream& operator<<(std::ostringstream& out, const PhaseId& phaseId)
{
    static Map<PhaseId, String> phaseMapStr =
        {
            {PhaseId::kIdle, "kIdle"},
            {PhaseId::kCheck, "kCheck"},
            {PhaseId::kVp, "kVp"},
            {PhaseId::kSwp, "kSwp"},
            {PhaseId::kUpdating, "kUpdating"},
            {PhaseId::kCancelling, "kCancelling"},
            {PhaseId::kActivating, "kActivating"},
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
    Event& getEvent() const;

    void notifyProgress();

private:
    inline const Char* logComponentName() const { return "PhaseBase"; }

protected:
    PhaseId Error(Message& msg) const;
    ComponentParameterRef& m_paraRef;

private:
    const PhaseId m_phaseId;
    Event& m_event;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //CAMPAIGNPHASEBASE_HPP
